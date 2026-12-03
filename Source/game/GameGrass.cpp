#include "game/Game.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/CanisterTracker.h"
#include "game/CircleBar.h"
#include "game/CurrencyView.h"
#include "game/DialogManager.h"
#include "game/EagleViewController.h"
#include "game/EncounterLeaves.h"
#include "game/GameData.h"
#include "game/KeyItems.h"
#include "game/LeavesLayer.h"
#include "game/NotificationManager.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace ax;

// Game methods: Grass (split by tools/codegen/split_class.py)
//
// Data representation used by this file (the Game.h members are plist-shaped
// ValueVector/ValueMap, which cannot hold NSValue rects or object pointers):
//   * a CGRect stored in a Value is a ValueMap {x, y, w, h} (rectValue/rectOf);
//   * _grassBlocks   : list of [rectValue, <TMX object properties>]  (as the original NSArray);
//   * _regionRects   : list of dictionaries, key "RECT" is a rectValue (as the original);
//   * _encounterLeavesBlocks : list of rectValue;
//   * _grassGroups / _encounterPatches : "%d" key -> list of int indices into _grasses
//     (the original stored the Grass objects themselves);
//   * _hypnoData     : "_sprite" holds the sprite's tag inside the "HypnoBatch" child
//     of _interactiveLayer instead of the sprite pointer.
// TMX object coordinates: Axmol already converts them to points with a bottom-left
// origin, so only the original's iPhone branches (0.5 scale) apply.

