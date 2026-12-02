#include "game/Game.h"

#include "core/Input.h"
#include "game/DialogManager.h"
#include "game/Event.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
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

namespace mm
{
// PORT: -[Game init]  @ 0x0006729c
bool Game::init()
{
    // TODO_PORT: only map, player, collisions, joystick and camera are ported.
    if (!Layer::init())
        return false;
    auto* gd = GameData::sharedData();
    const auto& props = asMap(at(gd->mapPropertyData(), gd->mapName()));
    std::string file  = at(props, "File").asString();
    if (file.empty())
        file = gd->mapName() + ".tmx";
    _map = mm::create<OMap>([&](OMap* m) { return m->initWithMapFile(file); });
    if (!_map)
        return false;
    _mapName = gd->mapName();
    addChild(_map, 0);
    createCollisions();
    loadRectCollisions();

    // Player: iPhone branch of -[Game init]: tile positions are 1-based with Y
    // from the bottom; position = (X*32 - 16, Y*32 - 16 + 5), then the extra offset.
    // interactiveLayer: holds the player and events, at the "Player" layer depth.
    _interactiveLayer = Node::create();
    _interactiveLayer->setTag(0x19);
    _map->map()->addChild(_interactiveLayer, _map->playerZ());
    _player = mm::create<Player>();
    if (_player && _player->sprite())
        _player->sprite()->changeDirection(gd->playerDirection());
    _interactiveLayer->addChild(_player, 2);
    const Size ts = OMap::tileSizeInPoints(_map->map());
    const Vec2 tp = gd->playerPosition();
    _player->setPosition(Vec2(tp.x * ts.width - ts.width * 0.5f, tp.y * ts.height - ts.height * 0.5f + 5.0f) +
                         gd->extraPostion());
    // -[Game init]: bubblexes are updated every 0.02 s (the dictionary lives in EventActions).
    schedule([this](float) { updateBubblexes(); }, 0.02f, "updateBubblexes");
    createEvents();
    createActionButton();
    _dialogManager = mm::create<DialogManager>();
    _dialogManager->setPosition(Vec2::ZERO);
    addChild(_dialogManager, 100001);
    schedule([this](float) { checkForPressedActionButton(); }, "checkForPressedActionButton");

    // Joystick (replaces SneakyJoystick; see -[Game createJoystick]).
    const Size vis = Director::getInstance()->getVisibleSize();
    auto* stick    = VirtualJoystick::create();
    stick->setActiveArea(Rect(0, 0, vis.width * 0.6f, vis.height));
    addChild(stick, 10);
    Input::shared().attachKeyboard(this);
    auto* keys         = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_F3)
            toggleDebugOverlay();
        // port: desktop input. Space acts as a finger on the action button
        // (held = run, released = talk/interact), like the touch button.
        if (code == EventKeyboard::KeyCode::KEY_SPACE && _actionButton && _actionButton->isEnabled())
            _actionButton->selected();
    };
    keys->onKeyReleased = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_SPACE && _actionButton && _actionButton->isSelected())
        {
            _actionButton->unselected();
            _actionButton->activate();
        }
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);
    if (const char* d = std::getenv("MICROMON_DEBUG"); d && *d == '1')
        toggleDebugOverlay();

    _movementAllowed = true;
    // The original schedules checkJoystick: every 0.01 s; once per frame is equivalent.
    schedule([this](float dt) { checkJoystick(dt); updateCamera(); }, "checkJoystick");
    updateCamera();
    return true;
}

// PORT: -[Game checkForQueuedSupportData]  @ 0x0006a7c8
void Game::checkForQueuedSupportData()
{
    TODO_PORT();
}

// PORT: -[Game startCheckingForPlayerStuck]  @ 0x0006b088
void Game::startCheckingForPlayerStuck()
{
    TODO_PORT();
}

// PORT: -[Game checkForPlayerStuck]  @ 0x0006b0dc
void Game::checkForPlayerStuck()
{
    TODO_PORT();
}

