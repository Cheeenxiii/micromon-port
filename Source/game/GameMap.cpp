#include "game/Game.h"

#include "core/Audio.h"
#include "core/Input.h"
#include "game/CanisterTracker.h"
#include "game/CircleBar.h"
#include "game/CloudEngine.h"
#include "game/CurrencyView.h"
#include "game/Event.h"
#include "game/GameData.h"
#include "game/InfiniteDessertLayer.h"
#include "game/KeyItems.h"
#include "game/LeavesLayer.h"
#include "game/MatrixFragments.h"
#include "game/NotificationManager.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/PopupManager.h"
#include "game/SpriteCharacter.h"
#include "ui/VirtualJoystick.h"

#include <cmath>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;
}  // namespace

using namespace ax;

// Game methods: Map (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
// An NSValue holding a CGRect, stored in plist-shaped data: {x, y, width, height}.
ax::Value rectToValue(const ax::Rect& r)
{
    ax::ValueMap m;
    m["x"]      = ax::Value(r.origin.x);
    m["y"]      = ax::Value(r.origin.y);
    m["width"]  = ax::Value(r.size.width);
    m["height"] = ax::Value(r.size.height);
    return ax::Value(std::move(m));
}

ax::Rect valueToRect(const ax::Value& v)
{
    const auto& m = asMap(v);
    return ax::Rect(at(m, "x").asFloat(), at(m, "y").asFloat(), at(m, "width").asFloat(), at(m, "height").asFloat());
}

// Direction name for GameData::friendlyLastDirection (shared by reloadAvatarSprite/reloadPetSprite).
const char* friendlyDirectionName(int d)
{
    switch (d)
    {
    case 4:
        return "Left";
    case 6:
        return "Right";
    case 8:
        return "Up";
    default:
        return "Down";
    }
}

// Sequence from a list of actions (the original's variadic +[CCSequence actions:...]).
ax::Sequence* seq(std::initializer_list<ax::FiniteTimeAction*> actions)
{
    ax::Vector<ax::FiniteTimeAction*> v;
    for (auto* a : actions)
        v.pushBack(a);
    return ax::Sequence::create(v);
}

ax::Action* forever(ax::ActionInterval* a)
{
    return ax::RepeatForever::create(a);
}

// Token returned by Game::currentStair (the original returns the stair dictionary,
// callers only test it against nil).
struct StairToken : ax::Object
{
};