namespace mm
{
namespace
{
constexpr const char* kResearchMap = "minisite_research";

// ObjC objects passed through the generated "ax::Object*" parameters (NSNumber / NSArray /
// NSDictionary) travel in this box.
struct ValueBox : ax::Object
{
    ax::Value value;
};
ValueBox* box(ax::Value v)
{
    auto* b  = new ValueBox();
    b->value = std::move(v);
    b->autorelease();
    return b;
}

Value rectValue(const Rect& r)
{
    ValueMap m;
    m["x"]      = Value(r.origin.x);
    m["y"]      = Value(r.origin.y);
    m["width"]  = Value(r.size.width);
    m["height"] = Value(r.size.height);
    return Value(std::move(m));
}
Rect rectOf(const Value& v)
{
    const auto& m = asMap(v);
    return Rect(objc::floatValue(at(m, "x")), objc::floatValue(at(m, "y")), objc::floatValue(at(m, "width")),
                objc::floatValue(at(m, "height")));
}
// A TMX object's rectangle (Axmol units, see header comment).
Rect objectRect(const ValueMap& o)
{
    return Rect(objc::floatValue(at(o, "x")), objc::floatValue(at(o, "y")), objc::floatValue(at(o, "width")),
                objc::floatValue(at(o, "height")));
}
// A point object placed on the tile origin -> tile centre. The original computes
// ((p * 0.5) + 16) * 2 for iPad units, i.e. p + 16 in iPhone points.
Vec2 tileCenter(const ValueMap& o)
{
    return Vec2(objc::floatValue(at(o, "x")) + 16.0f, objc::floatValue(at(o, "y")) + 16.0f);
}

// [s capitalizedString]
std::string capitalized(const std::string& s)
{
    std::string out = lowercase(s);
    bool start      = true;
    for (auto& c : out)
    {
        if (start && c >= 'a' && c <= 'z')
            c = static_cast<char>(c - 'a' + 'A');
        start = !((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'));
    }
    return out;
}

// The "TerrainElement" entry written into tempBattleInformation.
std::string terrainElement(const ValueMap& mapProps)
{
    const Value& te = at(mapProps, "TerrainElement");
    if (te.getType() == Value::Type::NONE)
        return "Normal";
    return capitalized(lowercase(te.asString()));
}

// Grasses of a group / patch (lists of indices into the grass array).
std::vector<Grass*> grassesOf(const ValueMap& groups, const Vector<Grass*>& grasses, int key)
{
    std::vector<Grass*> out;
    auto it = groups.find(std::to_string(key));
    if (it == groups.end())
        return out;
    for (const auto& v : asList(it->second))
    {
        int i = v.asInt();
        if (i >= 0 && i < static_cast<int>(grasses.size()))
            out.push_back(grasses.at(i));
    }
    return out;
}
void addToGroup(ValueMap& groups, int key, int grassIndex)
{
    auto it = groups.find(std::to_string(key));
    if (it == groups.end() || it->second.getType() != Value::Type::VECTOR)
        return;  // [nil addObject:] does nothing
    it->second.asValueVector().push_back(Value(grassIndex));
}

// -[Game vibratingGrassesFromArray:]
int countVibrating(const std::vector<Grass*>& list)
{
    int n = 0;
    for (auto* g : list)
        if (g->vibrating() && !g->sleeping())
            ++n;
    return n;
}

// The region dictionary (an element of _regionRects) containing the point, or null.
const ValueMap* regionAt(const ValueVector& regionRects, const Vec2& p)
{
    for (const auto& r : regionRects)
    {
        const auto& m = asMap(r);
        if (rectOf(at(m, "RECT")).containsPoint(p))
            return &m;
    }
    return nullptr;
}

// -[Game monsterInfoFromString:] -> [name, level] (empty when the original returned nil).
// _mobs entries look like "Findore,12,13/Tricrab,12,13": mobs split on "/", fields on ",".
ValueVector monsterInfo(const std::string& string0)
{
    auto mobs = split(string0, "/");
    ValueVector info;
    for (const auto& m : mobs)
        info.emplace_back(m);
    int chosen = GameData::sharedData()->chosenMobIndexFromMobsInfo(info);
    if (chosen < 0 || chosen >= static_cast<int>(info.size()))
        return {};
    auto fields = split(info[chosen].asString(), ",");
    if (fields.size() < 2)
        return {};
    std::string name = fields[0];
    fields.erase(fields.begin());
    int level = Value(fields[randomUniform(static_cast<uint32_t>(fields.size()))]).asInt();
    return ValueVector{Value(name), Value(level)};
}

// Picks the monster of a region for a grass (shared by assignMonsterToGrass and
// assignMonstersToGrasses): [name, level] or empty.
ValueVector monsterFromRegion(const ValueMap& region, bool safari)
{
    auto* gd         = GameData::sharedData();
    std::string cat  = safari ? gd->randomWildCategoryForSafari() : gd->randomWildCategory();
    bool hasLevels   = region.count("MONSTERLEVELS") > 0;
    const Value& val = at(region, cat);
    if (!hasLevels)
        return monsterInfo(val.asString());
    auto names       = split(val.asString(), ",");
    auto levels      = split(at(region, "MONSTERLEVELS").asString(), ",");
    std::string name = names[randomUniform(static_cast<uint32_t>(names.size()))];
    int level        = Value(levels[randomUniform(static_cast<uint32_t>(levels.size()))]).asInt();
    return ValueVector{Value(name), Value(level)};
}

void stopPlayerActions(Player* p)
{
    if (p && p->sprite() && p->sprite()->sprite())
        p->sprite()->sprite()->stopAllActions();
}

void playerSpriteIdle(Player* p)
{
    if (p && p->sprite())
        p->sprite()->playAnimationAndForced("Idle", true);
}

// -[Game recoverGrassForGrassGroup:] on a group key.
void recoverGroup(Game* game, const ValueMap& groups, const Vector<Grass*>& grasses, int key)
{
    auto* gd = GameData::sharedData();
    if (gd->mapName() == kResearchMap && at(gd->switches(), "BotWaitingInGrass").asString() == "NO")
        return;
    if (!groups.count(std::to_string(key)))
        return;
    auto list = grassesOf(groups, grasses, key);
    std::vector<int> eligible;
    for (size_t i = 0; i < list.size(); ++i)
        if (!list[i]->sleeping() && !list[i]->vibrating())
            eligible.push_back(static_cast<int>(i));
    if (eligible.empty())
        return;
    uint32_t pick = randomUniform(static_cast<uint32_t>(eligible.size()));
    if (pick < eligible.size())
    {
        int idx = eligible[pick];
        if (idx < static_cast<int>(list.size()))
            game->assignMonsterToGrass(list[idx]);
    }
}

// [grass schedule:@selector(still) interval:t]
void scheduleStill(Grass* g, float interval)
{
    g->schedule([g](float) { g->still(); }, interval, "still");
}
}  // namespace

// PORT: -[Game loadSpawnPoints]  @ 0x0006ae44
void Game::loadSpawnPoints()
{
    _spawnPoints.clear();
    auto* group = _map->map()->getObjectGroup("SPAWN");
    if (group)
    {
        for (const auto& obj : group->getObjects())
        {
            Vec2 p = tileCenter(obj.asValueMap());
            ValueMap pt;
            pt["x"] = Value(p.x);
            pt["y"] = Value(p.y);
            _spawnPoints.emplace_back(std::move(pt));  // port: NSValue CGPoint as {x, y}
        }
    }
}

// PORT: -[Game getParticleOnGrassThatIsVibrating:]  @ 0x0006bbe0
bool Game::getParticleOnGrassThatIsVibrating(bool vibrating0)
{
    if (_grassParticleCounter < 100)
        return false;
    _grassParticleCounter = 0;
    auto* gd              = GameData::sharedData();
    int idx               = randomUniform(100) > 0x45 ? 1 : 0;
    _player->showGrassParticleWithIndex(idx);
    ValueVector& canisterValues = gd->playerData()["CanisterValues"].asValueVector();
    int canisterValue           = objc::intValue(at(canisterValues, idx)) + 1;
    bool result;
    if (canisterValue - 1 < 3)
    {
        result = false;
    }
    else
    {
        auto& tbi             = gd->tempBattleInformation();
        tbi["BattleType"]     = Value(0);
        tbi["Shiny"]          = Value("NO");
        tbi["Sleeping"]       = Value("NO");
        tbi["Bumped"]         = Value("NO");
        const auto& mp        = asMap(at(gd->mapPropertyData(), _mapName));
        tbi["TerrainElement"] = Value(terrainElement(mp));
        const auto& monstersA = asMap(at(mp, "MonstersA"));
        int baseLevel         = objc::intValue(at(mp, "BaseLevelA"));
        if (vibrating0)
            idx = 2;
        const Value* tier = nullptr;
        int level         = baseLevel;
        int growth        = 5;
        if (idx == 2)
        {
            tier   = &at(monstersA, "Tier3");
            int r1 = randomUniform(4);
            int r2 = randomUniform(5);
            level  = baseLevel + r2;
            growth = r1 + 7;
        }
        else if (idx == 1)
        {
            tier   = &at(monstersA, "Tier2");
            int r1 = randomUniform(3);
            int r2 = randomUniform(3);
            level  = baseLevel + r2;
            growth = r1 + 4;
        }
        else
        {
            tier = &at(monstersA, "Tier1");
            if (idx == 0)
            {
                int r1 = randomUniform(3);
                int r2 = randomUniform(2);
                level  = baseLevel + r2;
                growth = r1 + 1;
            }
        }
        if (growth > 10)
            growth = 10;
        if (level > 99)
            level = 99;
        result = true;
        if (tier->getType() == Value::Type::NONE)
        {
            AXLOGD("ERROR: COULDN'T CREATE TIER MONSTER DATA");
        }
        else if (asList(*tier).empty())
        {
            AXLOGD("ERROR: TIER MONSTERS ARRAY IS EMPTY");
        }
        else
        {
            const auto& list = asList(*tier);
            std::string name = list[randomUniform(static_cast<uint32_t>(list.size()))].asString();
            ValueMap data =
                gd->generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(name, level, growth, true);
            if (_staminaBar)
                _staminaBar->setVisible(false);
            Audio::shared().playEffect("SpotBattle.wav");
            createBubblexOnTargetOfType("Player", "battle");
            runAction(ScaleTo::create(0.2f, 1.6f));
            schedule([this](float) { transitionToBattle(); }, 0.5f, "transitionToBattle");
            gd->setTemp_mob_data(data);
            tbi["BGM"]        = Value("BattleBGM_Grass.mp3");
            tbi["Background"] = at(mp, "BattleBG");
            stopPlayerActions(_player);
            _enteringBattle = true;
        }
    }
    // Quirk kept: the value is written back at the (possibly overridden) index.
    if (idx < static_cast<int>(canisterValues.size()))
        canisterValues[idx] = Value(canisterValue);
    else
        canisterValues.emplace_back(canisterValue);
    return result;
}

// PORT: -[Game loadLeaves]  @ 0x0006c9c0
void Game::loadLeaves()
{
    auto* gd       = GameData::sharedData();
    const auto& mp = asMap(at(gd->mapPropertyData(), _mapName));
    if (!mp.count("Leaves"))
        return;
    if (!objc::boolValue(at(mp, "Leaves")))
        return;
    _leavesLayer = mm::create<LeavesLayer>();
    _leavesLayer->setPosition(Vec2::ZERO);
    addChild(_leavesLayer, 100);
}

// PORT: -[Game loadFlorcitas]  @ 0x0006cafc
void Game::loadFlorcitas()
{
    auto* group = _map->map()->getObjectGroup("FLORCITAS");
    if (!group)
        return;
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Cloris.plist");
    auto* batch = SpriteBatchNode::create("Cloris.png");
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
    batch->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(batch, 1);
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        auto* sprite  = Sprite::createWithSpriteFrameName(at(o, "_file").asString());
        sprite->setPosition(tileCenter(o));
        batch->addChild(sprite, 0);
        // ((~(r1 << 1) & 2) - 1) * ((r2 & 1) | 2): +-1 times 2 or 3
        float d   = (randomUniform(2) == 0 ? 1.0f : -1.0f) * static_cast<float>(2 + randomUniform(2));
        auto* seq = Sequence::create(MoveBy::create(1.1f, Vec2(d, d)), MoveBy::create(2.2f, Vec2(-2 * d, -2 * d)),
                                     MoveBy::create(1.1f, Vec2(d, d)), nullptr);
        sprite->runAction(RepeatForever::create(seq));
    }
}

// PORT: -[Game loadHypnos]  @ 0x0006cf4c
void Game::loadHypnos()
{
    _hypnoData.clear();
    auto* group = _map->map()->getObjectGroup("HYPNOS");
    auto* gd    = GameData::sharedData();
    Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    auto* batch = SpriteBatchNode::create("Hypno.png");
    batch->setName("HypnoBatch");  // port: lets updateHypnos find the sprites again
    _interactiveLayer->addChild(batch, 1000);
    Texture2D::setDefaultAlphaPixelFormat(gd->lowQualityMode() ? backend::PixelFormat::RGB5A1
                                                               : backend::PixelFormat::RGBA8);
    if (!group)
        return;
    auto* cache = SpriteFrameCache::getInstance();
    cache->addSpriteFramesWithFile("Hypno.plist");
    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 0x19; ++i)
        frames.pushBack(cache->getSpriteFrameByName(nsformat("Hypno%d.png", i)));
    int tag = 0;
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        float scale   = o.count("_scale") ? objc::floatValue(at(o, "_scale")) : 1.0f;
        auto* sprite  = Sprite::createWithSpriteFrameName("Hypno1.png");
        sprite->setPosition(tileCenter(o));
        sprite->setTag(tag);
        batch->addChild(sprite, 0);
        ValueVector switches, values;
        for (const auto& s : split(at(o, "_switches").asString(), ","))
            switches.emplace_back(s);
        for (const auto& s : split(at(o, "_switchValues").asString(), ","))
            values.emplace_back(s);
        ValueMap d;
        d["_switches"]     = Value(switches);
        d["_switchValues"] = Value(values);
        d["_sprite"]       = Value(tag);
        _hypnoData.emplace_back(std::move(d));
        ++tag;
        sprite->setScale(scale);
        auto* anim = Animation::createWithSpriteFrames(frames, 0.03f);
        anim->setRestoreOriginalFrame(false);
        sprite->runAction(RepeatForever::create(Animate::create(anim)));
    }
    updateHypnos();
    schedule([this](float) { updateHypnos(); }, 1.0f, "updateHypnos");
}

// PORT: -[Game updateHypnos]  @ 0x0006d510
void Game::updateHypnos()
{
    auto* gd    = GameData::sharedData();
    Node* batch = _interactiveLayer ? _interactiveLayer->getChildByName("HypnoBatch") : nullptr;
    for (const auto& entry : _hypnoData)
    {
        const auto& d        = asMap(entry);
        Node* sprite         = batch ? batch->getChildByTag(at(d, "_sprite").asInt()) : nullptr;
        const auto& switches = asList(at(d, "_switches"));
        const auto& values   = asList(at(d, "_switchValues"));
        for (size_t i = 0; i < switches.size(); ++i)
        {
            std::string have = lowercase(at(gd->switches(), switches[i].asString()).asString());
            std::string want = lowercase(at(values, i).asString());
            if (have != want)
            {
                if (sprite)
                    sprite->setVisible(false);
                break;
            }
            if (sprite)
                sprite->setVisible(true);
        }
    }
}

// PORT: -[Game randomMobIDFromString:]  @ 0x0006e368
int Game::randomMobIDFromString(const std::string& string0)
{
    return -1;  // the original is a stub returning 0xffffffff
}

