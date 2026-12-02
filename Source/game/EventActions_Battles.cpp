// Event-script action handlers, group "Battles" (stubs).
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/Player.h"

using namespace ax;

namespace mm
{
namespace
{
// Mutable access to a nested array / dictionary of GameData::playerData() (the original's
// objectForKey: returned the live NSMutableArray / NSMutableDictionary; nil if missing).
ax::ValueVector* mutableList(ax::ValueMap& dict, const char* key)
{
    auto it = dict.find(key);
    if (it == dict.end() || it->second.getType() != ax::Value::Type::VECTOR)
        return nullptr;
    return &it->second.asValueVector();
}

ax::ValueMap* mutableMap(ax::ValueMap& dict, const char* key)
{
    auto it = dict.find(key);
    if (it == dict.end() || it->second.getType() != ax::Value::Type::MAP)
        return nullptr;
    return &it->second.asValueMap();
}

// [array containsObject:@"string"] on an array of strings
bool containsString(const ax::ValueVector& list, const std::string& s)
{
    for (const auto& v : list)
    {
        if (v.getType() == ax::Value::Type::STRING && v.asString() == s)
            return true;
    }
    return false;
}

// -[NSString capitalizedString]: first letter of each word upper case, the rest lower case.
std::string capitalized(const std::string& s)
{
    std::string r = s;
    bool startOfWord = true;
    for (char& c : r)
    {
        const bool alpha = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        const bool digit = c >= '0' && c <= '9';
        if (alpha)
            c = startOfWord ? static_cast<char>(toupper(c)) : static_cast<char>(tolower(c));
        startOfWord = !(alpha || digit);
    }
    return r;
}

bool inList(const std::string& s, std::initializer_list<const char*> names)
{
    for (const char* n : names)
    {
        if (s == n)
            return true;
    }
    return false;
}

// Shared by TrainerBattle (the "Name" of the trainer is already lower-cased).
// The statics of -[Game interpretEvent:]: superMinions, evilChampions, subBosses.
const char* const kSuperMinions[] = {"yellowminion", "pinkminion", "blueminion", "greenminion", "redminion"};
const char* const kEvilChampions[] = {"evilslider", "evillethar", "evilmoonborn", "eviljade"};
const char* const kSubBosses[]     = {"zethmiddleway", "cyborgaera", "aaron",   "firax",  "tornadoes", "isaac",
                                      "evan",          "diggers",    "aiden",   "lincoln", "aaron",     "leahminions"};
}  // namespace

// PORT-ACTION: SetEventAfterBattle
// Original branch: ie.m lines 1693-1728.
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::SetEventAfterBattle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // Exact (case-sensitive) match of the event's "_actions" name against "Name".
    const std::string name = at(action, "Name").asString();
    for (Event* e : game._eventNodes)
    {
        if (at(e->eventData(), "_actions").asString() == name)
        {
            game._eventAfterBattle = e;
            break;
        }
    }
    return Flow::Continue;
}

// PORT-ACTION: ExecuteMeAfterBattle
// Original branch: ie.m lines 2774-2781.
// Catalogue: 86 uses; keys: Conditions (35).
EventActions::Flow EventActions::ExecuteMeAfterBattle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)action;
    game._eventAfterBattle = event;
    return Flow::Continue;
}

// PORT-ACTION: IgnoreMeAfterBattle
// Original branch: ie.m lines 2876-2882.
// Shared tails jumped to: LAB_00085684 (line 2778).
// Catalogue: 87 uses; keys: Conditions (14), Value (1).
EventActions::Flow EventActions::IgnoreMeAfterBattle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._eventAfterBattle = nullptr;
    return Flow::Continue;
}

// PORT-ACTION: HealParty
// Original branch: ie.m lines 2785-2820.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: 34 uses; keys: Conditions (33).
EventActions::Flow EventActions::HealParty(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    GameData* gd = GameData::sharedData();
    if (ax::ValueVector* party = mutableList(gd->playerData(), "PlayerMobimon"))
    {
        for (auto& mob : *party)
        {
            if (mob.getType() == ax::Value::Type::MAP)
                gd->healMicromon(mob.asValueMap());
        }
    }
    gd->clearPartyStatusEffects();
    return Flow::Continue;
}

