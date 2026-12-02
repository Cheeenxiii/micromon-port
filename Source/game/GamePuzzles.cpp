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

#include "game/All.h"
#include "game/DialogManager.h"
#include "game/Event.h"
#include "game/Player.h"

using namespace ax;

// Game methods: Puzzles (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game thereWasNoConfirmationBox]  @ 0x000671c8
void Game::thereWasNoConfirmationBox()
{
    TODO_PORT();
}

// PORT: -[Game checkSafariTimerFinished]  @ 0x0006d78c
void Game::checkSafariTimerFinished()
{
    TODO_PORT();
}

// PORT: -[Game activatePuzzleMode]  @ 0x00089860
void Game::activatePuzzleMode()
{
    TODO_PORT();
}

// PORT: -[Game cancelPuzzleMode]  @ 0x00089b98
void Game::cancelPuzzleMode()
{
    TODO_PORT();
}

// PORT: -[Game completePuzzle]  @ 0x00089d60
void Game::completePuzzle()
{
    TODO_PORT();
}

// PORT: -[Game updateAgujaZ]  @ 0x00091db0
void Game::updateAgujaZ()
{
    TODO_PORT();
}

// PORT: -[Game checkForFloorSwitchesWithEvent:]  @ 0x00098cd0
void Game::checkForFloorSwitchesWithEvent(const ax::ValueVector& event0)
{
    TODO_PORT();
}

// PORT: -[Game checkForBoxPuzzleCompletion]  @ 0x00098f38
void Game::checkForBoxPuzzleCompletion()
{
    TODO_PORT();
}

// PORT: -[Game boxTrackCollidesWith:]  @ 0x000991f4
bool Game::boxTrackCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkForAgujas]  @ 0x0009fcd8
void Game::checkForAgujas()
{
    TODO_PORT();
}

// PORT: -[Game updateAgujaLowering]  @ 0x000a01d8
void Game::updateAgujaLowering()
{
    TODO_PORT();
}

// PORT: -[Game checkLavaBubbles]  @ 0x000a1b58
void Game::checkLavaBubbles()
{
    TODO_PORT();
}

// PORT: -[Game confirmationBoxReported]  @ 0x000a4498
void Game::confirmationBoxReported()
{
    TODO_PORT();
}

// PORT: -[Game closeMessageBox]  @ 0x000a4e08
void Game::closeMessageBox()
{
    if (_usingConfirmationBox)
        return;
    if (!_dialogManager || !_dialogManager->isActive())
        return;
    removeBubble();
    _dialogManager->clearExistingDialogs();
    if (!_movieMode)
    {
        // Members that ObjC would message as nil (or that aren't nodes in the port) are skipped.
        auto show = [](auto* o) {
            if (auto* n = dynamic_cast<ax::Node*>(o))
                n->setVisible(true);
        };
        show(_vehicleMenu);
        show(_actionButton);
        show(_keyItems);
        show(_backpackButton);
        show(_microDexButton);
        show(_newQuestButton);
        show(_eagleMap);
        show(_currencyView);
    }
    if (!_tempEventToRunAfterDialog)
    {
        auto* ev = dynamic_cast<Event*>(eventCollidesWith(_player ? _player->getFrontRect() : Rect::ZERO));
        if (ev && at(ev->eventData(), "_trigger").asString() == "ACTION")
        {
            if ((_canInteract || !_playerRunning) && _canTalkToEvent)
            {
                interpretEvent(ev);
                _canInteract = true;
                return;
            }
        }
    }
    else
    {
        interpretEvent(_tempEventToRunAfterDialog);
    }
    _canInteract = true;
}

// PORT: -[Game createBalanceObjects]  @ 0x000a5afc
void Game::createBalanceObjects()
{
    TODO_PORT();
}

// PORT: -[Game beginBalanceSequence]  @ 0x000a5b00
void Game::beginBalanceSequence()
{
    TODO_PORT();
}