// PORT: -[Game monsterInfoFromString:]  @ 0x0006e370
// Signature note: the original returns [name, NSNumber level] (nil on failure); the
// generated std::string cannot carry that, so it is returned as "name,level" ("" = nil).
std::string Game::monsterInfoFromString(const std::string& string0)
{
    ValueVector info = monsterInfo(string0);
    if (info.size() < 2)
        return "";
    return info[0].asString() + "," + std::to_string(info[1].asInt());
}

// PORT: -[Game loadRegions]  @ 0x00073074
void Game::loadRegions()
{
    _regionRects.clear();
    auto* group = _map->map()->getObjectGroup("REGIONS");
    if (!group)
        return;
    static const char* const keys[] = {"A", "B", "C", "D", "E", "F", "G", "ITEMCHANCE", "ITEMS", "NOTHINGCHANCE"};
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        ValueMap region;
        region["RECT"] = rectValue(objectRect(o));
        for (const char* k : keys)
            if (o.count(std::string("_") + k))
                region[k] = at(o, std::string("_") + k);
        if (o.count("_MONSTERLEVELS"))
            region["MONSTERLEVELS"] = at(o, "_MONSTERLEVELS");
        _regionRects.emplace_back(std::move(region));
    }
}

// PORT: -[Game loadEncounterLeaves]  @ 0x00073a0c
void Game::loadEncounterLeaves()
{
    _canSpawnEncounterLeaves = true;
    schedule([this](float) { allowSpawnEncounterLeaves(); }, 0.8f, "allowSpawnEncounterLeaves");
    _encounterLeaves.clear();
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("EncounterLeaves.plist");
    _encounterLeavesBatch = SpriteBatchNode::create("EncounterLeaves.png");
    _encounterLeavesBatch->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_encounterLeavesBatch, 1000);
    _encounterLeavesBlocks.clear();
    auto* group = _map->map()->getObjectGroup("GRASSLEAVES");
    if (!group)
        return;
    for (const auto& obj : group->getObjects())
        _encounterLeavesBlocks.push_back(rectValue(objectRect(obj.asValueMap())));
}

// PORT: -[Game loadGrassBlocks]  @ 0x00073d80
void Game::loadGrassBlocks()
{
    auto* group = _map->map()->getObjectGroup("GRASSBLOCKS");
    if (!group)
        return;
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        // iPhone branch: x, y scaled by 0.5, width/height halved (all done by Axmol).
        Rect r = objectRect(o);
        _grassBlocks.emplace_back(ValueVector{rectValue(r), Value(o)});
    }
}

// PORT: -[Game loadGrassPatches]  @ 0x0007406c
void Game::loadGrassPatches()
{
    auto* gd  = GameData::sharedData();
    bool lowQ = gd->lowQualityMode();
    if (lowQ)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    _encounterPatches.clear();
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Grasses.plist");
    _grassesBatchBottom = SpriteBatchNode::create("Grasses.png", 0x96);
    _grassesBatchBottom->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_grassesBatchBottom, -2);
    _grassesBatchTop = SpriteBatchNode::create("Grasses.png", 0x96);
    _grassesBatchTop->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_grassesBatchTop, 4);
    if (lowQ)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
}

// PORT: -[Game loadGrassEncounters]  @ 0x00074270
void Game::loadGrassEncounters()
{
    auto* group = _map->map()->getObjectGroup("GRASS");
    if (group)
    {
        for (const auto& obj : group->getObjects())
        {
            const auto& o    = obj.asValueMap();
            std::string file = at(o, "_file").asString();
            auto* grass      = mm::create<Grass>([&](Grass* g) { return g->initWithFile(file); });
            if (!grass)
                continue;
            addChild(grass, 0);
            _grasses.pushBack(grass);
            // Original: [encounterPatches objectForKey:@"%d"] addObject:grass. loadGrassPatches only
            // creates an empty dictionary, so the lookup is nil and this is a no-op.
            grass->loadSpriteWithShadow(false);
            int w = grass->width() / 2;
            int h = grass->height() / 2;
            grass->setPosition(Vec2(objc::floatValue(at(o, "x")) + w, objc::floatValue(at(o, "y")) + h));
            grass->still();
        }
    }
    if (!_grassBlocks.empty())
    {
        int blockIndex = 0;
        for (const auto& blockValue : _grassBlocks)
        {
            const auto& block                        = asList(blockValue);
            _grassGroups[std::to_string(blockIndex)] = Value(ValueVector());
            _patchRecoveries.emplace_back(ValueVector());
            Rect blockRect = rectOf(at(block, 0));
            for (int j = 0; j < static_cast<int>(_grasses.size()); ++j)
            {
                Grass* g = _grasses.at(j);
                Vec2 p   = g->getPosition();
                if (blockRect.intersectsRect(Rect(p.x - 9, p.y - 9, 18, 18)))
                {
                    addToGroup(_grassGroups, blockIndex, j);
                    g->setGrassBlockIndex(blockIndex);
                }
            }
            ++blockIndex;
        }
        schedule([this](float) { checkForGrassView(); }, 1.0f, "checkForGrassView");
    }
}

// PORT: -[Game assignMonstersToGrasses]  @ 0x0007490c
void Game::assignMonstersToGrasses()
{
    auto* gd = GameData::sharedData();
    if (gd->mapName() == kResearchMap && at(gd->switches(), "BotWaitingInGrass").asString() == "NO")
        return;
    if (!gd->boolForSwitch("CanLeaveResearch") && !gd->boolForSwitch("BotWaitingInGrass"))
    {
        AXLOGD("assignMonstersToGrasses: STOP!");
        return;
    }
    auto startMovement = [&](Grass* g) {
        // 1 in 10 become sleepers, except in the research minisite
        if (randomUniform(10) == 0 && lowercase(gd->mapName()) != kResearchMap)
        {
            g->still();
            g->setToSleep();
        }
        else
        {
            g->vibrate();
        }
    };
    for (int i = 0; i < static_cast<int>(_grassBlocks.size()); ++i)
    {
        const auto& props = asMap(at(asList(_grassBlocks[i]), 1));
        if (!props.count("_range"))
            continue;
        auto range = split(at(props, "_range").asString(), ",");
        int lo     = range.size() > 0 ? Value(range[0]).asInt() : 0;
        int hi     = range.size() > 1 ? Value(range[1]).asInt() : 0;
        int span   = std::abs(hi - lo);
        int wanted = lo + static_cast<int>(randomUniform(span + 1));
        if (hi < wanted)
            wanted = hi;
        auto group = grassesOf(_grassGroups, _grasses, i);
        if (wanted <= 0 || group.empty())
            continue;
        int assigned = 0;
        int iter     = 1;
        do
        {
            Grass* g               = group[randomUniform(static_cast<uint32_t>(group.size()))];
            const ValueMap* region = regionAt(_regionRects, g->getPosition());
            bool done              = false;
            if (!g->vibrating() && !g->sleeping())
            {
                Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
                if (pp.distance(g->getPosition()) > 40.0f && region)
                {
                    ValueVector info = monsterFromRegion(*region, _safariMap);
                    if (!info.empty())
                    {
                        g->setMonsterName(info[0].asString());
                        g->setMonsterLevel(info[1].asInt());
                        ++assigned;
                        startMovement(g);
                    }
                    done = true;
                }
            }
            if (!done)
            {
                if (gd->mapName() == kResearchMap && !gd->boolForSwitch("CanLeaveResearch") &&
                    at(gd->switches(), "BotWaitingInGrass").asString() == "YES")
                {
                    g->setMonsterName("B002");
                    g->setMonsterLevel(10);
                    ++assigned;
                    startMovement(g);
                }
            }
        } while (assigned < wanted && iter++ < 50);
    }
}

// PORT: -[Game assignMonsterToGrass:]  @ 0x000750fc
void Game::assignMonsterToGrass(ax::Object* grass0)
{
    auto* grass = dynamic_cast<Grass*>(grass0);
    if (!grass)
        return;
    grass->stopAllActions();
    grass->resetSkew();
    int idx = grass->grassBlockIndex();
    if (idx < static_cast<int>(_grassBlocks.size()) && asList(_grassBlocks[idx]).size() > 1)
    {
        const ValueMap* region          = regionAt(_regionRects, grass->getPosition());
        static const char* const cats[] = {"A", "B", "C", "D", "E", "F", "G"};
        bool complete                   = region != nullptr;
        for (const char* c : cats)
            if (complete && !region->count(c))
                complete = false;
        if (complete)
        {
            ValueVector info = monsterFromRegion(*region, _safariMap);
            if (info.size() > 1)
            {
                grass->setMonsterName(info[0].asString());
                grass->setMonsterLevel(info[1].asInt());
                grass->unschedule("still");
                grass->schedule([grass](float) { grass->vibrate(); }, 0.6f, "vibrate");
                grass->setVibrating(true);
            }
            return;
        }
        Vec2 p = grass->getPosition();
        AXLOGD("Inconsistency: RegionData is missing a category entry for map {}. Grass position is ({}, {})", _mapName,
               p.x, p.y);
    }
}

