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

// Game methods: Movement (split by tools/codegen/split_class.py)

namespace mm
{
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

// PORT: -[Game playRunningSound]  @ 0x000716fc
void Game::playRunningSound()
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

// PORT: -[Game tileCoordForPosition:]  @ 0x00097944
ax::Vec2 Game::tileCoordForPosition(const ax::Vec2& position0)
{
    TODO_PORT(); return {};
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

// PORT: -[Game insideFootprintAera:]  @ 0x0009e330
bool Game::insideFootprintAera(const ax::Vec2& aera0)
{
    TODO_PORT(); return {};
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

// PORT: -[Game checkForOverburden]  @ 0x000a8748
void Game::checkForOverburden()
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

}  // namespace mm
