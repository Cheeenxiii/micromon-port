#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleMenu : public ax::Node
{
public:
    PROBattleMenu()           = default;
    ~PROBattleMenu() override = default;

    bool init() override;                                      // -[PROBattleMenu init]
    void updateSkillButtonPress();                             // -[PROBattleMenu updateSkillButtonPress]
    void disableAllButtonsExceptFor(const std::string& for0);  // -[PROBattleMenu disableAllButtonsExceptFor:]
    void loadPrimaryMenu();                                    // -[PROBattleMenu loadPrimaryMenu]
    void loadPartySelectorWithMode(const std::string& mode0);  // -[PROBattleMenu loadPartySelectorWithMode:]
    void loadItemSelector();                                   // -[PROBattleMenu loadItemSelector]
    void loadSkillsMenuWithSkillsAndPassive(
        const ax::ValueVector& skills0,
        const std::string& passive1);                 // -[PROBattleMenu loadSkillsMenuWithSkills:andPassive:]
    void primaryButtonPressed(ax::Object* pressed0);  // -[PROBattleMenu primaryButtonPressed:]
    void partyButtonPressed(ax::Object* pressed0);    // -[PROBattleMenu partyButtonPressed:]
    void showPrimaryMenu();                           // -[PROBattleMenu showPrimaryMenu]
    void hidePrimaryMenu();                           // -[PROBattleMenu hidePrimaryMenu]
    void modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1);  // -[PROBattleMenu modifyMenu:withEnabledValue:]
    void runFailed();                                               // -[PROBattleMenu runFailed]
    void glowOnButton(ax::Node* button0);                           // -[PROBattleMenu glowOnButton:]
    void removeButtonGlow();                                        // -[PROBattleMenu removeButtonGlow]
    void showBlackScreen();                                         // -[PROBattleMenu showBlackScreen]
    void hideBlackScreen();                                         // -[PROBattleMenu hideBlackScreen]
    void skillSlotChosen(ax::Object* chosen0);                      // -[PROBattleMenu skillSlotChosen:]
    void skillChosen(const std::string& chosen0);                   // -[PROBattleMenu skillChosen:]
    void monsterChosen(int chosen0);                                // -[PROBattleMenu monsterChosen:]
    void monsterChosenForRevival(int revival0);                     // -[PROBattleMenu monsterChosenForRevival:]
    void monsterChosenForItem(int item0);                           // -[PROBattleMenu monsterChosenForItem:]
    void itemChosen(const std::string& chosen0);                    // -[PROBattleMenu itemChosen:]
    void partySelectorBackButtonPressed();                          // -[PROBattleMenu partySelectorBackButtonPressed]
    void itemSelectorBackButtonPressed();                           // -[PROBattleMenu itemSelectorBackButtonPressed]
    void removeSender(ax::Node* sender0);                           // -[PROBattleMenu removeSender:]
    PROBattleScene* battleScene();                                  // -[PROBattleMenu battleScene]
    void closePartySelector();                                      // -[PROBattleMenu closePartySelector]
    void closeItemSelector();                                       // -[PROBattleMenu closeItemSelector]
    ax::Menu* getPrimaryMenu();                                     // -[PROBattleMenu getPrimaryMenu]
    ax::Menu* getSkillsMenu();                                      // -[PROBattleMenu getSkillsMenu]
    PROBattlePartySelector* getPartySelector();                     // -[PROBattleMenu getPartySelector]
    PROBattleItemSelector* getItemSelector();                       // -[PROBattleMenu getItemSelector]
    bool menuActive() const { return _menuActive; }                 // PORT: -[PROBattleMenu menuActive] (generated)
    void setMenuActive(bool v) { _menuActive = v; }                 // PORT: -[PROBattleMenu setMenuActive:] (generated)

protected:
    ax::Menu* _skillsMenu{nullptr};                   // 0xe8
    ax::Menu* _primaryMenu{nullptr};                  // 0xec
    ax::Sprite* _blackScreen{nullptr};                // 0xf0
    ax::Sprite* _skillsPanel{nullptr};                // 0xf4
    ax::Sprite* _primaryPanel{nullptr};               // 0xf8
    PROBattlePartySelector* _partySelector{nullptr};  // 0xfc
    PROBattleItemSelector* _itemSelector{nullptr};    // 0x100
    ax::MenuItemImage* _itemsButton{nullptr};         // 0x104
    ax::MenuItemImage* _runButton{nullptr};           // 0x108
    ax::MenuItemImage* _partyButton{nullptr};         // 0x10c
    ax::ValueVector _activeSkills{};                  // 0x110
    ax::Sprite* _glow{nullptr};                       // 0x114
    bool _menuActive{};                               // 0x118
    bool _usingIPad{};                                // 0x119
};
}  // namespace mm