// PORT: -[Game loadGrasses]  @ 0x0007570c
void Game::loadGrasses()
{
    if (!_map->map()->getObjectGroup("GRASS"))
        return;
    loadEncounterLeaves();
    _grassBlocks.clear();
    _grassGroups.clear();
    _lastVisibles.clear();
    _lastInvisibles.clear();
    _grasses.clear();
    _patchRecoveries.clear();
    loadGrassBlocks();
    loadGrassPatches();
    loadGrassEncounters();
    auto* gd = GameData::sharedData();
    if (at(gd->switches(), "PostTraining").asString() == "YES" ||
        at(gd->switches(), "BotWaitingInGrass").asString() == "YES")
    {
        assignMonstersToGrasses();
        schedule([this](float) { updateGrassRecovery(); }, 2.0f, "updateGrassRecovery");
        schedule([this](float) { moveAllGrasses(); }, 5.0f, "moveAllGrasses");
    }
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("GrassEffect.plist");
}

// PORT: -[Game loadEncounters]  @ 0x000759f4
// Older variant of loadGrasses/loadGrassEncounters; nothing calls it in the original.
void Game::loadEncounters()
{
    auto* gd    = GameData::sharedData();
    auto* group = _map->map()->getObjectGroup("GRASS");
    if (group)
    {
        _canSpawnEncounterLeaves = true;
        schedule([this](float) { allowSpawnEncounterLeaves(); }, 0.8f, "allowSpawnEncounterLeaves");
        _encounterLeaves.clear();
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile("EncounterLeaves.plist");
        _encounterLeavesBatch = SpriteBatchNode::create("EncounterLeaves.png");
        _encounterLeavesBatch->setPosition(Vec2::ZERO);
        _interactiveLayer->addChild(_encounterLeavesBatch, 1000);
        _encounterLeavesBlocks.clear();
        if (auto* leaves = _map->map()->getObjectGroup("GRASSLEAVES"))
            for (const auto& obj : leaves->getObjects())
                _encounterLeavesBlocks.push_back(rectValue(objectRect(obj.asValueMap())));
        _grassBlocks.clear();
        _grassGroups.clear();
        _lastVisibles.clear();
        _lastInvisibles.clear();
        loadGrassBlocks();
        auto timersIt  = gd->allMapsGrassTimers().find(_mapName);
        bool hasTimers = timersIt != gd->allMapsGrassTimers().end() && !asMap(timersIt->second).empty();
        _encounterPatches.clear();
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Grasses.plist");
        _grassesBatchBottom = SpriteBatchNode::create("Grasses.png", 0x96);
        _grassesBatchBottom->setPosition(Vec2::ZERO);
        _interactiveLayer->addChild(_grassesBatchBottom, -2);
        _grassesBatchTop = SpriteBatchNode::create("Grasses.png", 0x96);
        _grassesBatchTop->setPosition(Vec2::ZERO);
        _interactiveLayer->addChild(_grassesBatchTop, 4);
        _grasses.clear();
        for (const auto& obj : group->getObjects())
        {
            const auto& o    = obj.asValueMap();
            std::string file = at(o, "_file").asString();
            auto* grass      = mm::create<Grass>([&](Grass* g) { return g->initWithFile(file); });
            if (!grass)
                continue;
            grass->setPosition(tileCenter(o));  // (x / 64 * 32) + 16
            addChild(grass, 0);
            _grasses.pushBack(grass);
            // [encounterPatches objectForKey:@"%d"] is nil here (see loadGrassEncounters).
            grass->loadSpriteWithShadow(false);
            grass->still();
        }
        if (asMap(at(gd->mapPropertyData(), _mapName)).count("EncounterRanges"))
        {
            // Restoring a battle's grass state: patches are empty in this build, so the
            // lookups below find nothing (the random re-vibrate pass iterates an empty array).
            if (hasTimers)
            {
                for (const auto& kv : gd->tempGrassStatus())
                {
                    auto patch = grassesOf(_encounterPatches, _grasses, Value(kv.first).asInt());
                    for (const auto& v : asList(kv.second))
                    {
                        int i = v.asInt();
                        if (i >= 0 && i < static_cast<int>(patch.size()))
                            patch[i]->vibrate();
                    }
                }
                gd->setReturningFromBattle(false);
            }
        }
    }
    if (!_grassBlocks.empty())
    {
        int blockIndex = 0;
        for (const auto& blockValue : _grassBlocks)
        {
            const auto& block                        = asList(blockValue);
            _grassGroups[std::to_string(blockIndex)] = Value(ValueVector());
            Rect blockRect                           = rectOf(at(block, 0));
            for (int j = 0; j < static_cast<int>(_grasses.size()); ++j)
            {
                Vec2 p = _grasses.at(j)->getPosition();
                if (blockRect.intersectsRect(Rect(p.x - 9, p.y - 9, 18, 18)))
                    addToGroup(_grassGroups, blockIndex, j);
            }
            ++blockIndex;
        }
        schedule([this](float) { checkForGrassView(); }, 1.0f, "checkForGrassView");
    }
}

// PORT: -[Game getRegionID]  @ 0x00076d80
int Game::getRegionID()
{
    Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
    for (const auto& r : _regionRects)
    {
        const auto& m = asMap(r);
        if (rectOf(at(m, "RECT")).containsPoint(p))
            return objc::intValue(at(m, "ID"));  // loadRegions never stores "ID": always 0 (original quirk)
    }
    return -1;
}

// PORT: -[Game getCurrentRegionData]  @ 0x00076f08
ax::ValueMap Game::getCurrentRegionData()
{
    Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
    if (const ValueMap* r = regionAt(_regionRects, p))
        return *r;
    return {};
}

// PORT: -[Game getCurrentRegionForGrass:]  @ 0x00077064
// Returns a box holding the region dictionary (see ValueBox), or nullptr.
ax::Object* Game::getCurrentRegionForGrass(ax::Object* grass0)
{
    auto* grass = dynamic_cast<Grass*>(grass0);
    if (!grass)
        return nullptr;
    if (const ValueMap* r = regionAt(_regionRects, grass->getPosition()))
        return box(Value(*r));
    return nullptr;
}

// PORT: -[Game chanceForItemsInRegion]  @ 0x000771b8
int Game::chanceForItemsInRegion()
{
    ValueMap data = getCurrentRegionData();
    if (data.empty())
        return 0;
    return objc::intValue(at(data, "ITEMCHANCE"));
}

// PORT: -[Game chanceForNothingInRegion]  @ 0x00077204
int Game::chanceForNothingInRegion()
{
    ValueMap data = getCurrentRegionData();
    if (data.empty())
        return 0;
    return objc::intValue(at(data, "NOTHINGCHANCE"));
}

// PORT: -[Game allowGrassBattles]  @ 0x0008ff80
void Game::allowGrassBattles()
{
    unschedule("allowGrassBattles");
    _grassBattlesAllowed = true;
}

// PORT: -[Game updateGrassZ]  @ 0x00091868
void Game::updateGrassZ()
{
    int block = isPlayerWithinGrassBlock();
    if (block == -1)
        return;
    Rect view = playerViewRect();
    Vec2 pp   = _player ? _player->getPosition() : Vec2::ZERO;
    for (auto* g : grassesOf(_grassGroups, _grasses, block))
    {
        Vec2 p = g->getPosition();
        if (view.intersectsRect(Rect(p.x - 60, p.y - 60, 120, 120)))
            g->updateFromPlayerPosition(pp);
    }
}

// PORT: -[Game isPlayerWithinGrassBlock]  @ 0x00091bf8
int Game::isPlayerWithinGrassBlock()
{
    Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    Rect feet(pp.x - 10, pp.y - 10, 20, 20);
    for (int i = 0; i < static_cast<int>(_grassBlocks.size()); ++i)
        if (feet.intersectsRect(rectOf(at(asList(_grassBlocks[i]), 0))))
            return i;
    return -1;
}