// Sprite effects of the SPRITES / SPRITESBOTTOM object groups (-[Game createMapSprites]).
// `sprite` is already positioned. Returns the node to add to the parent when the
// effect wraps the sprite (nullptr: add the sprite itself).
// `withLampara`: the "LAMPARA" effect only exists in the SPRITES loop.
ax::Node* applySpriteEffect(ax::Sprite* sprite, const ax::ValueMap& data, bool usingIPad, bool withLampara,
                            const std::function<void(ax::Node*)>& fixOla)
{
    using namespace ax;
    if (!data.count("_effect"))
        return nullptr;
    const std::string effect = at(data, "_effect").asString();

    // Grid effects need a NodeGrid in Axmol: the sprite goes in a grid node covering its rect.
    auto gridWrap = [&](ax::ActionInterval* a) -> Node* {
        const Size cs = sprite->getContentSize();
        const Vec2 p  = sprite->getPosition();
        auto* grid    = NodeGrid::create(Rect(p.x - cs.width * 0.5f, p.y - cs.height * 0.5f, cs.width, cs.height));
        grid->addChild(sprite);
        grid->runAction(forever(a));
        return grid;
    };

    auto scalePair = [&](float d1, float s1, float d2, float s2) {
        sprite->runAction(forever(seq({ScaleTo::create(d1, s1), ScaleTo::create(d2, s2)})));
    };
    auto costa = [&](float x1, float y1) {
        // MoveBy there, MoveBy back (a bit shorter), pause.
        sprite->runAction(forever(seq({MoveBy::create(2.8f, Vec2(x1, y1)), MoveBy::create(2.3f, Vec2(-x1, -y1)),
                                       DelayTime::create(0.2f)})));
    };
    auto fadeBlink = [&](float d, uint8_t low, float pause) {
        sprite->runAction(forever(seq({FadeTo::create(d, low), DelayTime::create(pause), FadeTo::create(d, 255),
                                       DelayTime::create(pause)})));
    };

    if (effect == "NaviaBoat")
    {
        sprite->runAction(forever(
            seq({RotateBy::create(3.0f, 3.5f), RotateBy::create(6.0f, -7.0f), RotateBy::create(3.0f, 3.5f)})));
        sprite->runAction(forever(seq({MoveBy::create(2.8f, Vec2(0, -10.0f)), DelayTime::create(0.65f),
                                       MoveBy::create(5.6f, Vec2(0, 20.0f)), MoveBy::create(2.8f, Vec2(0, -10.0f)),
                                       DelayTime::create(0.65f)})));
    }
    else if (effect == "AeraSuperCloud")
    {
        const float d  = static_cast<float>(randomUniform(5)) * 0.15f + 0.9f;
        const float dy = usingIPad ? 26.0f : 13.0f;
        sprite->runAction(forever(seq({MoveBy::create(d, Vec2(0, dy)), MoveBy::create(d, Vec2(0, -dy))})));
        sprite->setOpacity(255);
    }
    else if (effect == "Liquid1")
    {
        sprite->runAction(forever(Liquid::create(5.0f, Vec2(5, 5), 3, 3.0f)));
    }
    else if (withLampara && effect == "LAMPARA")
    {
        sprite->runAction(
            forever(seq({FadeTo::create(0.35f, 210), FadeTo::create(0.35f, 255), DelayTime::create(1.1f)})));
    }
    else if (effect == "Liquid2")
    {
        return gridWrap(Waves::create(5.0f, Vec2(5, 5), 3, 3.0f, true, false));
    }
    else if (effect == "Water1")
        scalePair(3.1f, 1.041f, 2.8f, 1.0f);
    else if (effect == "Water2")
        scalePair(3.8f, 1.17f, 3.2f, 1.0f);
    else if (effect == "Water3")
        scalePair(3.8f, 1.12f, 3.2f, 1.0f);
    else if (effect == "Water4")
        scalePair(3.2f, 1.06f, 2.7f, 1.0f);
    else if (effect == "Water5")
        scalePair(3.2f, 1.045f, 2.7f, 1.0f);
    else if (effect == "Water6")
        scalePair(3.2f, 1.036f, 2.7f, 1.0f);
    else if (effect == "VerticalRiver1")
    {
        sprite->runAction(
            forever(seq({ScaleTo::create(3.2f, 1.25f, 1.0f), ScaleTo::create(2.7f, 1.0f, 1.0f)})));
    }
    else if (effect == "Electricity1")
    {
        sprite->runAction(forever(seq({FlipY::create(true), FlipX::create(true), DelayTime::create(0.055f),
                                       FlipX::create(false), FlipY::create(false), DelayTime::create(0.055f)})));
    }
    else if (effect == "Lamp1")
    {
        sprite->runAction(
            forever(seq({FadeTo::create(1.2f, 120), FadeTo::create(1.75f, 255), DelayTime::create(0.75f)})));
    }
    else if (effect == "ThundaraSmoke1")
    {
        sprite->setOpacity(0);
        const uint32_t r1 = randomUniform(0x19);
        const uint32_t r2 = randomUniform(10);
        // (int) cast kept: the delay is a whole number of seconds.
        const float d = static_cast<float>(static_cast<int>(static_cast<double>(r1) * 0.176 + 4.0 +
                                                            static_cast<double>(r2) * 0.11));
        sprite->runAction(forever(
            seq({DelayTime::create(d), FadeTo::create(0.1f, 150), DelayTime::create(4.0f), FadeTo::create(4.0f, 0)})));
        sprite->runAction(
            forever(seq({DelayTime::create(d), MoveBy::create(8.1f, Vec2(120, 0)), MoveBy::create(0.001f, Vec2(-120, 0))})));
    }
    else if (effect == "MilitiaHelice1" || effect == "MilitiaHelice2")
    {
        const bool one = effect == "MilitiaHelice1";
        auto* wrapper  = Node::create();
        wrapper->setScaleY(one ? 0.59f : 0.63f);
        wrapper->setPosition(Vec2::ZERO);
        wrapper->addChild(sprite, 0);
        sprite->runAction(forever(RotateBy::create(10.3f, 360.0f)));
        if (!one)
            sprite->setOpacity(175);
        return wrapper;
    }
    else if (effect == "MilitiaLamp1")
    {
        const uint32_t r1 = randomUniform(10);
        const uint32_t r2 = randomUniform(6);
        auto* flicker     = Repeat::create(
            seq({FadeTo::create(0.001f, 50), DelayTime::create(0.05f), FadeTo::create(0.001f, 255),
                 DelayTime::create(0.05f)}),
            4);
        sprite->runAction(forever(seq({DelayTime::create(static_cast<float>(r1) * 0.15f + 2.0f + static_cast<float>(r2) * 0.15f),
                                       flicker})));
    }
    else if (effect == "MilitiaLamp2")
        fadeBlink(1.3f, 20, 0.2f);
    else if (effect == "MilitiaLightLines")
        fadeBlink(0.9f, 20, 0.2f);
    else if (effect == "CostaHorizontal1")
        costa(-5.0f, 0.0f);
    else if (effect == "CostaHorizontal2")
        costa(5.0f, 0.0f);
    else if (effect == "CostaVertical1")
        costa(0.0f, 5.0f);
    else if (effect == "CostaVertical2")
        costa(0.0f, -5.0f);
    else if (effect == "CostaDiagonal1")
        costa(-5.0f, 5.0f);
    else if (effect == "CostaDiagonal2")
        costa(5.0f, 5.0f);
    else if (effect == "CostaDiagonal3")
        costa(5.0f, -5.0f);
    else if (effect == "CostaDiagonal4")
        costa(-5.0f, -5.0f);
    else if (effect == "Ola1")
    {
        const uint32_t r1 = randomUniform(8);  // arc4random() & 7
        const uint32_t r2 = randomUniform(10);
        sprite->setOpacity(0);
        const float d = static_cast<float>(static_cast<double>(r1) * 0.2 + 0.75 + static_cast<double>(r2) * 0.12);
        sprite->runAction(seq({DelayTime::create(d), MoveBy::create(1.1f, Vec2(0, 65.0f))}));
        sprite->runAction(forever(seq({DelayTime::create(d), FadeIn::create(0.55f), FadeOut::create(0.55f),
                                       CallFuncN::create([fixOla](Node* n) { fixOla(n); })})));
    }
    else if (effect == "MagmaLavaGlow")
        sprite->runAction(forever(seq({FadeTo::create(1.6f, 100), DelayTime::create(0.35f), FadeTo::create(1.6f, 255),
                                       DelayTime::create(0.35f)})));
    else if (effect == "MagmaRedDot")
        sprite->runAction(forever(seq({FadeTo::create(0.6f, 50), DelayTime::create(0.15f), FadeTo::create(0.6f, 255),
                                       DelayTime::create(0.15f)})));
    else if (effect == "RadioactiveScreen")
        sprite->runAction(forever(seq({FadeTo::create(0.6f, 50), DelayTime::create(0.15f), FadeTo::create(0.6f, 255),
                                       DelayTime::create(0.15f)})));
    return nullptr;
}
}  // namespace