// PORT-ACTION: TrainerBattle
// Original branch: ie.m lines 4017-4256.
// Shared tails jumped to: LAB_000888b2 (line 4124), LAB_00089494 (line 4160).
// Catalogue: 77 uses; keys: Name (77), Conditions (34).
EventActions::Flow EventActions::TrainerBattle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game._grassBattlesAllowed = true;
    GameData* gd              = GameData::sharedData();
    ax::ValueMap& info        = gd->tempBattleInformation();
    info["TrainerName"]       = at(action, "Name");
    info["Shiny"]             = ax::Value("NO");
    info["Sleeping"]          = ax::Value("NO");
    info["Bumped"]            = ax::Value("NO");
    info["BattleType"]        = ax::Value(1);
    info["Background"]        = at(asMap(at(gd->mapPropertyData(), game._mapName)), "BattleBG");

    const std::string name = lowercase(at(action, "Name").asString());
    std::string bgm;
    if (name == "slider" ||
        inList(name, {"lethar", "moonborn", "jade", "evilslider", "evillethar", "evilmoonborn", "eviljade", "leah",
                      "zethmiddleway", "cyborgaera", "aaron", "vaithe", "revaithe"}))
    {
        // LAB_000888b2
        if (name == "leah")
            bgm = "BattleLeah.mp3";
        else if (name == "vaithe" || name == "revaithe" || name == "b003")
            bgm = "BattleVaithe.mp3";
        else
            bgm = "BattleBGM_Champion.mp3";
    }
    else
    {
        bgm = "BattleBGM_Trainer.mp3";
    }
    // LAB_00089494
    info["BGM"] = ax::Value(bgm);
    if (name == "b003")
        info["BGM"] = ax::Value("BattleVaithe.mp3");
    for (const char* n : kSuperMinions)
    {
        if (name == n)
            info["BGM"] = ax::Value("SuperMinions.mp3");
    }
    for (const char* n : kEvilChampions)
    {
        if (name == n)
            info["BGM"] = ax::Value("EvilChampionBattleBGM.mp3");
    }
    for (const char* n : kSubBosses)
    {
        if (name == n)
            info["BGM"] = ax::Value("SubBossBattleBGM.mp3");
    }

    const ax::Value& terrain = at(asMap(at(gd->mapPropertyData(), game._mapName)), "TerrainElement");
    info["TerrainElement"] =
        terrain.isNull() ? ax::Value("Normal") : ax::Value(capitalized(lowercase(terrain.asString())));
    game.transitionToBattle();
    return Flow::Stop;  // LAB_00087d0c
}

// PORT-ACTION: ReVaitheBattle
// Original branch: ie.m lines 4260-4320.
// Shared tails jumped to: LAB_00088b8c (line 3857).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::ReVaitheBattle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._grassBattlesAllowed = true;
    game._toReVaitheBattle    = true;
    GameData* gd              = GameData::sharedData();
    gd->setWillFightReVaithe(true);
    ax::ValueMap& info     = gd->tempBattleInformation();
    info["TrainerName"]    = ax::Value("ReVaithe");
    info["Shiny"]          = ax::Value("NO");
    info["Sleeping"]       = ax::Value("NO");
    info["Bumped"]         = ax::Value("NO");
    info["BattleType"]     = ax::Value(1);
    info["Background"]     = ax::Value("BattleBackground_Digital.png");
    info["BGM"]            = ax::Value("BattleBGM_Champion.mp3");
    info["TerrainElement"] = ax::Value("Normal");
    game.transitionToBattle();  // LAB_00088b8c
    return Flow::Stop;
}

// PORT-ACTION: Battle
// Original branch: ie.m lines 3833-3861.
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Battle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData* gd = GameData::sharedData();
    gd->setTempBattleBGM(at(action, "BGM").asString());
    gd->setTempMobToFight(at(action, "Mob").asInt());
    game.saveMapData();
    gd->setExtraPostion(ax::Vec2(0.0f, 0.0f));
    game.transitionToBattle();  // LAB_00088b8c
    return Flow::Stop;
}

// PORT-ACTION: WildCheckpoint
// Original branch: ie.m lines 2462-2507.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::WildCheckpoint(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const ax::Value map = at(action, "Map");
    const int x         = at(action, "X").asInt();
    const int y         = at(action, "Y").asInt();
    const int extraX    = at(action, "ExtraX").asInt();
    const int extraY    = at(action, "ExtraY").asInt();
    // A missing "WildCheckpoint" dictionary is nil in the original: the setObject: calls do nothing.
    if (ax::ValueMap* cp = mutableMap(GameData::sharedData()->playerData(), "WildCheckpoint"))
    {
        (*cp)["Map"]    = map;
        (*cp)["X"]      = ax::Value(x);
        (*cp)["Y"]      = ax::Value(y);
        (*cp)["ExtraX"] = ax::Value(extraX);
        (*cp)["ExtraY"] = ax::Value(extraY);
    }
    return Flow::Continue;
}