// PORT: -[Game checkPlayerCollisionWithGrass]  @ 0x0009986c
void Game::checkPlayerCollisionWithGrass()
{
    auto* gd = GameData::sharedData();
    if (gd->ToOnlineArena() || _enteringBattle || _questView || !_grassBattlesAllowed)
        return;

    const float k  = _usingIPad ? 2.0f : 1.0f;  // DAT pairs are (iPhone, iPad = 2x)
    auto playerPos = [&] { return _player ? _player->getPosition() : Vec2::ZERO; };
    Vec2 pp        = playerPos();
    // The player's feet box and the rect used to trigger the grass rustle effect.
    Rect feet(pp.x - 9.0f * k, pp.y - 35.0f * k, 18.0f * k, 20.0f * k);
    auto grassRect = [](Grass* g) {
        Vec2 p = g->getPosition();
        return Rect(p.x - 9, p.y - 7, 18, 12);
    };
    // Rustle effect + lastGrassTouched bookkeeping shared by both paths.
    auto touchEffect = [&](Grass* g) {
        if (!feet.intersectsRect(grassRect(g)))
            return;
        if (_lastGrassTouched != g && _canSpawnGrassEffect)
        {
            Vec2 p = g->getPosition();
            spawnGrassEffectAt(Vec2(p.x - 2, p.y + 6));
            _canSpawnGrassEffect = false;
        }
        _lastGrassTouched = g;
    };

    if (lowercase(gd->mapName()) == kResearchMap && at(gd->switches(), "BotWaitingInGrass").asString() == "NO")
    {
        // Research minisite before the bot waits in the grass: only the rustle effect.
        for (auto* g : _grasses)
            touchEffect(g);
        return;
    }

    auto switchIs = [&](const char* name, const char* value) { return at(gd->switches(), name).asString() == value; };
    auto& tbi     = gd->tempBattleInformation();
    const auto& mapProps     = asMap(at(gd->mapPropertyData(), _mapName));
    auto setBattleBackground = [&] { tbi["Background"] = at(mapProps, "BattleBG"); };

    for (auto* g : _grasses)
    {
        if (!_grassBattlesAllowed)
            return;
        touchEffect(g);

        if (!(g->vibrating() || g->sleeping()))
            continue;
        Vec2 gp = g->getPosition();
        Rect trigger(gp.x - 2.0f * k, gp.y - 2.0f * k, 4.0f * k, 4.0f * k);
        if (gd->usingVehicle() || !feet.intersectsRect(trigger))
            continue;

        if (_dashing)
        {
            _dashing   = false;
            _mightDash = false;
            unschedule("spawnPlayerShadow");
            _player->stopAllActions();
        }
        int itemChance    = chanceForItemsInRegion();
        int nothingChance = chanceForNothingInRegion();
        uint32_t roll     = randomUniform(100);

        // After a "found nothing / found an item" result the patch is queued for recovery.
        auto queuePatchRecovery = [&] {
            int bi = g->grassBlockIndex();
            if (bi < static_cast<int>(_patchRecoveries.size()))
                _patchRecoveries[bi].asValueVector().push_back(Value(8));
        };

        bool nothingPath = static_cast<int>(roll) < nothingChance && !g->glowing() && !g->sleeping() &&
                           switchIs("BotWaitingInGrass", "NO");
        if (nothingPath)
        {
            g->still();
            g->setToWake();
            g->setVibrating(false);
            _enteringBattle = true;
            if (_staminaBar)
                _staminaBar->setVisible(false);
            displayBubbleOfType("NothingFound");
            stopPlayerActions(_player);
            playerSpriteIdle(_player);
            schedule([this](float) { grassHadNothing(); }, 1.0f, "grassHadNothing");
            queuePatchRecovery();
            continue;
        }

        if (randomUniform(100) < static_cast<uint32_t>(itemChance) && !g->sleeping() &&
            switchIs("BotWaitingInGrass", "NO"))
        {
            // Found an item instead of a monster.
            g->still();
            g->setToWake();
            g->setVibrating(false);
            const auto& items = asList(at(gd->supportData(), "EncounterItems"));
            std::string item  = at(items, randomUniform(static_cast<uint32_t>(items.size()))).asString();
            _notificationManager->addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeaderWithDelay(
                ValueVector{Value(nsformat("Found %@!", item))},
                at(asMap(at(gd->itemsData(), item)), "Icon").asString(), "ItemFound.wav", 1.0f, "Notification.png",
                "NotificationHeader_Normal.png", 0.5f);
            ValueMap& itemData   = gd->itemsData()[item].asValueMap();
            itemData["Amount"]   = Value(objc::intValue(at(itemData, "Amount")) + 1);
            _grassBattlesAllowed = false;
            schedule([this](float) { allowGrassBattles(); }, 1.6f, "allowGrassBattles");
            _enteringBattle = true;
            if (_staminaBar)
                _staminaBar->setVisible(false);
            stopPlayerActions(_player);
            playerSpriteIdle(_player);
            schedule([this](float) { grassHadNothing(); }, 1.6f, "grassHadNothing");
            schedule([this](float) { removeBubble(); }, 0.5f, "removeBubble");
            displayBubbleOfType("Exclamation");
            queuePatchRecovery();
            continue;
        }

        if (!gd->usingCanisterSystem())
        {
            tbi["BattleType"] = Value(0);
            if (g->glowing())
            {
                g->unglow();
                g->setGlowing(false);
                _glowingGrassID     = -1;
                _glowingGrassExists = false;
                tbi["Shiny"]        = Value("YES");
            }
            else
            {
                tbi["Shiny"] = Value("NO");
            }
            tbi["Shiny"]          = Value("NO");  // original quirk: always overwritten
            bool sleeping         = g->sleeping();
            tbi["Sleeping"]       = Value(sleeping ? "YES" : "NO");
            bool bumped           = _grassesMovedRecently && !g->sleeping() && !g->glowing();
            tbi["Bumped"]         = Value(bumped ? "YES" : "NO");
            tbi["TerrainElement"] = Value(terrainElement(mapProps));
            grassesMovedLongAgo();
            g->setToWake();
            g->still();
            g->setVibrating(false);
            if (!_grassBattlesAllowed)
                return;
            saveMapData();
            _enteringBattle = true;
            if (_staminaBar)
                _staminaBar->setVisible(false);
            AXLOGD("GRASS NAME: {}  LEVEL: {}", g->getMonsterName(), g->monsterLevel());
            int growth = gd->randomGrowthRateForWildMicromon();
            if (_safariMap)
            {
                uint32_t r = randomUniform(100);
                if (r < 6)
                    growth = 10;
                else if (r < 0xb)
                    growth = 9;
                else if (r < 0x10)
                    growth = 8;
                else
                    growth = static_cast<int>(randomUniform(3)) + 5;
            }
            ValueMap data =
                gd->generateDataForMicromonWithLevelAndGrowthRate(g->getMonsterName(), g->monsterLevel(), growth);
            if (lowercase(at(data, "Name").asString()) == "b002")
                _foughtWithB002 = true;
            gd->setIncomingMob(g->mobID());
            gd->setTemp_mob_data(data);
            tbi["WildBattleMobID"] = Value(g->mobID());
            tbi["BGM"] =
                Value(bumped ? "SurpriseBattleBGM.mp3" : (sleeping ? "Advantagebattlebgm.mp3" : "BattleBGM_Grass.mp3"));
            setBattleBackground();
            Audio::shared().playEffect("SpotBattle.wav");
            createBubblexOnTargetOfType("Player", "battle");
            stopPlayerActions(_player);
            runAction(ScaleTo::create(0.2f, 1.6f));
            schedule([this](float) { transitionToBattle(); }, 0.35f, "transitionToBattle");
            return;
        }

        // Canister system
        g->setToWake();
        g->still();
        g->setVibrating(false);
        int regionID               = getRegionID();
        bool hasItems              = false;
        const ValueVector& regions = asList(at(mapProps, "Regions"));
        if (regionID >= 0 && regionID < static_cast<int>(regions.size()))
        {
            const auto& region = asMap(regions[regionID]);
            if (region.count("Items"))
                hasItems = !asList(at(region, "Items")).empty();
        }
        int threshold = hasItems ? 0x4b : 0x50;
        uint32_t cr   = randomUniform(100);
        if (static_cast<int>(cr) < threshold)
        {
            spawnCanisterParticleForIndex(0);
            _grassToBeUsedForBattleTrigger = g;
            _enteringBattle                = true;
            hideInterface();
            if (_staminaBar)
                _staminaBar->setVisible(true);
            stopPlayerActions(_player);
            _canisterTracker->fillBasicBar();
            schedule([this](float) { triggerGrassBattle(); }, 0.95f, "triggerGrassBattle");
            _canisterTracker->schedule([this](float) { _canisterTracker->doEcho(); }, 0.55f, "doEcho");
            return;
        }
        int limit = hasItems ? 0x5f : 100;
        if (static_cast<int>(cr) >= limit)
        {
            // Item from the region's item list
            if (!mapProps.count("Regions"))
            {
                AXLOGD("ERROR: No regions found in map {}.", _mapName);
            }
            else
            {
                int id = getRegionID();
                if (id < 0)
                {
                    AXLOGD("ERROR: No region found in map {}.", _mapName);
                }
                else if (id < static_cast<int>(regions.size()))
                {
                    const auto& region = asMap(regions[id]);
                    if (!region.count("Items"))
                    {
                        AXLOGD("ERROR: RegionID {} in map {} doesn't have an items data field.", id, _mapName);
                    }
                    else
                    {
                        const auto& items = asList(at(region, "Items"));
                        if (!items.empty())
                        {
                            std::string item = items[randomUniform(static_cast<uint32_t>(items.size()))].asString();
                            // Sound string is ambiguous in the lifted code; same chime as the other found-item popup.
                            _notificationManager
                                ->addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
                                    ValueVector{Value(nsformat("Found %@!", item))},
                                    at(asMap(at(gd->itemsData(), item)), "Icon").asString(), "ItemFound.wav", 1.5f,
                                    "Notification.png", "NotificationHeader_Normal.png");
                            ValueMap& itemData = gd->itemsData()[item].asValueMap();
                            itemData["Amount"] = Value(objc::intValue(at(itemData, "Amount")) + 1);
                        }
                        else
                        {
                            AXLOGD("ERROR: Items field in region ID {} for map {} is empty.", id, _mapName);
                        }
                    }
                }
                else
                {
                    AXLOGD("ERROR: Region ID {} not found in map {}.", id, _mapName);
                }
            }
            return;
        }
        // Rare canister fill
        spawnCanisterParticleForIndex(1);
        int canister                      = objc::intValue(at(gd->playerData(), "CanisterValue"));
        gd->playerData()["CanisterValue"] = Value(canister + 1);
        _canisterTracker->refresh();
        if (canister > 2)
        {
            schedule([this](float) { triggerRareBattle(); }, 0.95f, "triggerRareBattle");
            _grassToBeUsedForBattleTrigger = g;
            _enteringBattle                = true;
            hideInterface();
            if (_staminaBar)
                _staminaBar->setVisible(true);
            stopPlayerActions(_player);
            _canisterTracker->fillBasicBar();
            _canisterTracker->schedule([this](float) { _canisterTracker->doEcho(); }, 0.55f, "doEcho");
        }
        gd->playerData()["CanisterValue"] = Value(canister + 1);
        return;
    }
}