// PORT: -[Game showNowSavingForAutoSave]  @ 0x0006a774
void Game::showNowSavingForAutoSave()
{
    GameData::sharedData()->showNowSaving();
    unschedule("showNowSavingForAutoSave");
}

// PORT: -[Game loadCanisterSystem]  @ 0x0006b774
void Game::loadCanisterSystem()
{
    _usingCanisterSystem = true;
    _canisterTracker     = mm::create<CanisterTracker>();
    _canisterTracker->setPosition(Vec2(3.5f, 4.0f));
    if (_staminaBar)
        _staminaBar->addChild(_canisterTracker, 100);
}

// PORT: -[Game loadPopupManager]  @ 0x0006c2d0
void Game::loadPopupManager()
{
    _popupManager = mm::create<PopupManager>();
    _popupManager->setPosition(Vec2::ZERO);
    addChild(_popupManager, 99999999);
}

// PORT: -[Game loadVehicleMenu]  @ 0x0006d948
void Game::loadVehicleMenu()
{
    if (_vehicleMenu)
    {
        _vehicleMenu->removeFromParentAndCleanup(true);
        _vehicleMenu = nullptr;
    }
    auto* item = MenuItemImage::create("VehicleButton1.png", "VehicleButton2.png",
                                       [this](ax::Object*) { vehicleButtonPressed(); });
    item->setAnchorPoint(Vec2(1.0f, 0.0f));
    const float k = _usingIPad ? 2.0f : 1.0f;
    // Quirk kept: y = -3 (the button sits 3 points below the bottom edge).
    item->setPosition(Vec2(winSize().width - 85.0f * k, -3.0f * k));
    _vehicleMenu = Menu::create(item, nullptr);
    _vehicleMenu->setPosition(Vec2::ZERO);
    addChild(_vehicleMenu, 100);
    if (!GameData::sharedData()->hasVehicle())
    {
        item->setOpacity(90);
        item->setVisible(false);
    }
    if (!_vehicleAllowedOnThisMap)
        item->setOpacity(90);
}

// PORT: -[Game loadNotifications]  @ 0x0006e25c
void Game::loadNotifications()
{
    _notificationManager = mm::create<NotificationManager>();
    _notificationManager->setPosition(Vec2::ZERO);
    addChild(_notificationManager, 999999999);
}

// PORT: -[Game loadStairs]  @ 0x0006e4dc
void Game::loadStairs()
{
    _stairs.clear();
    auto* group = _map->map()->getObjectGroup("STAIRS");
    if (!group)
        return;
    // Axmol gives the object rects in points already (the original halved the
    // TMX pixel values unless running on iPad).
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        ax::ValueMap stair;
        stair["RECT"] = rectToValue(
            Rect(at(o, "x").asFloat(), at(o, "y").asFloat(), at(o, "width").asFloat(), at(o, "height").asFloat()));
        stair["DATA"] = ax::Value(o);
        _stairs.push_back(ax::Value(std::move(stair)));
    }
}

// PORT: -[Game currentStair]  @ 0x0006e9d8
ax::Object* Game::currentStair()
{
    // The original returns the stair dictionary whose RECT contains the player's
    // position (nil if none); the only caller tests it against nil. A token object
    // stands in for the dictionary.
    static StairToken* token = [] {
        auto* t = new StairToken();
        return t;
    }();
    const Vec2 pos = _player ? _player->getPosition() : Vec2::ZERO;
    for (const auto& s : _stairs)
    {
        const Rect r = valueToRect(at(asMap(s), "RECT"));
        if (r.containsPoint(pos))
            return token;
    }
    return nullptr;
}

