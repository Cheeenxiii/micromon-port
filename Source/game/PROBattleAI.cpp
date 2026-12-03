#include "game/PROBattleAI.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleAI initWithType:andBattleInformation:andScene:]  @ 0x0010cc88
bool PROBattleAI::initWithTypeAndBattleInformationAndScene(int type0,
                                                           const ax::ValueMap& information1,
                                                           PROBattleScene* scene2)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI checkForAIType]
// PORT-AUTO
void PROBattleAI::checkForAIType()
{
    auto iVar1 = _type;
    if (iVar1 == 2)
    {
        this->loadEnemyData();
        return;
    }
    if (iVar1 == 1)
    {
        this->loadTrainerAI();
        return;
    }
    if (iVar1 == 0)
    {
        this->loadWildAI();
        return;
    }
    return;
}

// PORT: -[PROBattleAI checkForShinyWildMonster]  @ 0x0010cdbc
void PROBattleAI::checkForShinyWildMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI loadWildAI]  @ 0x0010d124
void PROBattleAI::loadWildAI()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI loadTrainerAI]  @ 0x0010d198
void PROBattleAI::loadTrainerAI()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI loadEnemyData]  @ 0x0010d470
void PROBattleAI::loadEnemyData()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI releaseLocalData]  @ 0x0010d528
void PROBattleAI::releaseLocalData()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI summonMonster:]  @ 0x0010d68c
void PROBattleAI::summonMonster(int monster0)
{
    TODO_PORT();
}

// PORT: -[PROBattleAI thinkNextMove]  @ 0x0010d75c
void PROBattleAI::thinkNextMove()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI executeMove:]  @ 0x0010d968
void PROBattleAI::executeMove(const std::string& move0)
{
    TODO_PORT();
}

// PORT: -[PROBattleAI currentMicromon]  @ 0x0010db34
ax::ValueMap& PROBattleAI::currentMicromon()
{
    TODO_PORT();
    static ax::ValueMap dummy;
    return dummy;
}

// PORT: -[PROBattleAI lowHPForMonster:]  @ 0x0010dbc0
bool PROBattleAI::lowHPForMonster(const ax::ValueMap& monster0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI lowStaminaForMonster:]  @ 0x0010dc70
bool PROBattleAI::lowStaminaForMonster(const ax::ValueMap& monster0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI trainerHasHealingItems]  @ 0x0010dd20
bool PROBattleAI::trainerHasHealingItems()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI trainerHasStaminaItems]  @ 0x0010df40
bool PROBattleAI::trainerHasStaminaItems()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI trainerPartyAliveMonsters]  @ 0x0010e160
int PROBattleAI::trainerPartyAliveMonsters()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI possibleSkillsForMonster:]  @ 0x0010e26c
ax::ValueVector PROBattleAI::possibleSkillsForMonster(const ax::ValueMap& monster0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI randomUsableSkillName]  @ 0x0010e404
std::string PROBattleAI::randomUsableSkillName()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI randomHealingItem]  @ 0x0010e764
std::string PROBattleAI::randomHealingItem()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI randomStaminaItem]  @ 0x0010eae0
std::string PROBattleAI::randomStaminaItem()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI healParty]  @ 0x0010ee5c
void PROBattleAI::healParty()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI partySize]  @ 0x0010f170
int PROBattleAI::partySize()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI livingPartySize]  @ 0x0010f1d0
int PROBattleAI::livingPartySize()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI partyMicromonWithMoreHPThanCurrentOne]  @ 0x0010f35c
std::vector<ax::ValueMap*> PROBattleAI::partyMicromonWithMoreHPThanCurrentOne()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI currentMicromonDied]  @ 0x0010f4fc
void PROBattleAI::currentMicromonDied()
{
    TODO_PORT();
}

// PORT: -[PROBattleAI getCurrentMonsterPartyIndex]
// PORT-AUTO
int PROBattleAI::getCurrentMonsterPartyIndex()
{
    return _monsterPartyIndex;
}

// PORT: -[PROBattleAI itemsWithPriceBelow:from:]  @ 0x0010f6e0
ax::ValueVector PROBattleAI::itemsWithPriceBelowFrom(int below0, const ax::ValueVector& from1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI getBattleLoot]  @ 0x0010f830
ax::ValueVector PROBattleAI::getBattleLoot()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleAI getParty]  @ 0x0010fd64
std::vector<ax::ValueMap*> PROBattleAI::getParty()
{
    TODO_PORT();
    return {};
}

}  // namespace mm