// PORT: -[Game isPlayerStuck]  @ 0x0006b36c
bool Game::isPlayerStuck()
{
    TODO_PORT(); return {};
}

// PORT: -[Game isPointWalkable:]  @ 0x0006b5a0
bool Game::isPointWalkable(const ax::Vec2& walkable0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game gah]  @ 0x0006b758
void Game::gah()
{
    TODO_PORT();
}

// PORT: -[Game disableButtonTouches]  @ 0x0006b9e8
void Game::disableButtonTouches()
{
    TODO_PORT();
}

// PORT: -[Game enableButtonTouches]  @ 0x0006bad4
void Game::enableButtonTouches()
{
    TODO_PORT();
}

// PORT: -[Game checkOrientation]  @ 0x0006e1d0
void Game::checkOrientation()
{
    TODO_PORT();
}

// PORT: -[Game e]  @ 0x0006eb30
void Game::e()
{
    TODO_PORT();
}

// PORT: -[Game onEnter]
void Game::onEnter()
{
    // TODO_PORT: only the event part is translated (quest signals, automatic
    // events, event z-order); the rest of the method is not.
    ax::Layer::onEnter();
    for (auto* ev : _eventNodes)
        ev->refreshQuestSignal();
    if (!_automaticEventsInterpreted)
        interpretAutomaticEvents();
    checkForEventZPosition();
}

// PORT: -[Game onExit]  @ 0x00071624
void Game::onExit()
{
    TODO_PORT();
    ax::Layer::onExit();
}

// PORT: -[Game playRunningSound]  @ 0x000716fc
void Game::playRunningSound()
{
    TODO_PORT();
}

// PORT: -[Game checkAutoBGM]  @ 0x00072550
void Game::checkAutoBGM()
{
    TODO_PORT();
}

// PORT: -[Game checkForCPAd]  @ 0x000727fc
void Game::checkForCPAd()
{
    TODO_PORT();
}

// PORT: -[Game loadRectCollisions]
void Game::loadRectCollisions()
{
    // RECTCOLLISIONS are loaded together with the rest in Collisions::build().
}

// PORT: -[Game hideMeta]  @ 0x00077254
void Game::hideMeta()
{
    TODO_PORT();
}

// PORT: -[Game createCollisions]  @ 0x000772dc
void Game::createCollisions()
{
    // Tile collisions, box tracks and transfers (see world/Collisions.cpp for the table).
    _collisions.build(_map->map());
}

// PORT: -[Game removeFromParent:]  @ 0x0008a294
void Game::removeFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[Game registerWithTouchDispatcher]  @ 0x0008b490
void Game::registerWithTouchDispatcher()
{
    TODO_PORT();
}

// PORT: -[Game setViewpointCenter:]  @ 0x0008b4cc
void Game::setViewpointCenter(const ax::Vec2& center0)
{
    TODO_PORT();
}

// PORT: -[Game allowMovement]  @ 0x0008be5c
void Game::allowMovement()
{
    TODO_PORT();
}

// PORT: -[Game badgeExplosionSound]  @ 0x0008be94
void Game::badgeExplosionSound()
{
    TODO_PORT();
}