// PORT: -[Game closestBalanceStartPoint]  @ 0x000a5b04
ax::Object* Game::closestBalanceStartPoint()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game closestBalanceEndPoint]  @ 0x000a5b08
ax::Object* Game::closestBalanceEndPoint()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game balanceAxis]  @ 0x000a5b0c
ax::Object* Game::balanceAxis()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game updateBalanceLogic]  @ 0x000a5b10
void Game::updateBalanceLogic()
{
    TODO_PORT();
}

// PORT: -[Game balanceRectForDirection:]  @ 0x000a5b14
ax::Rect Game::balanceRectForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game playerBalanceWalk]  @ 0x000a5b28
void Game::playerBalanceWalk()
{
    TODO_PORT();
}

// PORT: -[Game balanceDirectionChosen:]  @ 0x000a5b2c
void Game::balanceDirectionChosen(const std::string& chosen0)
{
    TODO_PORT();
}

// PORT: -[Game balanceJumpByPointToEnd:]  @ 0x000a5b34
ax::Vec2 Game::balanceJumpByPointToEnd(ax::Object* end0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game balancePlayerFallOfType:]  @ 0x000a5b38
void Game::balancePlayerFallOfType(int type0)
{
    TODO_PORT();
}

// PORT: -[Game repositionPlayerAtBalanceCheckPoint]  @ 0x000a5fec
void Game::repositionPlayerAtBalanceCheckPoint()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromBalanceSequence]  @ 0x000a6178
void Game::recoverFromBalanceSequence()
{
    TODO_PORT();
}

// PORT: -[Game loseBalanceMode]  @ 0x000a6210
void Game::loseBalanceMode()
{
    TODO_PORT();
}

// PORT: -[Game unlockBalanceAcceleration]  @ 0x000a62c0
void Game::unlockBalanceAcceleration()
{
    TODO_PORT();
}

// PORT: -[Game createFloorCracks]  @ 0x000a6330
void Game::createFloorCracks()
{
    TODO_PORT();
}

// PORT: -[Game updateFloorCrackLogic]  @ 0x000a69a8
void Game::updateFloorCrackLogic()
{
    TODO_PORT();
}

// PORT: -[Game playerOnWhatCrack]  @ 0x000a6c38
int Game::playerOnWhatCrack()
{
    TODO_PORT(); return {};
}

// PORT: -[Game breakCurrentFloorCrack]  @ 0x000a6ed0
void Game::breakCurrentFloorCrack()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromFloorCrackFall]  @ 0x000a74b0
void Game::recoverFromFloorCrackFall()
{
    TODO_PORT();
}

// PORT: -[Game resetAllFloorCracks]  @ 0x000a7548
void Game::resetAllFloorCracks()
{
    TODO_PORT();
}

// PORT: -[Game playerFloorCrackFall]  @ 0x000a7864
void Game::playerFloorCrackFall()
{
    TODO_PORT();
}

// PORT: -[Game checkForCrackCheckpoints]  @ 0x000a7878
void Game::checkForCrackCheckpoints()
{
    TODO_PORT();
}

// PORT: -[Game spawnBalanceWind]  @ 0x000a9cf0
void Game::spawnBalanceWind()
{
    TODO_PORT();
}

// PORT: -[Game rockExplosionAt:]  @ 0x000ab758
void Game::rockExplosionAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game shouldShowCanisterTracker]  @ 0x000af090
bool Game::shouldShowCanisterTracker()
{
    TODO_PORT(); return {};
}

// PORT: -[Game hitRockSplashAt:]  @ 0x000af32c
void Game::hitRockSplashAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game finishHitRock]  @ 0x000af66c
void Game::finishHitRock()
{
    TODO_PORT();
}

// PORT: -[Game destroyHitRockLayer]  @ 0x000af6a0
void Game::destroyHitRockLayer()
{
    TODO_PORT();
}

}  // namespace mm