// PORT: -[Game loadDexAndBackpackButtons]  @ 0x00071bc4
void Game::loadDexAndBackpackButtons()
{
    auto* gd = GameData::sharedData();
    _microDexButton =
        MenuItemImage::create("11.png", "12.png", [this](ax::Object*) { enterMicroDex(); });
    _microDexButton->setPosition(gd->ipad() ? Vec2(60.0f, 645.0f) : Vec2(26.0f, 265.0f));
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // enum 6
    _backpackButton =
        MenuItemImage::create("21.png", "22.png", [this](ax::Object*) { enterBackpack(); });
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // enum 7
    _backpackButton->setPosition(gd->ipad() ? Vec2(65.0f, 440.0f) : Vec2(31.0f, 170.0f));
    if (!isYes(at(gd->switches(), "HaveMLinker")))
        _microDexButton->setOpacity(0x78);
    if (!isYes(at(gd->switches(), "HaveBackpack")))
        _backpackButton->setOpacity(0x78);
    // The lifted code shows only the first item of the variadic +[CCMenu menuWithItems:].
    auto* menu = Menu::create(_microDexButton, _backpackButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 500);
    changeActionButtonState("Run");
}

// PORT: -[Game loadEntradas]  @ 0x000735a0
void Game::loadEntradas()
{
    _entradas.clear();
    // Original: x/y halved, width/height integer-halved (TMX pixels to points);
    // Axmol already gives points.
    for (const char* name : {"ENTRADA", "ENTRADAS"})
    {
        auto* group = _map->map()->getObjectGroup(name);
        if (!group)
            continue;
        for (const auto& obj : group->getObjects())
        {
            const auto& o = obj.asValueMap();
            _entradas.push_back(rectToValue(
                Rect(at(o, "x").asFloat(), at(o, "y").asFloat(), at(o, "width").asFloat(), at(o, "height").asFloat())));
        }
    }
}

// PORT: -[Game loadBackpackBar]  @ 0x00073a08
void Game::loadBackpackBar()
{
    // Empty in the original.
}

// PORT: -[Game dayTransition:]  @ 0x00077f28
void Game::dayTransition(ax::Object* transition0)
{
    // TODO_PORT: the parameter is an NSString ("Day" / "Night") but is declared ax::Object*;
    // needs `void dayTransition(const std::string& transition0)` in Game.h. Translation:
    //   _dayTransitionActive = true; checkAutoBGM();
    //   if (!getChildByTag(0x38)) {
    //       if (transition == "Day")        Audio::shared().playEffect("DayTransition.mp3");
    //       else if (transition == "Night") Audio::shared().playEffect("NightTransition.mp3");
    //   }
    //   runAction(Sequence::create(DelayTime::create(1.0f), CallFunc::create([this]{ executeDayChange(); }),
    //                              DelayTime::create(1.7f), CallFunc::create([this]{ recoverFromDayTransition(); }),
    //                              nullptr));
    (void)transition0;
    TODO_PORT();
}

// PORT: -[Game recoverFromDayTransition]  @ 0x000780e4
void Game::recoverFromDayTransition()
{
    _dayTransitionActive = false;
}

// PORT: -[Game executeDayChange]  @ 0x000780f8
void Game::executeDayChange()
{
    // Empty in the original.
}

// PORT: -[Game saveMapData]  @ 0x0008a4b4
void Game::saveMapData()
{
    // Position in tiles (1/32 of a point).
    float x = 0.0f, y = 0.0f;
    if (_player)
    {
        x = _player->getPosition().x * 0.03125f;
        y = _player->getPosition().y * 0.03125f;
    }
    auto* gd = GameData::sharedData();
    gd->setPlayerPosition(Vec2(x, y));
    if (_player && _player->sprite())
        gd->setPlayerDirection(_player->sprite()->direction());
    else
        gd->setPlayerDirection("");
}

// PORT: -[Game transferToMap:withPosition:andDirection:]  @ 0x00091f78
void Game::transferToMapWithPositionAndDirection(const std::string& map0, const ax::Vec2& position1,
                                                 const std::string& direction2)
{
    if (_movingToMap)
        return;
    unschedule("checkJoystick");
    if (_leavesLayer)
    {
        _leavesLayer->pause();
        _leavesLayer->removeFromParentAndCleanup(true);
        _leavesLayer = nullptr;  // port: the original leaves the dangling pointer
    }
    if (_matrixFragments)
    {
        _matrixFragments->pause();
        _matrixFragments->removeFromParentAndCleanup(true);
        _matrixFragments = nullptr;
    }
    leavingMap();
    _movingToMap = true;
    auto* gd     = GameData::sharedData();
    auto& sw     = gd->switches();

    bool skipSound = false;
    if (isYes(at(sw, "IntroWithMalk")) && at(sw, "SpokeWithMalk").asString() == "NO")
        skipSound = true;
    else if (isYes(at(sw, "CanLeaveResearch")) && at(sw, "BotAdvice").asString() == "NO")
        skipSound = true;
    if (!skipSound && !getChildByTag(0x15b38) && isYes(at(sw, "IntroWithMalk")))
        Audio::shared().playEffect(gd->fastTraveling() ? "LaserBeam.wav" : "TransferSound.wav");

    auto& stuck                    = gd->stuckInfo();
    stuck["Origin map"]            = ax::Value(_mapName);
    stuck["Target map"]            = ax::Value(map0);
    stuck["Target coordinates"]    = ax::Value(nsformat("(%.0f,%.0f)", position1.x, position1.y));
    const Vec2 extra               = gd->extraPostion();
    stuck["Extra target coordinates"] = ax::Value(nsformat("(%.0f,%.0f)", extra.x, extra.y));
    stuck["Using iPad?"]           = ax::Value(gd->ipad() ? "YES" : "NO");
    stuck["Using iPhone 5?"]       = ax::Value(gd->iphone5() ? "YES" : "NO");
    stuck["MACHINE NAME"]          = ax::Value(gd->machineName());

    gd->setFastTraveling(false);
    gd->setNeedTransferRefresh(true);
    gd->setMapName(map0);
    gd->setPlayerPosition(position1);
    gd->setPlayerDirection(direction2);
    exitMapBlackTransition();
}