// PORT: -[Game checkJoystick:]  @ 0x0008c948
void Game::checkJoystick(float joystick0)
{
    // TODO_PORT: movement only. Events, grass encounters, stamina, vehicles,
    // floor cracks and the corner "push" logic are not ported yet.
    const float dt = joystick0;
    auto& in       = Input::shared();
    if (!_movementAllowed || !_player || !_player->sprite())
        return;
    if (!in.joystickActive())
    {
        _player->sprite()->playAnimationAndForced("Idle", false);
        _usingJoystick = false;
        return;
    }
    _usingJoystick = true;
    // Degrees -> facing and per-axis step, as the original's table.
    const float step = kStepWalk;
    float sx = 0, sy = 0;
    std::string facing;
    switch (in.joystickDegrees())
    {
    case 0: facing = "Right"; sx = step; break;
    case 90: facing = "Up"; sy = step; break;
    case 180: facing = "Left"; sx = -step; break;
    case 270: facing = "Down"; sy = -step; break;
    case 45: facing = "Right"; sx = step; sy = step; break;
    case 135: facing = "Left"; sx = -step; sy = step; break;
    case 225: facing = "Left"; sx = -step; sy = -step; break;
    case 315: facing = "Right"; sx = step; sy = -step; break;
    default: return;
    }
    _player->changeDirection(facing);
    // Running: action button held (or Shift on desktop). TODO_PORT: HaveRunningShoes switch.
    const bool running = in.runHeld() || (_actionButton && _actionButton->isSelected());
    const float factor = running ? kRunFactor : kWalkFactor;
    _player->sprite()->playAnimationAndForced(running ? "Run" : "Walk", false);

    // PROVISIONAL collision response: each axis separately (slide along walls).
    Vec2 pos = _player->getPosition();
    Vec2 tryX(pos.x + sx * factor * dt, pos.y);
    if (sx != 0 && !_collisions.blocks(playerCollisionRect(tryX)))
        pos = tryX;
    Vec2 tryY(pos.x, pos.y + sy * factor * dt);
    if (sy != 0 && !_collisions.blocks(playerCollisionRect(tryY)))
        pos = tryY;
    _player->setPosition(pos);
    if (_debugOverlay)
        drawDebugOverlay();
}

ax::Rect Game::playerCollisionRect(const Vec2& pos) const
{
    // Visible character ~53x60 pt drawn ~2.5 pt below the node centre: feet ~32 pt below.
    return Rect(pos.x - kFeetWidth * 0.5f, pos.y - 32.0f, kFeetWidth, kFeetHeight);
}

void Game::toggleDebugOverlay()
{
    if (_debugOverlay)
    {
        _debugOverlay->removeFromParent();
        _debugOverlay = nullptr;
        return;
    }
    _debugOverlay = DrawNode::create();
    _map->map()->addChild(_debugOverlay, 1000);
    drawDebugOverlay();
}

void Game::drawDebugOverlay()
{
    _debugOverlay->clear();
    auto box = [&](const Rect& r, const Color4F& c) {
        _debugOverlay->drawRect(r.origin, Vec2(r.getMaxX(), r.getMaxY()), c);
    };
    for (const auto& r : _collisions.tileRects())
        box(r, Color4F::RED);
    for (const auto& r : _collisions.rectCollisions())
        box(r, Color4F::ORANGE);
    for (const auto& r : _collisions.boxTrackRects())
        box(r, Color4F::MAGENTA);
    for (const auto& t : _collisions.transfers())
        box(t.rect, Color4F::BLUE);
    if (_player)
        box(playerCollisionRect(_player->getPosition()), Color4F::GREEN);
}

// PORT: -[Game killNode:]  @ 0x0008fb98
void Game::killNode(ax::Object* node0)
{
    TODO_PORT();
}

// PORT: -[Game playerCollidesWithCollision]  @ 0x00090010
bool Game::playerCollidesWithCollision()
{
    TODO_PORT(); return {};
}

// PORT: -[Game getBodyRectForDirection:]  @ 0x00091594
ax::Rect Game::getBodyRectForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game rectCollidesWithCollision:]  @ 0x00091864
bool Game::rectCollidesWithCollision(const ax::Rect& collision0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game playerViewRect]  @ 0x00091a68
ax::Rect Game::playerViewRect()
{
    TODO_PORT(); return {};
}

// PORT: -[Game sendPlayerBack:]  @ 0x00092534
void Game::sendPlayerBack(const ax::Vec2& back0)
{
    TODO_PORT();
}

