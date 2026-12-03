#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

// PROBattleScene methods: Flow (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[PROBattleScene performDelayedMonsterSummon]  @ 0x000f5c40
void PROBattleScene::performDelayedMonsterSummon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene summonMonsterWithData:andDirection:]  @ 0x000f5cc8
void PROBattleScene::summonMonsterWithDataAndDirection(const ax::ValueMap& data0, const std::string& direction1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene replaceFrontMonsterWithFrontPartyIndex:]  @ 0x000f8c8c
void PROBattleScene::replaceFrontMonsterWithFrontPartyIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene replaceMonsterAtDirection:withData:]  @ 0x000f8ce8
void PROBattleScene::replaceMonsterAtDirectionWithData(const std::string& direction0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene grantExperienceFromDeadEnemyMicromonID:andData:]  @ 0x00102c50
void PROBattleScene::grantExperienceFromDeadEnemyMicromonIDAndData(int id0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene beginBattle]  @ 0x0010360c
void PROBattleScene::beginBattle()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeTurn]  @ 0x00103924
void PROBattleScene::executeTurn()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene forceMicromonChange]  @ 0x00104500
void PROBattleScene::forceMicromonChange()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForBattleEnd]  @ 0x0010460c
void PROBattleScene::checkForBattleEnd()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForEnemyStatusEffects]  @ 0x00105204
void PROBattleScene::checkForEnemyStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForPlayerStatusEffects]  @ 0x001052f4
void PROBattleScene::checkForPlayerStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene enemyTurn]  @ 0x00105358
void PROBattleScene::enemyTurn()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateStatusBars]  @ 0x00105460
void PROBattleScene::updateStatusBars()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene beginEvolutionMonsterSequence]  @ 0x0010569c
void PROBattleScene::beginEvolutionMonsterSequence()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeEvolutionLogic]  @ 0x00105770
void PROBattleScene::executeEvolutionLogic()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene evolutionMonsterDataForMonster:]  @ 0x0010580c
ax::ValueMap PROBattleScene::evolutionMonsterDataForMonster(const ax::ValueMap& monster0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene performEvolutionAnimationFromMonster:toTarget:]  @ 0x001058f0
void PROBattleScene::performEvolutionAnimationFromMonsterToTarget(ax::ValueMap& monster0, const ax::ValueMap& target1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene removeFrontMicromon]  @ 0x00105d88
void PROBattleScene::removeFrontMicromon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getMonsterInstanceDataForDirection:]  @ 0x00105e18
ax::ValueMap& PROBattleScene::getMonsterInstanceDataForDirection(const std::string& direction0)
{
    TODO_PORT();
    static ax::ValueMap dummy;
    return dummy;
}

// PORT: -[PROBattleScene getBasePositionForDirection:]  @ 0x00106f28
ax::Vec2 PROBattleScene::getBasePositionForDirection(const std::string& direction0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene bothMonstersStillAlive]  @ 0x00107208
bool PROBattleScene::bothMonstersStillAlive()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene deadMonster]  @ 0x001072c4
PROBattleMonster* PROBattleScene::deadMonster()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene playerHasAliveMicromon]  @ 0x00107384
bool PROBattleScene::playerHasAliveMicromon()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene scoreScreenDone]  @ 0x001079d4
void PROBattleScene::scoreScreenDone()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene statDistributionScreenDone]  @ 0x00107a50
void PROBattleScene::statDistributionScreenDone()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToRun]  @ 0x00107f24
void PROBattleScene::attemptToRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene successRun]  @ 0x00108110
void PROBattleScene::successRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene failRun]  @ 0x001084a4
void PROBattleScene::failRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene createRunDialogWithText:]  @ 0x0010861c
void PROBattleScene::createRunDialogWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene killSprite:]  @ 0x0010898c
void PROBattleScene::killSprite(ax::Node* sprite0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene monsterForDirection:]  @ 0x001089c0
PROBattleMonster* PROBattleScene::monsterForDirection(const std::string& direction0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene getLocalPlayerPartyData]  @ 0x00108a24
ax::ValueVector& PROBattleScene::getLocalPlayerPartyData()
{
    TODO_PORT();
    static ax::ValueVector dummy;
    return dummy;
}

// PORT: -[PROBattleScene removeSender:]  @ 0x00108a54
void PROBattleScene::removeSender(ax::Node* sender0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene goToMap]  @ 0x00108a68
void PROBattleScene::goToMap()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene saveBattleData]  @ 0x00108be0
void PROBattleScene::saveBattleData()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getBattleInformation]  @ 0x00108df4
ax::ValueMap& PROBattleScene::getBattleInformation()
{
    TODO_PORT();
    static ax::ValueMap dummy;
    return dummy;
}

// PORT: -[PROBattleScene firstAliveMicromonInPlayerParty]  @ 0x00108e04
ax::ValueMap PROBattleScene::firstAliveMicromonInPlayerParty()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene indexOfFirstAliveMicromonInPlayerParty]  @ 0x00108ee4
int PROBattleScene::indexOfFirstAliveMicromonInPlayerParty()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene backMaxStamina]  @ 0x00109010
int PROBattleScene::backMaxStamina()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene backStamina]  @ 0x00109074
int PROBattleScene::backStamina()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene rebootDeadMicromon]  @ 0x00109140
void PROBattleScene::rebootDeadMicromon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene numberOfAliveMicromonInParty]  @ 0x00109448
int PROBattleScene::numberOfAliveMicromonInParty()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene cannotRunFromTrainerBattle]  @ 0x00109544
void PROBattleScene::cannotRunFromTrainerBattle()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene lootLayerNextButtonPressed]  @ 0x0010a310
void PROBattleScene::lootLayerNextButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene healBackMicromonHPFor:]  @ 0x0010b620
void PROBattleScene::healBackMicromonHPFor(int for0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene healBackMicromonStaminaFor:]  @ 0x0010b67c
void PROBattleScene::healBackMicromonStaminaFor(int for0)
{
    TODO_PORT();
}

}  // namespace mm
