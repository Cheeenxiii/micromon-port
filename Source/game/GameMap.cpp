#include "game/Game.h"

#include "core/Input.h"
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

// Game methods: Map (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game showNowSavingForAutoSave]  @ 0x0006a774
void Game::showNowSavingForAutoSave()
{
    TODO_PORT();
}

// PORT: -[Game loadCanisterSystem]  @ 0x0006b774
void Game::loadCanisterSystem()
{
    TODO_PORT();
}

// PORT: -[Game loadPopupManager]  @ 0x0006c2d0
void Game::loadPopupManager()
{
    TODO_PORT();
}

// PORT: -[Game loadVehicleMenu]  @ 0x0006d948
void Game::loadVehicleMenu()
{
    TODO_PORT();
}

// PORT: -[Game loadNotifications]  @ 0x0006e25c
void Game::loadNotifications()
{
    TODO_PORT();
}

// PORT: -[Game loadStairs]  @ 0x0006e4dc
void Game::loadStairs()
{
    TODO_PORT();
}

// PORT: -[Game currentStair]  @ 0x0006e9d8
ax::Object* Game::currentStair()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game loadDexAndBackpackButtons]  @ 0x00071bc4
void Game::loadDexAndBackpackButtons()
{
    TODO_PORT();
}

// PORT: -[Game loadEntradas]  @ 0x000735a0
void Game::loadEntradas()
{
    TODO_PORT();
}

// PORT: -[Game loadBackpackBar]  @ 0x00073a08
void Game::loadBackpackBar()
{
    TODO_PORT();
}

// PORT: -[Game dayTransition:]  @ 0x00077f28
void Game::dayTransition(ax::Object* transition0)
{
    TODO_PORT();
}

// PORT: -[Game recoverFromDayTransition]  @ 0x000780e4
void Game::recoverFromDayTransition()
{
    TODO_PORT();
}

// PORT: -[Game executeDayChange]  @ 0x000780f8
void Game::executeDayChange()
{
    TODO_PORT();
}

// PORT: -[Game saveMapData]  @ 0x0008a4b4
void Game::saveMapData()
{
    TODO_PORT();
}

// PORT: -[Game transferToMap:withPosition:andDirection:]  @ 0x00091f78
void Game::transferToMapWithPositionAndDirection(const std::string& map0, const ax::Vec2& position1, const std::string& direction2)
{
    TODO_PORT();
}

// PORT: -[Game createMapSprites]  @ 0x00093448
void Game::createMapSprites()
{
    TODO_PORT();
}

// PORT: -[Game enterMapBlackTransition]  @ 0x00099318
void Game::enterMapBlackTransition()
{
    TODO_PORT();
}

// PORT: -[Game exitMapBlackTransition]  @ 0x00099470
void Game::exitMapBlackTransition()
{
    TODO_PORT();
}

// PORT: -[Game executeMapTransition]  @ 0x000996f8
void Game::executeMapTransition()
{
    TODO_PORT();
}

// PORT: -[Game transitionToBattle]  @ 0x0009baa8
void Game::transitionToBattle()
{
    TODO_PORT();
}

// PORT: -[Game battleLoading]  @ 0x0009ce64
void Game::battleLoading()
{
    TODO_PORT();
}

// PORT: -[Game leavingMap]  @ 0x0009fc90
void Game::leavingMap()
{
    TODO_PORT();
}

// PORT: -[Game loadTeleportButton]  @ 0x000a2f0c
void Game::loadTeleportButton()
{
    TODO_PORT();
}

// PORT: -[Game loadStaminaBar]  @ 0x000a3900
void Game::loadStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game loadKeyItems]  @ 0x000a4c58
void Game::loadKeyItems()
{
    TODO_PORT();
}

// PORT: -[Game getMapSize]  @ 0x000a4d6c
ax::Size Game::getMapSize()
{
    TODO_PORT(); return {};
}

// PORT: -[Game savePlayerPosition]  @ 0x000a541c
void Game::savePlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game loadCrackCheckpoints]  @ 0x000a6750
void Game::loadCrackCheckpoints()
{
    TODO_PORT();
}

// PORT: -[Game loadPet]  @ 0x000a7abc
void Game::loadPet()
{
    TODO_PORT();
}

// PORT: -[Game loadQueuedPetSteps]  @ 0x000a7ce4
void Game::loadQueuedPetSteps()
{
    TODO_PORT();
}

// PORT: -[Game reloadAvatarSprite]  @ 0x000a7ed0
void Game::reloadAvatarSprite()
{
    TODO_PORT();
}

// PORT: -[Game reloadPetSprite]  @ 0x000a8144
void Game::reloadPetSprite()
{
    TODO_PORT();
}

// PORT: -[Game loadCurrencyView]  @ 0x000a85e0
void Game::loadCurrencyView()
{
    TODO_PORT();
}

// PORT: -[Game loadInfiniteDessertLayer]  @ 0x000a86cc
void Game::loadInfiniteDessertLayer()
{
    TODO_PORT();
}

// PORT: -[Game checkForTransferCollisionWithFrontRect:]  @ 0x000ad394
bool Game::checkForTransferCollisionWithFrontRect(const ax::Rect& rect0)
{
    TODO_PORT(); return {};
}

}  // namespace mm
