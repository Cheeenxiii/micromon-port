#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleStatDistribution : public ax::Node
{
public:
    PROBattleStatDistribution()           = default;
    ~PROBattleStatDistribution() override = default;

    bool init() override;                                     // -[PROBattleStatDistribution init]
    void loadWithMonsters(const ax::ValueVector& monsters0);  // -[PROBattleStatDistribution loadWithMonsters:]
    void loadBackground();                                    // -[PROBattleStatDistribution loadBackground]
    void loadLevelingMonsters();                              // -[PROBattleStatDistribution loadLevelingMonsters]
    void loadNextMonster();                                   // -[PROBattleStatDistribution loadNextMonster]
    void loadSprite();                                        // -[PROBattleStatDistribution loadSprite]
    void loadPointsLeft();                                    // -[PROBattleStatDistribution loadPointsLeft]
    void loadStatDistributionMenus();                         // -[PROBattleStatDistribution loadStatDistributionMenus]
    void loadLabels();                                        // -[PROBattleStatDistribution loadLabels]
    void loadNextButton();                                    // -[PROBattleStatDistribution loadNextButton]
    void refreshStats();                                      // -[PROBattleStatDistribution refreshStats]
    void buttonPlus(ax::Object* plus0);                       // -[PROBattleStatDistribution buttonPlus:]
    void buttonMinus(ax::Object* minus0);                     // -[PROBattleStatDistribution buttonMinus:]
    void nextButtonPressed(ax::Object* pressed0);             // -[PROBattleStatDistribution nextButtonPressed:]

protected:
    ax::ValueVector _levelingMonsters{};        // 0xe8
    PROBattleMonster* _monsterSprite{nullptr};  // 0xec
    ax::ValueMap _allocatedPoints{};            // 0xf0
    int _pointsLeft{};                          // 0xf4
    ax::Label* _hpLabel{nullptr};               // 0xf8
    ax::Label* _staminaLabel{nullptr};          // 0xfc
    ax::Label* _speedLabel{nullptr};            // 0x100
    ax::Label* _attackLabel{nullptr};           // 0x104
    ax::Label* _defLabel{nullptr};              // 0x108
    ax::Label* _pointsLabel{nullptr};           // 0x10c
    ax::Menu* _modifierMenu{nullptr};           // 0x110
    ax::MenuItemImage* _nextButton{nullptr};    // 0x114
};
}  // namespace mm