// PORT: -[Game createMapSprites]  @ 0x00093448
void Game::createMapSprites()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // enum 6

    // Shared by both loops (the original keeps these in locals across both).
    int doubleModifier = 3;  // "_doubleEffectModifier"
    auto fixOlaCb      = [this](Node* n) { fixOla(n); };

    // Runs one object group. `parent`/`z`: where the sprites go.
    auto runGroup = [&](const char* groupName, Node* parent, int z, bool withLampara) {
        auto* group = _map->map()->getObjectGroup(groupName);
        if (!group)
            return;
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            int copies       = 1;
            if (data.count("_doubleEffect") && at(data, "_doubleEffect").asString() == "YES")
            {
                if (data.count("_doubleEffectModifier"))
                    doubleModifier = at(data, "_doubleEffectModifier").asInt();
                copies = 2;
            }
            const float randomAngle = static_cast<float>(randomUniform(0x168));
            int offset              = 0;  // grows by the modifier for each copy (the duplicate sits lower)
            for (int copy = 0; copy < copies; ++copy)
            {
                auto* sprite = Sprite::create(at(data, "_file").asString());
                if (!sprite)
                {
                    offset += doubleModifier;
                    continue;
                }
                if (data.count("_rotation"))
                    sprite->setRotation(static_cast<float>(at(data, "_rotation").asInt()));
                // Object x/y are in points (bottom-left origin); +16 centres on the 32x32 tile.
                // PORT: the lifted code shows ((x*0.5)+16)*2 on TMX pixels; with Axmol's
                // already-halved coordinates the tile centre is x+16, y+16.
                const float px = at(data, "x").asFloat() + 16.0f;
                const float py = at(data, "y").asFloat() + 16.0f - static_cast<float>(offset);
                if (data.count("_rotationSpeed"))
                {
                    sprite->setRotation(randomAngle);
                    const float speed = at(data, "_rotationSpeed").asFloat();
                    if (speed != 0.0f)
                    {
                        const float angle = speed > 0.0f ? 360.0f : -360.0f;
                        sprite->runAction(forever(RotateBy::create(std::fabs(speed), angle)));
                    }
                }
                sprite->setPosition(Vec2(px, py));
                Node* toAdd = applySpriteEffect(sprite, data, _usingIPad, withLampara, fixOlaCb);
                parent->addChild(toAdd ? toAdd : sprite, z);
                offset += doubleModifier;
            }
        }
    };

    runGroup("SPRITES", _map->map(), 1000, true);
    runGroup("SPRITESBOTTOM", _interactiveLayer, -3, false);

    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // enum 7
}

// PORT: -[Game enterMapBlackTransition]  @ 0x00099318
void Game::enterMapBlackTransition()
{
    _blackScreen = Sprite::create("BlackPixel.png");
    const Size w = winSize();
    _blackScreen->setScaleX(w.width);
    _blackScreen->setScaleY(w.height);
    _blackScreen->setPosition(Vec2(w.width * 0.5f, w.height * 0.5f));
    addChild(_blackScreen, 999999998);
    // The original's target for the callback is the Game (killBlackScreen is a Game method).
    _blackScreen->runAction(
        Sequence::create(FadeOut::create(0.7f), CallFuncN::create([this](Node*) { killBlackScreen(); }), nullptr));
    _blackScreen->setVisible(false);
}

// PORT: -[Game exitMapBlackTransition]  @ 0x00099470
void Game::exitMapBlackTransition()
{
    auto* gd = GameData::sharedData();
    if (gd->transitioningMaps())
    {
        AXLOGD("-[Game exitMapBlackTransition] WEIRD: called when already transitioning maps.");
        return;
    }
    const bool green = gd->greenTransferAnimation() && !gd->ultraLowQualityMode();
    gd->setGreenTransferAnimation(false);
    auto* loading = Sprite::create("General_Loading.png");
    loading->setAnchorPoint(Vec2(1.0f, 0.0f));
    loading->setPosition(Vec2(winSize().width, 0.0f));
    addChild(loading, 999999999);
    loading->setOpacity(0);
    float interval;
    if (green)
    {
        loading->runAction(Sequence::create(DelayTime::create(1.1f), FadeIn::create(0.4f), nullptr));
        interval = 1.8f;
    }
    else
    {
        loading->runAction(FadeIn::create(0.4f));
        interval = 0.7f;
    }
    schedule([this](float) { executeMapTransition(); }, interval, "executeMapTransition");
}