// PORT: -[Game signCollidesWith:]  @ 0x000927f4
ax::Object* Game::signCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game getFrontOfPlayer]  @ 0x00092a94
ax::Rect Game::getFrontOfPlayer()
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkOutsideBounds:]  @ 0x00092ac4
bool Game::checkOutsideBounds(const ax::Vec2& bounds0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game createEvents]  @ 0x00092c9c
void Game::createEvents()
{
    auto* gd = GameData::sharedData();
    // On "pixarahi", before ReVaithe, the Vaithe/chip-fragment events only appear
    // 49% of the time (arc4random_uniform(100) < 51 hides them).
    bool hideVaithe = lowercase(_mapName) == "pixarahi" && !gd->boolForSwitch("ReVaithe") && randomUniform(100) < 51;
    _events.clear();
    auto* group = _map->map()->getObjectGroup("EVENTS");
    if (group)
    {
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            if (!canCreateEventWithData(data))
                continue;
            if (hideVaithe)
            {
                std::string a = lowercase(at(data, "_actions").asString());
                if (a == "blockrevaithe" || a == "vaithe" || a == "whitevaithe" || a == "chipfragment1" ||
                    a == "chipfragment2" || a == "chipfragment3" || a == "chipfragment4")
                    continue;
            }
            auto* ev = mm::create<Event>([&](Event* e) { return e->initWithInfo(data); });
            if (!ev)
                continue;
            _eventNodes.pushBack(ev);
            int z = data.count("_z") ? at(data, "_z").asInt() : 5;
            _interactiveLayer->addChild(ev, z);
            ev->refreshQuestSignal();
        }
    }
    schedule([this](float) { checkForEventZPosition(); }, 0.1f, "checkForEventZPosition");
}

// PORT: -[Game canCreateEventWithData:]  @ 0x00093080
bool Game::canCreateEventWithData(const ax::ValueMap& data0)
{
    auto* gd           = GameData::sharedData();
    std::string action = lowercase(at(data0, "_actions").asString());
    bool ok            = true;
    for (const auto& killed : asList(at(gd->playerData(), "KilledEvents")))
        if (killed.asString() == action)
            ok = false;
    auto switchIsNo = [&](const char* name) { return lowercase(at(gd->switches(), name).asString()) == "no"; };
    if (action == "autobot")
        ok = switchIsNo("IntroWithBot");
    if (action == "auto1")
        ok = switchIsNo("IntroWithMalk");
    if (action == "malk")
        ok = switchIsNo("IntroWithMalk");
    if (action == "bot")
        ok = switchIsNo("IntroWithMalk");
    if (data0.count("_switches") && data0.count("_switchValues"))
    {
        auto names  = split(at(data0, "_switches").asString(), ",");
        auto values = split(at(data0, "_switchValues").asString(), ",");
        for (size_t i = 0; i < names.size(); ++i)
            if (lowercase(at(gd->switches(), names[i]).asString()) != lowercase(i < values.size() ? values[i] : ""))
                return false;
    }
    return ok;
}

// PORT: -[Game createIcons]  @ 0x00096cc8
void Game::createIcons()
{
    TODO_PORT();
}

// PORT: -[Game checkForCostas]  @ 0x00097118
void Game::checkForCostas()
{
    TODO_PORT();
}

// PORT: -[Game fixOla:]  @ 0x00097120
void Game::fixOla(ax::Object* ola0)
{
    TODO_PORT();
}

// PORT: -[Game tileCoordForPosition:]  @ 0x00097944
ax::Vec2 Game::tileCoordForPosition(const ax::Vec2& position0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game killSprite:]  @ 0x00097aac
void Game::killSprite(ax::Object* sprite0)
{
    if (auto* n = dynamic_cast<ax::Node*>(sprite0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game spawnJoystickSplash:]  @ 0x00097ac0
void Game::spawnJoystickSplash(const ax::Vec2& splash0)
{
    TODO_PORT();
}

// PORT: -[Game joystick]  @ 0x00097ac4
void Game::joystick()
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesBegan:withEvent:]  @ 0x00097cb0
void Game::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesMoved:withEvent:]  @ 0x0009819c
void Game::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesEnded:withEvent:]  @ 0x000988c8
void Game::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game checkForFootprints]  @ 0x0009db0c
void Game::checkForFootprints()
{
    TODO_PORT();
}

