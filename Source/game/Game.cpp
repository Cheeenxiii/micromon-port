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

// PORT: -[Game gah]  @ 0x0006b758
void Game::gah()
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

// PORT: -[Game badgeExplosionSound]  @ 0x0008be94
void Game::badgeExplosionSound()
{
    TODO_PORT();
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

// PORT: -[Game killSprite:]  @ 0x00097aac
void Game::killSprite(ax::Object* sprite0)
{
    if (auto* n = dynamic_cast<ax::Node*>(sprite0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game removeSpriteFromParent:]  @ 0x0009e31c
void Game::removeSpriteFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[Game isPointInsideScreen:]  @ 0x0009ef18
bool Game::isPointInsideScreen(const ax::Vec2& screen0)
{
    TODO_PORT(); return {};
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

// PORT: -[Game cleanCache]  @ 0x000a5af8
void Game::cleanCache()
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
