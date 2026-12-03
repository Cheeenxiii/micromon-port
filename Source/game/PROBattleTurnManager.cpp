#include "game/PROBattleTurnManager.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleTurnManager initWithSleeping:orBumped:]  @ 0x0010fea8
bool PROBattleTurnManager::initWithSleepingOrBumped(bool sleeping0, bool bumped1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleTurnManager initWithSleeping:orBumped:andBackFirst:]  @ 0x0010ffb4
bool PROBattleTurnManager::initWithSleepingOrBumpedAndBackFirst(bool sleeping0, bool bumped1, bool first2)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:]  @ 0x001100c4
void PROBattleTurnManager::loadWithBackMonsterDataAndFrontMonsterDataAndModifier(const ax::ValueMap& data0,
                                                                                 const ax::ValueMap& data1,
                                                                                 const ax::Vec2& modifier2)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:andExtras:]  @ 0x00110470
void PROBattleTurnManager::loadWithBackMonsterDataAndFrontMonsterDataAndModifierAndExtras(const ax::ValueMap& data0,
                                                                                          const ax::ValueMap& data1,
                                                                                          const ax::Vec2& modifier2,
                                                                                          const ax::Vec2& extras3)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager loadBackground]  @ 0x00110858
void PROBattleTurnManager::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager loadArrow]  @ 0x00110988
void PROBattleTurnManager::loadArrow()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager loadInitialSlots]  @ 0x00110ba0
void PROBattleTurnManager::loadInitialSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager executeLogic]  @ 0x001110e4
void PROBattleTurnManager::executeLogic()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager spendTurn]  @ 0x001113c4
void PROBattleTurnManager::spendTurn()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager stunMonsterForDirection:]  @ 0x001117b8
void PROBattleTurnManager::stunMonsterForDirection(const std::string& direction0)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager addSlot:andIndex:]  @ 0x00111918
void PROBattleTurnManager::addSlotAndIndex(const std::string& slot0, int index1)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager removeAllSlots]  @ 0x001121c0
void PROBattleTurnManager::removeAllSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager removeSlot:]  @ 0x001123b0
void PROBattleTurnManager::removeSlot(ax::Node* slot0)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager animateFirstSlot]
// PORT-AUTO
void PROBattleTurnManager::animateFirstSlot()
{
    this->unschedule("animateFirstSlot");
    this->animateSlotAtIndex(0);
    return;
}

// PORT: -[PROBattleTurnManager animateSlotAtIndex:]  @ 0x00112400
void PROBattleTurnManager::animateSlotAtIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager currentTurn]  @ 0x00112604
std::string PROBattleTurnManager::currentTurn()
{
    TODO_PORT();
    return nullptr;
}

// PORT: -[PROBattleTurnManager normalizeSpeeds]  @ 0x0011267c
void PROBattleTurnManager::normalizeSpeeds()
{
    TODO_PORT();
}

// PORT: -[PROBattleTurnManager normalizeSpeed:]  @ 0x001126c0
void PROBattleTurnManager::normalizeSpeed(float* speed0)
{
    TODO_PORT();
}

}  // namespace mm