// PORT: -[Game spawnFootprintAt:withDirection:]  @ 0x0009df9c
void Game::spawnFootprintAtWithDirection(const ax::Vec2& at0, const std::string& direction1)
{
    TODO_PORT();
}

// PORT: -[Game removeSpriteFromParent:]  @ 0x0009e31c
void Game::removeSpriteFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[Game insideFootprintAera:]  @ 0x0009e330
bool Game::insideFootprintAera(const ax::Vec2& aera0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game isPointInsideScreen:]  @ 0x0009ef18
bool Game::isPointInsideScreen(const ax::Vec2& screen0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkForCustoms]  @ 0x0009f39c
void Game::checkForCustoms()
{
    TODO_PORT();
}

// PORT: -[Game checkForWind]  @ 0x0009f7c8
void Game::checkForWind()
{
    TODO_PORT();
}

// PORT: -[Game relocateWind:]  @ 0x0009fba0
void Game::relocateWind(ax::Object* wind0)
{
    TODO_PORT();
}

// PORT: -[Game checkForIcebergs]  @ 0x000a0420
void Game::checkForIcebergs()
{
    TODO_PORT();
}

// PORT: -[Game checkForSeagulls]  @ 0x000a0918
void Game::checkForSeagulls()
{
    TODO_PORT();
}

// PORT: -[Game spawnSeagull]  @ 0x000a0b18
void Game::spawnSeagull()
{
    TODO_PORT();
}

// PORT: -[Game checkForMagmaSparks]  @ 0x000a151c
void Game::checkForMagmaSparks()
{
    TODO_PORT();
}

// PORT: -[Game spawnMagmaSparkAtRandom:]  @ 0x000a16c0
void Game::spawnMagmaSparkAtRandom(bool random0)
{
    TODO_PORT();
}

// PORT: -[Game killMagmaSpark:]  @ 0x000a1ad0
void Game::killMagmaSpark(ax::Object* spark0)
{
    TODO_PORT();
}

// PORT: -[Game killSeagull:]  @ 0x000a1b20
void Game::killSeagull(ax::Object* seagull0)
{
    TODO_PORT();
}

// PORT: -[Game checkForPlayerBehindHUD]  @ 0x000a2930
void Game::checkForPlayerBehindHUD()
{
    TODO_PORT();
}

// PORT: -[Game teleportInterface]  @ 0x000a3030
void Game::teleportInterface()
{
    TODO_PORT();
}

// PORT: -[Game followStaminaBar]  @ 0x000a3984
void Game::followStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game displayStaminaBar]  @ 0x000a3ab0
void Game::displayStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game hideStaminaBar]  @ 0x000a3ba0
void Game::hideStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromWeakStamina]  @ 0x000a3bc0
void Game::recoverFromWeakStamina()
{
    TODO_PORT();
}

// PORT: -[Game recoverStamina]  @ 0x000a3c70
void Game::recoverStamina()
{
    TODO_PORT();
}

// PORT: -[Game cleanCache]  @ 0x000a5af8
void Game::cleanCache()
{
    TODO_PORT();
}

// PORT: -[Game accelerometer:didAccelerate:]  @ 0x000a5b24
void Game::accelerometerDidAccelerate(ax::Object* accelerometer0, ax::Object* accelerate1)
{
    TODO_PORT();
}

// PORT: -[Game changeWindDirection]  @ 0x000a5b30
void Game::changeWindDirection()
{
    TODO_PORT();
}

// PORT: -[Game hideInterface]  @ 0x000a5b3c
void Game::hideInterface()
{
    TODO_PORT();
}

// PORT: -[Game showInterface]  @ 0x000a5c74
void Game::showInterface()
{
    TODO_PORT();
}

