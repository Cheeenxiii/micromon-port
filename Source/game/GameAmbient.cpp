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

// Game methods: Ambient (split by tools/codegen/split_class.py)

namespace mm
{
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

}  // namespace mm