// PORT-ACTION: CaptureVaithe
// Original branch: ie.m lines 1551-1598.
// Shared tails jumped to: LAB_0007cd22 (line 1542).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::CaptureVaithe(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    GameData* gd           = GameData::sharedData();
    ax::ValueVector* caught = mutableList(gd->playerData(), "CapturedMicromon");
    if (caught && !containsString(*caught, "Vaithe"))
        caught->push_back(ax::Value("Vaithe"));
    ax::ValueVector* party = mutableList(gd->playerData(), "PlayerMobimon");
    const size_t count     = party ? party->size() : 0;
    ax::ValueMap data      = gd->generateDataForMicromonWithLevelAndGrowthRate("Vaithe", 0x3c, 10);
    // Party first, the storage when the party (6) is full.
    if (ax::ValueVector* dest = mutableList(gd->playerData(), count < 6 ? "PlayerMobimon" : "Storage"))
        dest->push_back(ax::Value(std::move(data)));
    return Flow::Continue;
}

// PORT-ACTION: FoughtVaithe
// Original branch: ie.m lines 4009-4013.
// Shared tails jumped to: LAB_00083b62 (line 3983).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::FoughtVaithe(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._foughtVaithe = true;  // LAB_00083b62
    return Flow::Continue;
}

// PORT-ACTION: InitialMicromonSelection
// Original branch: ie.m lines 3769-3829.
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::InitialMicromonSelection(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    GameData::sharedData()->switches()["SelectingInitialMicromon"] = ax::Value("YES");
    game.goToInitialMicromonSelection();
    game.closeMessageBox();
    const ax::Rect front = game._player ? game._player->getFrontRect() : ax::Rect();
    Event* hit           = static_cast<Event*>(game.eventCollidesWith(front));
    if (!hit)
        return Flow::Stop;
    if (at(hit->eventData(), "_trigger").asString() != "ACTION")
        return Flow::Stop;  // (original: TFLog "Boom")
    if (game._canInteract || !game._playerRunning)
    {
        if (game._canTalkToEvent)
            interpretEvent(game, hit);  // LAB_00089178
    }
    return Flow::Stop;
}

// PORT-ACTION: GetMicromon
// Original branch: ie.m lines 4741-4812.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::GetMicromon(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData* gd = GameData::sharedData();
    // [[action objectForKey:@"Data"] mutableDeepCopy]: ValueMap copies are deep.
    ax::ValueMap data = asMap(at(action, "Data"));
    if (ax::ValueVector* party = mutableList(gd->playerData(), "PlayerMobimon"))
    {
        if (party->size() < 6)
            party->push_back(ax::Value(data));
    }
    const ax::Value name = at(data, "Name");
    const std::string n  = name.asString();
    if (ax::ValueVector* seen = mutableList(gd->playerData(), "SeenMicromon"))
    {
        if (!containsString(*seen, n))
            seen->push_back(name);
    }
    if (ax::ValueVector* caught = mutableList(gd->playerData(), "CapturedMicromon"))
    {
        if (!containsString(*caught, n))
            caught->push_back(name);
    }
    return Flow::Continue;
}

// PORT-ACTION: RemoveMicromonWithNameFromParty
// Original branch: ie.m lines 1502-1547.
// Catalogue: 1 uses; keys: Conditions (1), Name (1).
EventActions::Flow EventActions::RemoveMicromonWithNameFromParty(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    const std::string name = lowercase(at(action, "Name").asString());
    if (ax::ValueVector* party = mutableList(GameData::sharedData()->playerData(), "PlayerMobimon"))
    {
        for (size_t i = 0; i < party->size(); ++i)
        {
            if (lowercase(at(asMap((*party)[i]), "Name").asString()) == name)
            {
                party->erase(party->begin() + i);
                break;
            }
        }
    }
    return Flow::Continue;
}

// PORT-ACTION: Kill
// Original branch: ie.m lines 4871-4880.
// Shared tails jumped to: LAB_00089178 (line 3819).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Kill(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)action;
    // PORT: the running event stays alive through interpretEvent's RetainGuard.
    event->removeFromParentAndCleanup(true);
    game._eventNodes.eraseObject(event, true);  // LAB_00089178 ([events removeObject:event])
    return Flow::Stop;
}

}  // namespace mm
