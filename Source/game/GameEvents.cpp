#include "game/Game.h"

#include "game/Event.h"
#include "game/GameData.h"

// Game methods of the event system: script interpreter, conditions, action button,
// event triggers. Split from Game.cpp so the event system can be translated separately.

using namespace ax;

namespace mm
{
// PORT: -[Game interpretEvent:]  @ 0x00079ddc
void Game::interpretEvent(const ax::ValueVector& event0)
{
    TODO_PORT();
}

// PORT: -[Game interpretCondition:]  @ 0x000793bc
bool Game::interpretCondition(const std::string& condition0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game interpretEvents]  @ 0x000972d0
void Game::interpretEvents()
{
    TODO_PORT();
}

// PORT: -[Game interpretAction:fromEvent:]  @ 0x000975dc
void Game::interpretActionFromEvent(ax::Object* action0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game interpretAutomaticEvents]  @ 0x000710ec
void Game::interpretAutomaticEvents()
{
    TODO_PORT();
}

// PORT: -[Game actionButtonPressed]  @ 0x00078d88
void Game::actionButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Game checkForPressedActionButton]  @ 0x000a45d4
void Game::checkForPressedActionButton()
{
    TODO_PORT();
}

// PORT: -[Game resumeWaitingEvent]  @ 0x000aa2b8
void Game::resumeWaitingEvent()
{
    TODO_PORT();
}

// PORT: -[Game eventCollidesWith:]  @ 0x00092688
ax::Object* Game::eventCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game eventOverlapsWith:]  @ 0x00092928
ax::Object* Game::eventOverlapsWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game createBubblexOnTarget:ofType:]  @ 0x000aa370
void Game::createBubblexOnTargetOfType(const std::string& target0, const std::string& type1)
{
    TODO_PORT();
}

// PORT: -[Game updateBubblexes]  @ 0x000aa9d8
void Game::updateBubblexes()
{
    TODO_PORT();
}

// PORT: -[Game createActionButton]  @ 0x000780fc
void Game::createActionButton()
{
    TODO_PORT();
}

// PORT: -[Game enableActionButton]  @ 0x0006d6fc
void Game::enableActionButton()
{
    TODO_PORT();
}

// PORT: -[Game disableActionButton]  @ 0x0006d744
void Game::disableActionButton()
{
    TODO_PORT();
}

// PORT: -[Game changeActionButtonState:]  @ 0x000a40d8
void Game::changeActionButtonState(ax::Object* state0)
{
    TODO_PORT();
}

// PORT: -[Game buttonPressed:]  @ 0x000782c8
void Game::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[Game checkForEventZPosition]  @ 0x000a3e1c
void Game::checkForEventZPosition()
{
    TODO_PORT();
}

// PORT: -[Game executeQuestSignalChange:]  @ 0x00079c1c
void Game::executeQuestSignalChange(ax::Object* change0)
{
    TODO_PORT();
}

// PORT: -[Game interpretDirection:]  @ 0x00097768
int Game::interpretDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game interpretPushWithDirection:matrixPoint:]  @ 0x00090560
void Game::interpretPushWithDirectionMatrixPoint(const std::string& direction0, int point1)
{
    TODO_PORT();
}

// PORT: -[Game createEventIcon:at:]  @ 0x0008ffb8
void Game::createEventIconAt(ax::Object* icon0, const ax::Vec2& at1)
{
    TODO_PORT();
}

// PORT: -[Game displayBubbleOfType:]  @ 0x000a50c4
void Game::displayBubbleOfType(const std::string& type0)
{
    TODO_PORT();
}

// PORT: -[Game removeBubble]  @ 0x000a5488
void Game::removeBubble()
{
    TODO_PORT();
}

// PORT: -[Game removeBubble:]  @ 0x000a8b20
void Game::removeBubble(ax::Object* bubble0)
{
    TODO_PORT();
}

}  // namespace mm
