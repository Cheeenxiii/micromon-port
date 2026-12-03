#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleSkillSelector : public ax::Node
{
public:
    PROBattleSkillSelector()           = default;
    ~PROBattleSkillSelector() override = default;

    bool init() override;     // -[PROBattleSkillSelector init]
    void onEnter() override;  // -[PROBattleSkillSelector onEnter]
    void loadBackground();    // -[PROBattleSkillSelector loadBackground]
    void loadSkillsMenu();    // -[PROBattleSkillSelector loadSkillsMenu]
    void loadStaminaLabel();  // -[PROBattleSkillSelector loadStaminaLabel]
    ax::MenuItemImage* skillSlotForSkillName(
        const std::string& name0);                 // -[PROBattleSkillSelector skillSlotForSkillName:]
    void skillSlotChosen(ax::Object* chosen0);     // -[PROBattleSkillSelector skillSlotChosen:]
    void loadBackMenu();                           // -[PROBattleSkillSelector loadBackMenu]
    void backButtonPressed(ax::Object* pressed0);  // -[PROBattleSkillSelector backButtonPressed:]
    PROBattleMenu* battleMenu();                   // -[PROBattleSkillSelector battleMenu]
    PROBattleScene* battleScene();                 // -[PROBattleSkillSelector battleScene]
    ax::ValueVector backMonsterSkills();           // -[PROBattleSkillSelector backMonsterSkills]
    ax::Menu* getMenu();                           // -[PROBattleSkillSelector getMenu]

protected:
    ax::Sprite* _background{nullptr};  // 0xe8
    ax::Menu* _skillsMenu{nullptr};    // 0xec
};
}  // namespace mm