// PORT: -[Game executeMapTransition]  @ 0x000996f8
void Game::executeMapTransition()
{
    auto* gd = GameData::sharedData();
    if (gd->transitioningMaps())
        return;
    if (_preDealloced)
        return;
    if (gd->needAutoSave())
    {
        gd->setNeedAutoSave(false);
        gd->performAutoSave();
    }
    gd->setTransitioningMaps(true);
    unschedule("executeMapTransition");
    preDealloc();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5f, Game::scene()));
}

// PORT: -[Game transitionToBattle]  @ 0x0009baa8
void Game::transitionToBattle()
{
    unschedule("transitionToBattle");
    Audio::shared().playEffect("BattleTransitionSound.wav");
    if (!_grassBattlesAllowed)
    {
        AXLOGD("-[Game transitionToBattle] BLOCKED");
        return;
    }
    schedule([this](float) { battleLoading(); }, 0.75f, "battleLoading");
    schedule([this](float) { enterBattle(); }, 1.05f, "enterBattle");
    // The original vibrates here when GameData canVibrate (system sound 0xfff): no haptics on this port.
    if (_actionButton)
        _actionButton->setVisible(false);
    if (_keyItems)
        _keyItems->setVisible(false);
    if (_questButtonMenu)
        _questButtonMenu->setVisible(false);
    if (_backpackButton)
        _backpackButton->setVisible(false);
    if (_microDexButton)
        _microDexButton->setVisible(false);
    if (_vehicleMenu)
        _vehicleMenu->setVisible(false);
    runAction(Sequence::create(DelayTime::create(0.01f), RotateBy::create(0.7f, 800.0f), nullptr));
    runAction(Sequence::create(DelayTime::create(0.01f), ScaleTo::create(0.7f, 12.0f), nullptr));
    _blackScreen = Sprite::create("BlackScreen.png");
    _blackScreen->setPosition(Vec2(winSize().width * 0.5f, 160.0f));
    addChild(_blackScreen, 99999998);
    _blackScreen->setOpacity(0);
    _canKillBlackScreenOnEnter = true;
}

// PORT: -[Game battleLoading]  @ 0x0009ce64
void Game::battleLoading()
{
    unschedule("battleLoading");
    if (!_grassBattlesAllowed)
    {
        AXLOGD("-[Game battleLoading] BLOCKED");
        return;
    }
    stopAllActions();
    _loading = Sprite::create("General_Loading.png");
    _loading->setPosition(Vec2(winSize().width, 0.0f));
    _loading->setAnchorPoint(Vec2(1.0f, 0.0f));
    addChild(_loading, 999999999);
    setScale(1.0f);
    setRotation(0.0f);
    _loading->setScale(1.0f);
    AXLOGD("-[Game battleLoading] BATTLE LOADING");
}

// PORT: -[Game leavingMap]  @ 0x0009fc90
void Game::leavingMap()
{
    if (!_cloudEngine)
        return;
    _cloudEngine->kill();
    // The original releases its reference here; the port keeps no extra retain.
    _cloudEngine = nullptr;
}

// PORT: -[Game loadTeleportButton]  @ 0x000a2f0c
void Game::loadTeleportButton()
{
    _teleportButton =
        MenuItemImage::create("DevButton1.png", "DevButton2.png", [this](ax::Object*) { teleportInterface(); });
    _teleportButton->setAnchorPoint(Vec2::ZERO);
    _teleportButton->setPosition(Vec2(0.0f, 0.0f));
    _teleportButton->setOpacity(0);
    auto* menu = Menu::create(_teleportButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 10000);
    menu->setVisible(false);
    _teleportButton->setVisible(false);
}

// PORT: -[Game loadStaminaBar]  @ 0x000a3900
void Game::loadStaminaBar()
{
    _staminaBar = mm::create<CircleBar>();
    _staminaBar->setPosition(Vec2::ZERO);
    addChild(_staminaBar, 999);
    _staminaBar->setVisible(false);
}

// PORT: -[Game loadKeyItems]  @ 0x000a4c58
void Game::loadKeyItems()
{
    _keyItems = mm::create<KeyItems>();
    _keyItems->setAnchorPoint(Vec2(1.0f, 0.0f));
    const float buttonWidth = _actionButton ? _actionButton->getContentSize().width : 0.0f;
    _keyItems->setPosition(Vec2(winSize().width - buttonWidth + 22.0f, 0.0f));
    addChild(_keyItems, 10);
}

// PORT: -[Game getMapSize]  @ 0x000a4d6c
ax::Size Game::getMapSize()
{
    // Quirk kept: the original returns the map size in tiles, not points.
    if (!_map || !_map->map())
        return Size::ZERO;
    return _map->map()->getMapSize();
}