// PORT: -[Game triggerGrassBattle]  @ 0x0009be28
void Game::triggerGrassBattle()
{
    unschedule("triggerGrassBattle");
    if (!_grassToBeUsedForBattleTrigger)
        return;
    triggerBattleForGrass("");
    _grassToBeUsedForBattleTrigger = nullptr;
}

// PORT: -[Game triggerBattleForGrass:]  @ 0x0009be78
// Signature note: the original takes the Grass; the only caller (triggerGrassBattle) passes
// _grassToBeUsedForBattleTrigger, which is still set during the call, so the (wrongly typed)
// parameter is ignored and that member is used.
void Game::triggerBattleForGrass(const std::string& grass0)
{
    Grass* grass = _grassToBeUsedForBattleTrigger;
    if (!grass)
        return;
    auto* gd          = GameData::sharedData();
    auto& tbi         = gd->tempBattleInformation();
    tbi["BattleType"] = Value(0);
    if (grass->glowing())
    {
        grass->unglow();
        grass->setGlowing(false);
        _glowingGrassID     = -1;
        _glowingGrassExists = false;
        tbi["Shiny"]        = Value("YES");
    }
    else
    {
        tbi["Shiny"] = Value("NO");
    }
    tbi["Shiny"]          = Value("NO");  // original quirk: always overwritten
    tbi["Sleeping"]       = Value(grass->sleeping() ? "YES" : "NO");
    bool bumped           = _grassesMovedRecently && !grass->sleeping() && !grass->glowing();
    tbi["Bumped"]         = Value(bumped ? "YES" : "NO");
    const auto& mapProps  = asMap(at(gd->mapPropertyData(), _mapName));
    tbi["TerrainElement"] = Value(terrainElement(mapProps));
    grassesMovedLongAgo();
    if (!_grassBattlesAllowed)
        return;
    saveMapData();
    _enteringBattle = true;
    AXLOGD("GRASS NAME: {}  LEVEL: {}", grass->getMonsterName(), grass->monsterLevel());
    int growth = gd->randomGrowthRateForWildMicromon();
    if (_safariMap)
        growth = static_cast<int>(randomUniform(6)) + 5;
    ValueMap data =
        gd->generateDataForMicromonWithLevelAndGrowthRate(grass->getMonsterName(), grass->monsterLevel(), growth);
    if (lowercase(at(data, "Name").asString()) == "b002")
        _foughtWithB002 = true;
    gd->setIncomingMob(grass->mobID());
    gd->setTemp_mob_data(data);
    tbi["WildBattleMobID"] = Value(grass->mobID());
    tbi["BGM"]             = Value("BattleBGM_Grass.mp3");
    tbi["Background"]      = at(mapProps, "BattleBG");
    Audio::shared().playEffect("SpotBattle.wav");
    createBubblexOnTargetOfType("Player", "battle");
    stopPlayerActions(_player);
    runAction(ScaleTo::create(0.2f, 1.6f));
    schedule([this](float) { transitionToBattle(); }, 0.35f, "transitionToBattle");
}

// PORT: -[Game getRandomIncomingMob]  @ 0x0009cfdc
int Game::getRandomIncomingMob()
{
    // The original sends -objectForKey:@"_mobs" to the grass block (an NSArray [rect, props]),
    // which never worked; the string is then passed to the stub randomMobIDFromString.
    return randomMobIDFromString("");
}

// PORT: -[Game reportGrassStatus]  @ 0x0009d028
void Game::reportGrassStatus()
{
    auto* gd = GameData::sharedData();
    ValueMap status;
    gd->tempGrassStatus().clear();
    for (const auto& kv : _encounterPatches)
    {
        ValueVector vibrating;
        const auto& list = asList(kv.second);
        for (size_t j = 0; j < list.size(); ++j)
        {
            int gi = list[j].asInt();
            if (gi >= 0 && gi < static_cast<int>(_grasses.size()) && _grasses.at(gi)->vibrating())
                vibrating.emplace_back(static_cast<int>(j));
        }
        status[kv.first] = Value(std::move(vibrating));
    }
    for (auto& kv : status)
        gd->tempGrassStatus()[kv.first] = kv.second;
}

// PORT: -[Game addTimerForGrass:]  @ 0x0009d2dc
void Game::addTimerForGrass(int grass0)
{
    auto& timers = GameData::sharedData()->allMapsGrassTimers();
    if (!timers.count(_mapName))
        timers[_mapName] = Value(ValueMap());
    timers[_mapName].asValueMap()[std::to_string(grass0)] = Value(0);
}

// PORT: -[Game updateTimerForGrasses]  @ 0x0009d42c
void Game::updateTimerForGrasses()
{
    auto& all = GameData::sharedData()->allMapsGrassTimers();
    std::vector<std::string> maps;
    for (const auto& kv : all)
        maps.push_back(kv.first);
    for (const auto& map : maps)
    {
        ValueMap& timers = all[map].asValueMap();
        std::vector<std::string> keys;
        for (const auto& kv : timers)
            keys.push_back(kv.first);
        std::vector<std::string> expired;
        for (const auto& key : keys)
        {
            int id    = Value(key).asInt();
            int ticks = objc::intValue(at(timers, key));
            if (ticks < 0x78)
            {
                timers[key] = Value(ticks + 1);
            }
            else
            {
                expired.push_back(key);
                if (map == _mapName)
                    recoverOneGrassFromOld(id);
            }
        }
        for (const auto& key : expired)
            timers.erase(key);
    }
}

// PORT: -[Game recoverOneGrassFromOld:]  @ 0x0009d834
void Game::recoverOneGrassFromOld(int old0)
{
    auto* gd = GameData::sharedData();
    if (!gd->boolForSwitch("CanLeaveResearch") && !gd->boolForSwitch("BotWaitingInGrass"))
    {
        AXLOGD("recoverOneGrassFromOld: STOP!");
        return;
    }
    // Walk the patches in order (patch ids are 1-based) until the one containing the old grass.
    int offset = 0;
    for (int patch = 1; patch <= static_cast<int>(_encounterPatches.size()); ++patch)
    {
        auto list = grassesOf(_encounterPatches, _grasses, patch);
        int count = static_cast<int>(list.size());
        if (offset <= old0 && old0 <= count + offset)
        {
            if (list.empty())
                return;
            for (int tries = 0; tries < 1000; ++tries)  // original loops until a non-vibrating grass is found
            {
                Grass* g = list[randomUniform(static_cast<uint32_t>(count))];
                if (!g->vibrating())
                {
                    g->vibrate();
                    return;
                }
            }
            return;
        }
        offset += count;
    }
}