// PORT: -[Game fadeOut]  @ 0x000a5d88
void Game::fadeOut()
{
    TODO_PORT();
}

// PORT: -[Game fadeIn]  @ 0x000a5f18
void Game::fadeIn()
{
    TODO_PORT();
}

// PORT: -[Game amountForCategory:]  @ 0x000a76b4
int Game::amountForCategory(int category0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game cocos2DScreenShot]  @ 0x000a7aa0
ax::Object* Game::cocos2DScreenShot()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game checkForOverburden]  @ 0x000a8748
void Game::checkForOverburden()
{
    TODO_PORT();
}

// PORT: -[Game killBlackScreen]  @ 0x000a8b6c
void Game::killBlackScreen()
{
    TODO_PORT();
}

// PORT: -[Game goToInitialMicromonSelection]  @ 0x000aa15c
void Game::goToInitialMicromonSelection()
{
    TODO_PORT();
}

// PORT: -[Game startFrenzyRun]  @ 0x000abbf8
void Game::startFrenzyRun()
{
    TODO_PORT();
}

// PORT: -[Game stopFrenzyRun]  @ 0x000abea4
void Game::stopFrenzyRun()
{
    TODO_PORT();
}

// PORT: -[Game pFaceUp]  @ 0x000abed4
void Game::pFaceUp()
{
    TODO_PORT();
}

// PORT: -[Game pFaceDown]  @ 0x000abf14
void Game::pFaceDown()
{
    TODO_PORT();
}

// PORT: -[Game pFaceRight]  @ 0x000abf54
void Game::pFaceRight()
{
    TODO_PORT();
}

// PORT: -[Game pFaceLeft]  @ 0x000abf94
void Game::pFaceLeft()
{
    TODO_PORT();
}

// PORT: -[Game reduceSandstorm]  @ 0x000ac1d4
void Game::reduceSandstorm()
{
    TODO_PORT();
}

// PORT: -[Game startEmergencyRedLight]  @ 0x000ac1fc
void Game::startEmergencyRedLight()
{
    TODO_PORT();
}

// PORT: -[Game stopEmergencyRedLight]  @ 0x000ac220
void Game::stopEmergencyRedLight()
{
    TODO_PORT();
}

// PORT: -[Game mightNotDash]  @ 0x000ac5a4
void Game::mightNotDash()
{
    TODO_PORT();
}

// PORT: -[Game allowDash]  @ 0x000ac5d4
void Game::allowDash()
{
    TODO_PORT();
}

// PORT: -[Game dash]  @ 0x000ac60c
void Game::dash()
{
    TODO_PORT();
}

// PORT: -[Game dashFinished]  @ 0x000aca24
void Game::dashFinished()
{
    TODO_PORT();
}

// PORT: -[Game spawnPlayerShadow]  @ 0x000acc48
void Game::spawnPlayerShadow()
{
    TODO_PORT();
}

// PORT: -[Game walkablePixelsFromPlayerTowards:andLimit:]  @ 0x000acea4
int Game::walkablePixelsFromPlayerTowardsAndLimit(int towards0, int limit1)
{
    TODO_PORT(); return {};
}

// PORT: -[Game walkablePixelsAheadOfPlayerUpTo:]  @ 0x000ad00c
int Game::walkablePixelsAheadOfPlayerUpTo(int to0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game isRectWalkable:]  @ 0x000ad25c
bool Game::isRectWalkable(const ax::Rect& walkable0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game applicationEnteredForeground]  @ 0x000aef84
void Game::applicationEnteredForeground()
{
    TODO_PORT();
}

// PORT: -[Game preDealloc]  @ 0x000af714
void Game::preDealloc()
{
    TODO_PORT();
}

// PORT: +[Game scene]
ax::Scene* Game::scene()
{
    auto* scene = Scene::create();
    if (auto* layer = mm::create<Game>())
        scene->addChild(layer);
    return scene;
}

}  // namespace mm