// PORT: -[Game savePlayerPosition]  @ 0x000a541c
void Game::savePlayerPosition()
{
    GameData::sharedData()->setPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
}

// PORT: -[Game loadCrackCheckpoints]  @ 0x000a6750
void Game::loadCrackCheckpoints()
{
    _crackCheckpoints.clear();
    auto* group = _map->map()->getObjectGroup("CRACKCHECKPOINTS");
    if (!group)
        return;
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        // Original (iPhone): (int)(coord * 0.5) + 16 per axis, doubled on iPad.
        // Axmol coordinates are already points. Stored as {x, y}.
        float x = static_cast<float>(static_cast<int>(at(o, "x").asFloat()) + 16);
        float y = static_cast<float>(static_cast<int>(at(o, "y").asFloat()) + 16);
        if (_usingIPad)
        {
            x *= 2.0f;
            y *= 2.0f;
        }
        ax::ValueMap pt;
        pt["x"] = ax::Value(x);
        pt["y"] = ax::Value(y);
        _crackCheckpoints.push_back(ax::Value(std::move(pt)));
    }
    schedule([this](float) { checkForCrackCheckpoints(); }, 0.5f, "checkForCrackCheckpoints");
}

// PORT: -[Game loadPet]  @ 0x000a7abc
void Game::loadPet()
{
    if (_pet)
    {
        _pet->removeFromParentAndCleanup(true);
        _pet = nullptr;
    }
    auto* gd    = GameData::sharedData();
    std::string file = at(gd->playerData(), "CurrentPet").asString();
    _pet = mm::create<Pet>([&](Pet* p) { return p->initWithFile(file); });
    // Quirk kept: the x offset is not applied (only y + 10).
    Vec2 pos(0.0f, 10.0f);
    if (_player)
        pos = Vec2(_player->getPosition().x, _player->getPosition().y + 10.0f);
    _pet->setPosition(pos);
    _interactiveLayer->addChild(_pet, 2);
    _petOnTop = true;
    updatePetZOrder();
    _queuedPetSteps.clear();
    loadQueuedPetSteps();
}

// PORT: -[Game loadQueuedPetSteps]  @ 0x000a7ce4
void Game::loadQueuedPetSteps()
{
    for (int i = 0; i < 32; ++i)
    {
        ax::ValueVector step;
        step.push_back(ax::Value("Wait"));
        _queuedPetSteps.push_back(ax::Value(std::move(step)));
    }
}

// PORT: -[Game reloadAvatarSprite]  @ 0x000a7ed0
void Game::reloadAvatarSprite()
{
    auto* gd              = GameData::sharedData();
    const char* direction = friendlyDirectionName(gd->friendlyLastDirection());
    const auto& avatars   = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
    std::string key       = gd->usingVehicle() ? std::string("Vehicle") : at(gd->playerData(), "CurrentAvatar").asString();
    std::string file      = at(asMap(at(avatars, key)), "File").asString();
    if (_player && _player->sprite())
        _player->sprite()->reloadWithFileAndDirection(file, direction);
}

// PORT: -[Game reloadPetSprite]  @ 0x000a8144
void Game::reloadPetSprite()
{
    auto* gd              = GameData::sharedData();
    const char* direction = friendlyDirectionName(gd->friendlyLastDirection());
    const auto& pets      = asMap(at(gd->avatarsAndPetsInfo(), "Pets"));
    std::string current   = at(gd->playerData(), "CurrentPet").asString();
    std::string file      = at(asMap(at(pets, current)), "File").asString();
    if (!_pet)
        return;
    if (_pet->sprite())
        _pet->sprite()->reloadWithFileAndDirection(file, direction);
    _pet->changedFile(current);
}

// PORT: -[Game loadCurrencyView]  @ 0x000a85e0
void Game::loadCurrencyView()
{
    _currencyView = mm::create<CurrencyView>();
    Vec2 pos;
    if (!_usingIPad)
        pos = GameData::sharedData()->iphone5() ? Vec2(60.0f, 0.0f) : Vec2::ZERO;
    else
        pos = Vec2(15.0f, 120.0f);
    _currencyView->setPosition(pos);
    addChild(_currencyView, 30000);
    _currencyView->setVisible(true);
}

// PORT: -[Game loadInfiniteDessertLayer]  @ 0x000a86cc
void Game::loadInfiniteDessertLayer()
{
    _infiniteDessertLayer = mm::create<InfiniteDessertLayer>();
    _infiniteDessertLayer->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_infiniteDessertLayer, 0);
}