// PORT: -[Game checkForGrassView]  @ 0x000a2150
void Game::checkForGrassView()
{
    Vec2 pp  = _player ? _player->getPosition() : Vec2::ZERO;
    Size win = winSize();
    float x  = std::max(pp.x - win.width * 0.5f, 0.0f);
    float y  = std::max(pp.y - win.height * 0.5f, 0.0f);
    Rect view(x, y, win.width, win.height);
    ValueVector visibles, invisibles;
    for (int i = 0; i < static_cast<int>(_grassBlocks.size()); ++i)
    {
        Rect block = rectOf(at(asList(_grassBlocks[i]), 0));
        (view.intersectsRect(block) ? visibles : invisibles).emplace_back(i);
    }
    if (!(visibles == _lastVisibles) || !(invisibles == _lastInvisibles))
        executeGrassViewChangeWhereVisibleAreAndInvisiblesAre(box(Value(visibles)), box(Value(invisibles)));
}

// PORT: -[Game executeGrassViewChangeWhereVisibleAre:andInvisiblesAre:]  @ 0x000a2538
// The two arguments are ValueBox objects holding lists of block indices (see ValueBox).
void Game::executeGrassViewChangeWhereVisibleAreAndInvisiblesAre(ax::Object* are0, ax::Object* are1)
{
    auto* vis              = dynamic_cast<ValueBox*>(are0);
    auto* invis            = dynamic_cast<ValueBox*>(are1);
    ValueVector visibles   = vis ? asList(vis->value) : ValueVector();
    ValueVector invisibles = invis ? asList(invis->value) : ValueVector();
    _lastVisibles          = visibles;
    _lastInvisibles        = invisibles;
    // The original walks [grassGroups allValues] with a running index, i.e. group i is block i.
    for (int i = 0; i < static_cast<int>(_grassGroups.size()); ++i)
    {
        bool visible = objc::containsObject(visibles, Value(i));
        for (auto* g : grassesOf(_grassGroups, _grasses, i))
        {
            if (visible)
                g->resumeActions();
            else
                g->stopActions();
        }
    }
}

// PORT: -[Game killEncounterLeaves:]  @ 0x000a27b4
void Game::killEncounterLeaves(ax::Object* leaves0)
{
    if (auto* node = dynamic_cast<Node*>(leaves0))
        node->removeFromParentAndCleanup(true);
    // [encounterLeaves removeObject:]: spawnEncounterLeaves does not track the leaves (see there).
}

// PORT: -[Game spawnEncounterLeaves]  @ 0x000a27f4
void Game::spawnEncounterLeaves()
{
    if (!_canSpawnEncounterLeaves)
        return;
    _canSpawnEncounterLeaves = false;
    auto* leaves             = mm::create<EncounterLeaves>();
    Vec2 pp                  = _player ? _player->getPosition() : Vec2::ZERO;
    leaves->setPosition(_player ? Vec2(pp.x, pp.y + 5.0f) : Vec2(0.0f, 5.0f));
    addChild(leaves, 0);
    leaves->loadSprites();
    // Original also appended the leaves to the _encounterLeaves array; that ValueVector can't hold
    // objects and nothing else reads it (the parent keeps the node alive).
}

// PORT: -[Game allowSpawnEncounterLeaves]  @ 0x000a291c
void Game::allowSpawnEncounterLeaves()
{
    _canSpawnEncounterLeaves = true;
}

// PORT: -[Game demoBlockMessage]  @ 0x000a57b4
void Game::demoBlockMessage()
{
    if (!_canShowDemoBlockMessage)
    {
        if (!_demoBlockScheduled)
        {
            _demoBlockScheduled = true;
            schedule([this](float) { allowDemoBlockMessage(); }, 1.5f, "allowDemoBlockMessage");
        }
        return;
    }
    _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
        "You may not enter during the demo!", "Bottom", "", "SYSTEM", "");
    for (Node* n : std::initializer_list<Node*>{_actionButton, _keyItems, _backpackButton, _microDexButton,
                                                _newQuestButton, _eagleMap, _currencyView, _questButtonMenu})
        if (n)
            n->setVisible(false);
    hideStaminaBar();
    _canShowDemoBlockMessage = false;
}

// PORT: -[Game allowDemoBlockMessage]  @ 0x000a593c
void Game::allowDemoBlockMessage()
{
    _canShowDemoBlockMessage = true;
    _demoBlockScheduled      = false;
    unschedule("allowDemoBlockMessage");
}

// PORT: -[Game currentGrassBlock]  @ 0x000a7a60
// Returns a box holding the block ([rect, properties]) or nullptr (see ValueBox).
ax::Object* Game::currentGrassBlock()
{
    int idx = isPlayerWithinGrassBlock();
    if (idx < 0 || idx >= static_cast<int>(_grassBlocks.size()))
        return nullptr;
    return box(_grassBlocks[idx]);
}

// PORT: -[Game monsterYellBubble]  @ 0x000a874c
void Game::monsterYellBubble()
{
    if (!pet())
        return;
    if (_monsterBubble)
    {
        _monsterBubble->removeFromParentAndCleanup(true);
        _monsterBubble = nullptr;
    }
    if (_forcingB002Pet)
        return;
    _monsterBubble = Sprite::create("emo_love_3.png");
    Vec2 pp        = pet()->getPosition();
    _monsterBubble->setPosition(Vec2(pp.x, pp.y + (_usingIPad ? 32.0f : 16.0f)));
    _map->map()->addChild(_monsterBubble, 100);
    _monsterBubble->setScale(0.6f);
    _monsterBubble->runAction(
        Sequence::create(FadeOut::create(2.5f), CallFuncN::create([this](Node* n) { removeBubble(n); }), nullptr));
    schedule([this](float) { updateMonsterYellBubble(); }, 0.005f, "updateMonsterYellBubble");
    updateMonsterYellBubble();
}

// PORT: -[Game updateMonsterYellBubble]  @ 0x000a898c
void Game::updateMonsterYellBubble()
{
    if (_movingToMap || _preDealloced)
        return;
    if (!pet() || !_monsterBubble)
        return;
    if (pet()->sprite() && !pet()->sprite()->direction().empty())
        _monsterBubble->setFlippedX(lowercase(pet()->sprite()->direction()) == "left");
    Vec2 pp = pet()->getPosition();
    _monsterBubble->setPosition(Vec2(pp.x, pp.y + (_usingIPad ? 32.0f : 16.0f)));
}

// PORT: -[Game grassHadNothing]  @ 0x000a8ba0
void Game::grassHadNothing()
{
    unschedule("grassHadNothing");
    removeBubble();
    _enteringBattle = false;
}

// PORT: -[Game updateGrassRecovery]  @ 0x000a8be8
void Game::updateGrassRecovery()
{
    std::vector<int> recover;
    for (size_t p = 0; p < _patchRecoveries.size(); ++p)
    {
        ValueVector remaining;
        for (const auto& v : asList(_patchRecoveries[p]))
        {
            int n = v.asInt();
            if (n - 2 < 1)
                recover.push_back(static_cast<int>(p));
            else
                remaining.emplace_back(n - 1);  // the original's argument is lost in the lift; countdown assumed
        }
        _patchRecoveries[p] = Value(std::move(remaining));
    }
    for (int key : recover)
        recoverGroup(this, _grassGroups, _grasses, key);
}

// PORT: -[Game recoverGrassForGrassGroup:]  @ 0x000a8e84
// The argument is a ValueBox holding the group number (NSNumber).
void Game::recoverGrassForGrassGroup(ax::Object* group0)
{
    auto* b = dynamic_cast<ValueBox*>(group0);
    if (!b)
        return;
    recoverGroup(this, _grassGroups, _grasses, b->value.asInt());
}

// PORT: -[Game moveAllGrasses]  @ 0x000a90e0
void Game::moveAllGrasses()
{
    auto* gd = GameData::sharedData();
    if (gd->ToOnlineArena())
        return;
    _queuedGrassRecoveries.clear();
    if (_dialogManager && _dialogManager->isActive())
        return;
    for (int i = 0; i < static_cast<int>(_grassGroups.size()); ++i)
    {
        auto group = grassesOf(_grassGroups, _grasses, i);
        int moved  = countVibrating(group);
        for (auto* g : group)
        {
            if (!g->sleeping())
            {
                g->resetSkew();
                scheduleStill(g, 0.5f);
                g->setVibrating(false);
            }
        }
        if (moved < 1)
            moved = 1;
        for (int n = 0; n < moved; ++n)
            _queuedGrassRecoveries.emplace_back(i);
    }
    _grassesMovedRecently = true;
    schedule([this](float) { executeGrassRecoveryQueue(); }, 1.0f, "executeGrassRecoveryQueue");
    schedule([this](float) { grassesMovedLongAgo(); }, 2.0f, "grassesMovedLongAgo");
}

