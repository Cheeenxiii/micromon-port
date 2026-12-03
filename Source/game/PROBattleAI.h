#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleAI : public ax::Object
{
public:
    PROBattleAI()           = default;
    ~PROBattleAI() override = default;

    bool initWithTypeAndBattleInformationAndScene(
        int type0,
        const ax::ValueMap& information1,
        PROBattleScene* scene2);                         // -[PROBattleAI initWithType:andBattleInformation:andScene:]
    void checkForAIType();                               // -[PROBattleAI checkForAIType]
    void checkForShinyWildMonster();                     // -[PROBattleAI checkForShinyWildMonster]
    void loadWildAI();                                   // -[PROBattleAI loadWildAI]
    void loadTrainerAI();                                // -[PROBattleAI loadTrainerAI]
    void loadEnemyData();                                // -[PROBattleAI loadEnemyData]
    void releaseLocalData();                             // -[PROBattleAI releaseLocalData]
    void summonMonster(int monster0);                    // -[PROBattleAI summonMonster:]
    void thinkNextMove();                                // -[PROBattleAI thinkNextMove]
    void executeMove(const std::string& move0);          // -[PROBattleAI executeMove:]
    ax::ValueMap& currentMicromon();                     // -[PROBattleAI currentMicromon]
    bool lowHPForMonster(const ax::ValueMap& monster0);  // -[PROBattleAI lowHPForMonster:]
    bool lowStaminaForMonster(const ax::ValueMap& monster0);                 // -[PROBattleAI lowStaminaForMonster:]
    bool trainerHasHealingItems();                                           // -[PROBattleAI trainerHasHealingItems]
    bool trainerHasStaminaItems();                                           // -[PROBattleAI trainerHasStaminaItems]
    int trainerPartyAliveMonsters();                                         // -[PROBattleAI trainerPartyAliveMonsters]
    ax::ValueVector possibleSkillsForMonster(const ax::ValueMap& monster0);  // -[PROBattleAI possibleSkillsForMonster:]
    std::string randomUsableSkillName();                                     // -[PROBattleAI randomUsableSkillName]
    std::string randomHealingItem();                                         // -[PROBattleAI randomHealingItem]
    std::string randomStaminaItem();                                         // -[PROBattleAI randomStaminaItem]
    void healParty();                                                        // -[PROBattleAI healParty]
    int partySize();                                                         // -[PROBattleAI partySize]
    int livingPartySize();                                                   // -[PROBattleAI livingPartySize]
    std::vector<int> partyMicromonWithMoreHPThanCurrentOne();  // -[PROBattleAI partyMicromonWithMoreHPThanCurrentOne]
    void currentMicromonDied();                                // -[PROBattleAI currentMicromonDied]
    int getCurrentMonsterPartyIndex();                         // -[PROBattleAI getCurrentMonsterPartyIndex]
    ax::ValueVector itemsWithPriceBelowFrom(int below0,
                                            const ax::ValueVector& from1);  // -[PROBattleAI itemsWithPriceBelow:from:]
    ax::ValueVector getBattleLoot();                                        // -[PROBattleAI getBattleLoot]
    std::vector<ax::ValueMap*> getParty();                                  // -[PROBattleAI getParty]

protected:
    int _type{};                        // 0x4
    PROBattleScene* _scene{nullptr};    // 0x8
    ax::ValueMap _battleInformation{};  // 0xc
    ax::ValueMap _localData{};          // 0x10
    int _monsterPartyIndex{};           // 0x14
    bool _PCUsedNonDamagingSkill{};     // 0x18
};
}  // namespace mm