// PORT: -[Game checkForTransferCollisionWithFrontRect:]  @ 0x000ad394
bool Game::checkForTransferCollisionWithFrontRect(const ax::Rect& rect0)
{
    if (_movingToMap)
        return false;
    // The original walks its TRANSFERS dictionaries (RECT + DATA); the port keeps them in Collisions.
    const auto& transfers = _collisions.transfers();
    auto* gd              = GameData::sharedData();
    for (size_t i = 0; i < transfers.size(); ++i)
    {
        const Transfer& t = transfers[i];
        if (!rect0.intersectsRect(t.rect))
        {
            // After the last transfer: let needTransferRefresh expire after 5 more checks.
            if (transfers.size() <= i + 1)
            {
                if (gd->needTransferRefresh() && _steps++ > 4)
                {
                    _steps = 0;
                    gd->setNeedTransferRefresh(false);
                }
            }
            continue;
        }

        const auto& data = t.data;
        // "_position" is "x,y" (1-based tile coordinates).
        const auto posParts   = split(at(data, "_position").asString(), ",");
        const Vec2 targetPos  = Vec2(static_cast<float>(ax::Value(posParts.size() > 0 ? posParts[0] : "").asInt()),
                                     static_cast<float>(ax::Value(posParts.size() > 1 ? posParts[1] : "").asInt()));
        const std::string targetMap = at(data, "_map").asString();
        const std::string direction = at(data, "_direction").asString();
        if (data.count("_green"))
            gd->setGreenTransferAnimation(isYes(at(data, "_green")));
        if (data.count("_extra"))
        {
            const auto e = split(at(data, "_extra").asString(), ",");
            gd->setExtraPostion(Vec2(static_cast<float>(ax::Value(e.size() > 0 ? e[0] : "").asInt()),
                                     static_cast<float>(ax::Value(e.size() > 1 ? e[1] : "").asInt())));
        }
        else
            gd->setExtraPostion(Vec2::ZERO);

        if (_dashing)
        {
            if (_interactiveLayer->getChildByTag(0x200f1))
            {
                for (int n = 1;; ++n)
                {
                    _interactiveLayer->removeChildByTag(0x200f1, true);
                    const bool more = _interactiveLayer->getChildByTag(0x200f1) != nullptr;
                    if (n > 14 || !more)
                        break;
                }
            }
            unschedule("spawnPlayerShadow");
            _player->sprite()->sprite()->stopAllActions();
        }

        // Freeze the frame: one forced draw with the game paused.
        perfectCamera();
        _movingToMap = true;
        pause();
        Director::getInstance()->drawScene();
        resume();
        _movingToMap = false;

        _player->sprite()->sprite()->runAction(FadeOut::create(0.4f));
        if (_staminaBar)
            _staminaBar->setVisible(false);

        bool walkedOut = false;
        if (_player && _player->sprite() && !_player->sprite()->direction().empty() && _player->sprite()->sprite())
        {
            const std::string dir = lowercase(_player->sprite()->direction());
            const float walk      = _usingIPad ? 140.0f : 70.0f;
            Vec2 by;
            bool known = true;
            if (dir == "down")
                by = Vec2(0, -walk);
            else if (dir == "up")
                by = Vec2(0, walk);
            else if (dir == "left")
                by = Vec2(-walk, 0);
            else if (dir == "right")
                by = Vec2(walk, 0);
            else
                known = false;  // quirk kept: unknown direction still counts as walking out, with no move
            if (known)
                _player->sprite()->sprite()->runAction(MoveBy::create(0.65f, by));
            walkedOut = true;
        }

        if (gd->greenTransferAnimation() && !gd->ultraLowQualityMode() && walkedOut)
        {
            _player->sprite()->sprite()->stopAllActions();
            const float tx = static_cast<float>(static_cast<int>(_player->getPosition().x));
            const float ty = static_cast<float>(static_cast<int>(_player->getPosition().y));
            auto* fx       = Sprite::createWithSpriteFrameName("TeleportAnimation1.png");
            _interactiveLayer->addChild(fx, 10000);
            auto& frames = gd->getRecallAnimationFrames();
            auto* anim   = Animation::createWithSpriteFrames(frames, 0.038f);
            auto* animate = Animate::create(anim);  // restoreOriginalFrame = NO
            animate->getAnimation()->setRestoreOriginalFrame(false);
            fx->runAction(Sequence::create(animate, CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
            fx->setScale(_usingIPad ? 1.2f : 0.6f);  // DAT_000ae184 / DAT_000ae188
            fx->setPosition(Vec2(tx, ty));
            fx->setColor(Color3B(0x50, 0xF0, 0x46));
            _player->sprite()->sprite()->runAction(
                Sequence::create(DelayTime::create(0.3f), FadeOut::create(0.01f), nullptr));
            Audio::shared().playEffect("SpawningSound.wav");
        }

        gd->setNeedAutoSave(true);
        // Position saved with the auto-save data: the player's position pushed one
        // step against the last joystick direction (15 points, 30 on iPad).
        Vec2 savePos = _player ? _player->getPosition() : Vec2::ZERO;
        const float step = _usingIPad ? 30.0f : 15.0f;  // DAT_000ae18c / DAT_000ae190
        switch (_lastKnownJoystickDirection)
        {
        case 2:
            savePos.y += step;
            break;
        case 4:
            savePos.x += step;
            break;
        case 6:
            savePos.x -= step;
            break;
        case 8:
            savePos.y -= step;
            break;
        default:
            break;
        }
        gd->setPlayerPosition(savePos);
        gd->createAutoSaveData();
        gd->setPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
        transferToMapWithPositionAndDirection(targetMap, targetPos, direction);
        return true;
    }
    return false;
}

}  // namespace mm