// PORT: -[Game executeGrassRecoveryQueue]  @ 0x000a94f0
void Game::executeGrassRecoveryQueue()
{
    unschedule("executeGrassRecoveryQueue");
    for (const auto& v : _queuedGrassRecoveries)
        recoverGroup(this, _grassGroups, _grasses, v.asInt());
    _queuedGrassRecoveries.clear();
}

// PORT: -[Game moveGlowingGrass]  @ 0x000a9624
void Game::moveGlowingGrass()
{
    if (_dialogManager && _dialogManager->isActive())
        return;
    if (!_glowingGrassExists)
        return;
    Grass* old = _grasses.at(_glowingGrassID);
    old->resetSkew();
    scheduleStill(old, 0.5f);
    old->setVibrating(false);
    old->unglow();
    old->setGlowing(false);
    std::vector<int> candidates;
    for (int i = 0; i < static_cast<int>(_grasses.size()); ++i)
        if (!_grasses.at(i)->vibrating())
            candidates.push_back(i);
    if (candidates.empty())
        return;
    int idx    = candidates[randomUniform(static_cast<uint32_t>(candidates.size()))];
    Grass* now = _grasses.at(idx);
    assignMonsterToGrass(now);
    now->glow();
    _glowingGrassID = idx;
}

// PORT: -[Game vibratingGrassesFromArray:]  @ 0x000a989c
// Signature note: the original takes an array of Grass objects. Here the list holds indices
// into _grasses; the internal callers use countVibrating on the grass lists directly.
int Game::vibratingGrassesFromArray(const ax::ValueVector& array0)
{
    std::vector<Grass*> list;
    for (const auto& v : array0)
    {
        int i = v.asInt();
        if (i >= 0 && i < static_cast<int>(_grasses.size()))
            list.push_back(_grasses.at(i));
    }
    return countVibrating(list);
}

// PORT: -[Game updateGlowingGrassTimer]  @ 0x000a997c
void Game::updateGlowingGrassTimer()
{
    if (_glowingGrassExists)
        return;
    auto* gd = GameData::sharedData();
    int t    = gd->glowingGrassTimer();
    if (t > 1)
    {
        gd->setGlowingGrassTimer(t - 1);
        return;
    }
    std::vector<Grass*> all(_grasses.begin(), _grasses.end());
    if (countVibrating(all) > 0)
    {
        _glowingGrassExists = true;
        spawnGlowingGrass();
        gd->setNewGlowingGrassTimer();
    }
}

// PORT: -[Game spawnGlowingGrass]  @ 0x000a9a74
void Game::spawnGlowingGrass()
{
    std::vector<int> candidates;
    for (int i = 0; i < static_cast<int>(_grasses.size()); ++i)
        if (_grasses.at(i)->vibrating())
            candidates.push_back(i);
    if (candidates.empty())
        return;
    int pick = static_cast<int>(randomUniform(static_cast<uint32_t>(candidates.size())));
    _grasses.at(candidates[pick])->glow();
    _glowingGrassID = candidates[pick];
}

// PORT: -[Game grassesMovedLongAgo]  @ 0x000a9cb8
void Game::grassesMovedLongAgo()
{
    unschedule("grassesMovedLongAgo");
    _grassesMovedRecently = false;
}

// PORT: -[Game spawnGrassEffectAt:]  @ 0x000ae194
void Game::spawnGrassEffectAt(const ax::Vec2& at0)
{
    auto* cache  = SpriteFrameCache::getInstance();
    auto* sprite = Sprite::createWithSpriteFrameName("GrassEffect1.png");
    Vector<SpriteFrame*> frames;
    frames.pushBack(cache->getSpriteFrameByName("GrassEffect1.png"));
    frames.pushBack(cache->getSpriteFrameByName("GrassEffect2.png"));
    frames.pushBack(cache->getSpriteFrameByName("GrassEffect3.png"));
    auto* anim = Animation::createWithSpriteFrames(frames, 0.15f);
    anim->setRestoreOriginalFrame(false);
    sprite->runAction(Sequence::create(Animate::create(anim), FadeOut::create(0.05f),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    sprite->setPosition(at0);
    _interactiveLayer->addChild(sprite, 5);
}

// PORT: -[Game validateMapGrasses]  @ 0x000ae388
// Developer aid: the problems are logged (the original also drew them over the screen with an
// Arial label, a font the game does not ship).
void Game::validateMapGrasses()
{
    std::vector<std::string> problems;
    for (const auto& blockValue : _grassBlocks)
    {
        const auto& props = asMap(at(asList(blockValue), 1));
        float x           = objc::floatValue(at(props, "x"));
        float y           = objc::floatValue(at(props, "y"));
        std::string pos   = nsformat("(%.0f,%.0f)", x, y);
        if (!props.count("_range"))
        {
            problems.push_back(pos + " - has no _range entry at all!");
            continue;
        }
        std::string range = at(props, "_range").asString();
        if (range.empty())
            problems.push_back(pos + " - has an empty _range entry!");
        else if (split(range, " ").size() > 1)
            problems.push_back(pos + " - there are blank spaces in _range");
        else if (split(range, ",").size() != 2)
            problems.push_back(pos + " -  the _range is not divided in two components!");
    }
    if (problems.empty())
    {
        AXLOGD("MAP GRASS VALIDATION: NO PROBLEMS FOUND");
        return;
    }
    for (const auto& p : problems)
        AXLOGD("MAP GRASS VALIDATION: PROBLEM: {}", p);
}

// PORT: -[Game validateMapRegions]  @ 0x000ae888
// Developer aid: problems are logged instead of drawn (see validateMapGrasses).
void Game::validateMapRegions()
{
    auto* gd                              = GameData::sharedData();
    static const char* const categories[] = {"A", "B", "C", "D", "E", "F"};
    std::vector<std::string> problems;
    for (size_t i = 0; i < _regionRects.size(); ++i)
    {
        const auto& region = asMap(_regionRects[i]);
        for (const char* cat : categories)
        {
            if (!region.count(cat))
            {
                problems.push_back(
                    nsformat("Region %d doesn't have category %@.", static_cast<int>(i), std::string(cat)));
                continue;
            }
            std::string value = at(region, cat).asString();
            if (value.empty())
            {
                problems.push_back(
                    nsformat("Region %d has the category entry %@ empty.", static_cast<int>(i), std::string(cat)));
                continue;
            }
            if (split(value, " ").size() > 1)
            {
                problems.push_back(
                    nsformat("Region %d has whitespace in category entry %@.", static_cast<int>(i), std::string(cat)));
                continue;
            }
            for (const auto& mob : split(value, ","))
                if (!gd->mobimon().count(mob))
                    problems.push_back(nsformat("Unidentified micromon %@ at region %d for category entry %@", mob,
                                                static_cast<int>(i), std::string(cat)));
        }
        if (!region.count("MONSTERLEVELS"))
        {
            problems.push_back(nsformat("Region %d doesn't have a MONSTERLEVELS entry.", static_cast<int>(i)));
        }
        else
        {
            std::string levels = at(region, "MONSTERLEVELS").asString();
            if (levels.empty())
                problems.push_back(nsformat("Region %d has an empty MONSTERLEVELS entry.", static_cast<int>(i)));
            else if (split(levels, " ").size() > 1)
                problems.push_back(nsformat("Region %d has whitespace in MONSTERLEVELS entry.", static_cast<int>(i)));
        }
        if (!region.count("ITEMS"))
        {
            problems.push_back(nsformat("Region %d doesn't have an ITEMS entry.", static_cast<int>(i)));
        }
        else
        {
            std::string items = at(region, "ITEMS").asString();
            if (items.empty())
            {
                problems.push_back(nsformat("Region %d has an empty ITEMS entry.", static_cast<int>(i)));
            }
            else
            {
                for (const auto& item : split(items, ","))
                    if (!gd->itemsData().count(item))
                        problems.push_back(nsformat("Region %d has unidentified item %@", static_cast<int>(i), item));
            }
        }
    }
    if (problems.empty())
    {
        AXLOGD("MAP REGION VALIDATION: NO PROBLEMS FOUND");
        return;
    }
    for (const auto& p : problems)
        AXLOGD("MAP REGION VALIDATION: PROBLEM: {}", p);
}

// PORT: -[Game wildMobDataFromGrassRegionData:]  @ 0x000af328
ax::ValueMap Game::wildMobDataFromGrassRegionData(const ax::ValueMap& data0)
{
    return {};  // the original is a stub returning nil
}

}  // namespace mm
