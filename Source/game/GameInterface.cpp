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

// Game methods: Interface (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game updateTrainerTimers]  @ 0x00067200
void Game::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[Game generateDebugInfo]  @ 0x00067298
void Game::generateDebugInfo()
{
    TODO_PORT();
}

// PORT: -[Game popupWithText:]  @ 0x0006b998
void Game::popupWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[Game noMorePopups]  @ 0x0006b9d8
void Game::noMorePopups()
{
    TODO_PORT();
}

// PORT: -[Game popupManagerActive]  @ 0x0006bbc0
bool Game::popupManagerActive()
{
    TODO_PORT(); return {};
}

// PORT: -[Game vehicleButtonPressed]  @ 0x0006db4c
void Game::vehicleButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Game report_memory]  @ 0x0006e164
void Game::report_memory()
{
    TODO_PORT();
}

// PORT: -[Game updateHatchingEggs]  @ 0x0006e2f4
void Game::updateHatchingEggs()
{
    TODO_PORT();
}

// PORT: -[Game closeQuestView]  @ 0x0006e328
void Game::closeQuestView()
{
    TODO_PORT();
}

// PORT: -[Game showShoppingArrowAt:]  @ 0x0006e804
void Game::showShoppingArrowAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game killShoppingArrow]  @ 0x0006e9c0
void Game::killShoppingArrow()
{
    TODO_PORT();
}

// PORT: -[Game checkForInventoryCapacity]  @ 0x0006edf0
void Game::checkForInventoryCapacity()
{
    TODO_PORT();
}

// PORT: -[Game requestReview]  @ 0x0006edf4
void Game::requestReview()
{
    TODO_PORT();
}

// PORT: -[Game enterMicroDex]  @ 0x00071ec8
void Game::enterMicroDex()
{
    TODO_PORT();
}

// PORT: -[Game openInventory]  @ 0x000721f0
void Game::openInventory()
{
    TODO_PORT();
}

// PORT: -[Game enterBackpack]  @ 0x00072368
void Game::enterBackpack()
{
    TODO_PORT();
}

// PORT: -[Game reportMemoryUsage]  @ 0x00073584
void Game::reportMemoryUsage()
{
    TODO_PORT();
}

// PORT: -[Game toBattle]  @ 0x00077250
void Game::toBattle()
{
    TODO_PORT();
}

// PORT: -[Game questProgressNotificationFrom:to:andQuest:]  @ 0x00089f18
void Game::questProgressNotificationFromToAndQuest(int from0, int to1, int quest2)
{
    TODO_PORT();
}

// PORT: -[Game questsMenuGone]  @ 0x0008a20c
void Game::questsMenuGone()
{
    TODO_PORT();
}

// PORT: -[Game goToMenu]  @ 0x0008a220
void Game::goToMenu()
{
    TODO_PORT();
}

// PORT: -[Game goToQuests]  @ 0x0008a2a8
void Game::goToQuests()
{
    TODO_PORT();
}

// PORT: -[Game createMenuButton]  @ 0x0008a5ac
void Game::createMenuButton()
{
    TODO_PORT();
}

// PORT: -[Game createQuestButton]  @ 0x0008a6cc
void Game::createQuestButton()
{
    TODO_PORT();
}

// PORT: -[Game movePet:andDirection:andTime:]  @ 0x0008fbb4
void Game::movePetAndDirectionAndTime(ax::Object* pet0, const ax::Vec2& direction1, float time2)
{
    TODO_PORT();
}

// PORT: -[Game triggerRareBattle]  @ 0x0009c604
void Game::triggerRareBattle()
{
    TODO_PORT();
}

// PORT: -[Game enterBattle]  @ 0x000a5500
void Game::enterBattle()
{
    TODO_PORT();
}

// PORT: -[Game goToShopMessage]  @ 0x000a597c
void Game::goToShopMessage()
{
    TODO_PORT();
}

// PORT: -[Game allowGoToShopMessage]  @ 0x000a5ab8
void Game::allowGoToShopMessage()
{
    TODO_PORT();
}

// PORT: -[Game totalItems]  @ 0x000a7680
int Game::totalItems()
{
    TODO_PORT(); return {};
}

// PORT: -[Game closeInventoryScene]  @ 0x000a7868
void Game::closeInventoryScene()
{
    TODO_PORT();
}

// PORT: -[Game updatePetZOrder]  @ 0x000a7d58
void Game::updatePetZOrder()
{
    TODO_PORT();
}

// PORT: -[Game dismissInterfaceTutorial]  @ 0x000aa304
void Game::dismissInterfaceTutorial()
{
    TODO_PORT();
}

}  // namespace mm
