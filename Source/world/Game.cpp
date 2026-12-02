#include "world/Game.h"

#include "core/GameData.h"
#include "core/Input.h"
#include "ui/VirtualJoystick.h"
#include "world/OMap.h"
#include "world/SpriteCharacter.h"

#include <cmath>
#include <cstdlib>

using namespace ax;

namespace mm
{
namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70 (vehicles not ported yet)
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;  // walking on a floor crack (not ported yet)
[[maybe_unused]] constexpr float kOverburdened = 9.0f;  // over inventory capacity (not ported yet)

// PROVISIONAL: the player's collision box (feet), until the exact one from
// -[Game playerCollidesWithCollision] / -[Player getFrontRect] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;
}  // namespace

Scene* Game::scene()
{
    auto* scene = Scene::create();
    if (auto* layer = Game::create())
        scene->addChild(layer);
    return scene;
}

Game* Game::create()
{
    auto* g = new Game();
    if (g->init())
    {
        g->autorelease();
        return g;
    }
    delete g;
    return nullptr;
}

bool Game::init()
{
    if (!Layer::init())
        return false;
    _world = Node::create();
    addChild(_world, 0);

    // Joystick on the left 60% of the screen, above the world.
    const Size vis = Director::getInstance()->getVisibleSize();
    auto* stick    = VirtualJoystick::create();
    stick->setActiveArea(Rect(0, 0, vis.width * 0.6f, vis.height));
    addChild(stick, 10);
    Input::shared().attachKeyboard(this);

    // Debug overlay toggle (F3), or on from start with MICROMON_DEBUG=1.
    auto* keys          = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, Event*) {
        if (code == EventKeyboard::KeyCode::KEY_F3)
            toggleDebugOverlay();
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);

    // Start where GameData says (new game: -[GameData resetAllData]). Saves come later.
    const auto& gd = GameData::shared();
    if (!loadMap(gd.mapName(), gd.playerPosition(), gd.extraPosition(), gd.playerDirection()))
        return false;

    if (const char* d = std::getenv("MICROMON_DEBUG"); d && *d == '1')
        toggleDebugOverlay();
    scheduleUpdate();
    return true;
}

bool Game::loadMap(const std::string& mapName, const Vec2& tile, const Vec2& extra, const std::string& direction)
{
    const auto& props = GameData::shared().mapProperties(mapName);
    std::string file  = valueString(props, "File", mapName + ".tmx");
    if (_map)
        _map->removeFromParent();
    _map = OMap::create(file);
    if (!_map)
        return false;
    _mapName = mapName;
    _world->addChild(_map, 0);
    _collisions.build(_map->map());

    // Character frames sit on a full-screen (480x320 pt) canvas with the
    // character near its centre, so the node position is the character's centre,
    // as in the original.
    _player       = Node::create();
    _playerSprite = SpriteCharacter::create(GameData::shared().currentAvatarFile(), true, direction);
    if (_playerSprite)
        _player->addChild(_playerSprite);
    _map->map()->addChild(_player, _map->playerZ());

    // -[Game init] (iPhone branch): tile positions are 1-based with Y counted
    // from the bottom; the player stands 5 pt above the tile centre:
    //   position = (X*32 - 16, Y*32 - 16 + 5), then the extra offset.
    const Size ts  = OMap::tileSizeInPoints(_map->map());
    const Size msz = _map->map()->getMapSize();
    _player->setPosition(Vec2(tile.x * ts.width - ts.width * 0.5f, tile.y * ts.height - ts.height * 0.5f + 5.0f) +
                         extra);
    AXLOGI("Game: loaded {} ({}x{} tiles of {} pt), {} tile / {} box-track / {} rect collisions", file, msz.width,
           msz.height, ts.width, _collisions.tileRects().size(), _collisions.boxTrackRects().size(),
           _collisions.rectCollisions().size());
    updateCamera();
    if (_debug)
        drawDebugOverlay();
    return true;
}

Rect Game::playerCollisionRect(const Vec2& pos) const
{
    // The visible character is ~53x60 pt, drawn ~2.5 pt below the node centre,
    // so its feet are ~32 pt below the node position.
    return Rect(pos.x - kFeetWidth * 0.5f, pos.y - 32.0f, kFeetWidth, kFeetHeight);
}

void Game::update(float dt)
{
    checkJoystick(dt);
    updateCamera();
}

// PORT: -[Game checkJoystick:]  (TODO_PORT: events, grass, stamina, vehicles, corner push)
void Game::checkJoystick(float dt)
{
    // Ported from -[Game checkJoystick:] (movement part only).
    auto& in = Input::shared();
    if (!_player || !_playerSprite)
        return;
    if (!in.joystickActive())
    {
        _playerSprite->playAnimation("Idle", false);
        return;
    }

    // Degrees -> facing and per-axis step, exactly as the original's table:
    // 0/360 Right, 90 Up, 180 Left, 270 Down; diagonals face Right/Left.
    const float step = kStepWalk;  // vehicles not ported yet (kStepVehicle)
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
    _playerSprite->changeDirection(facing);

    // Running needs the Running Shoes switch in the original; that switch isn't
    // loaded yet, so running is allowed for now.
    const bool running = in.runHeld();
    const float factor = running ? kRunFactor : kWalkFactor;
    _playerSprite->playAnimation(running ? "Run" : "Walk", false);

    // PROVISIONAL collision response: try each axis separately (slide along
    // walls). The original also nudges around corners ("push" matrix points).
    Vec2 pos = _player->getPosition();
    Vec2 tryX(pos.x + sx * factor * dt, pos.y);
    if (sx != 0 && !_collisions.blocks(playerCollisionRect(tryX)))
        pos = tryX;
    Vec2 tryY(pos.x, pos.y + sy * factor * dt);
    if (sy != 0 && !_collisions.blocks(playerCollisionRect(tryY)))
        pos = tryY;
    _player->setPosition(pos);
}

// PORT: -[Game updateCamera]  (TODO_PORT: provisional clamp camera)
void Game::updateCamera()
{
    // PROVISIONAL: centre on the player, clamped to the map edges.
    // The original's -[Game updateCamera]/-[Game perfectCamera] are not translated yet.
    if (!_player || !_map)
        return;
    const Size vis   = Director::getInstance()->getVisibleSize();
    const Vec2 org   = Director::getInstance()->getVisibleOrigin();
    const Size mapSz = _map->sizeInPoints();
    Vec2 p           = _player->getPosition();
    float x          = vis.width * 0.5f - p.x;
    float y          = vis.height * 0.5f - p.y;
    x = mapSz.width <= vis.width ? (vis.width - mapSz.width) * 0.5f : std::clamp(x, vis.width - mapSz.width, 0.0f);
    y = mapSz.height <= vis.height ? (vis.height - mapSz.height) * 0.5f
                                    : std::clamp(y, vis.height - mapSz.height, 0.0f);
    _world->setPosition(org + Vec2(std::round(x), std::round(y)));
    if (_debug)
        drawDebugOverlay();
}

void Game::toggleDebugOverlay()
{
    if (_debug)
    {
        _debug->removeFromParent();
        _debug = nullptr;
        return;
    }
    _debug = DrawNode::create();
    _map->map()->addChild(_debug, 1000);
    drawDebugOverlay();
}

void Game::drawDebugOverlay()
{
    _debug->clear();
    auto box = [&](const Rect& r, const Color4F& c) {
        _debug->drawRect(r.origin, Vec2(r.getMaxX(), r.getMaxY()), c);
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
}  // namespace mm
