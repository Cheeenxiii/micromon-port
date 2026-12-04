#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerParty : public ax::Layer
{
public:
    MLinkerParty() = default;
    ~MLinkerParty() override;

    // Modes: "MLinker" (the pause menu's party screen), "item" (choose a monster to use a backpack item
    // on), "deposit" and "retrieveswitch" (the hatchery's deposit and switch choosers).
    bool initWithModeAndItem(const std::string& mode0,
                             const std::string& item1);  // -[MLinkerParty initWithMode:andItem:]
    void onEnter() override;                             // -[MLinkerParty onEnter]
    void loadHandCursorForSlotIndex(int index0);         // -[MLinkerParty loadHandCursorForSlotIndex:]
    void loadBackground();                               // -[MLinkerParty loadBackground]
    void loadDialog();                                   // -[MLinkerParty loadDialog]
    void loadMenu();                                     // -[MLinkerParty loadMenu]
    void loadSlots();                                    // -[MLinkerParty loadSlots]
    void loadRetrieveSwitchDialog();                     // -[MLinkerParty loadRetrieveSwitchDialog]
    void populateSlotWithMicromonData(ax::MenuItem* slot0,
                                      const ax::ValueMap& data1);  // -[MLinkerParty populateSlot:WithMicromonData:]
    void slotPressed(ax::Object* pressed0);                        // -[MLinkerParty slotPressed:]
    void finishRetrieveSwitch();                                   // -[MLinkerParty finishRetrieveSwitch]
    void automaticallyRemoveRetrieveSwitchPrompt();  // -[MLinkerParty automaticallyRemoveRetrieveSwitchPrompt]
    void triggerInfo();                              // -[MLinkerParty triggerInfo]
    void triggerSwap();                              // -[MLinkerParty triggerSwap]
    void triggerSkills();                            // -[MLinkerParty triggerSkills]
    void triggerRelease();                           // -[MLinkerParty triggerRelease]
    void triggerBack();                              // -[MLinkerParty triggerBack]
    // The monsters are the party entries of the save data themselves (shared by reference).
    void loadPartyInfoWithData(ax::ValueMap& data0);     // -[MLinkerParty loadPartyInfoWithData:]
    void loadPartySkillsWitthData(ax::ValueMap& data0);  // -[MLinkerParty loadPartySkillsWitthData:]
    void processItem();                                  // -[MLinkerParty processItem]
    bool itemIsForWholeParty();                          // -[MLinkerParty itemIsForWholeParty]
    void loadMessageWithText(const std::string& text0);  // -[MLinkerParty loadMessageWithText:]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);                // -[MLinkerParty ccTouchesEnded:withEvent:]
    void modifyMenuWithEnabledValue(ax::Node* menu0, bool value1);  // -[MLinkerParty modifyMenu:withEnabledValue:]
    void loadConfirmationDialogWithTextAndYesAndNoAndItemName(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2,
        const std::string& name3);       // -[MLinkerParty loadConfirmationDialogWithText:andYes:andNo:andItemName:]
    void applyItemOnSelectedMonster();   // -[MLinkerParty applyItemOnSelectedMonster]
    void applyItemOnWholeParty();        // -[MLinkerParty applyItemOnWholeParty]
    void closeConfirmationDialog();      // -[MLinkerParty closeConfirmationDialog]
    void cancelUsageOfPartyWideItem();   // -[MLinkerParty cancelUsageOfPartyWideItem]
    void updateSlotBars();               // -[MLinkerParty updateSlotBars]
    void displayDelayedMessage();        // -[MLinkerParty displayDelayedMessage]
    void killSprite(ax::Node* sprite0);  // -[MLinkerParty killSprite:]
    void showReleaseConfirmationDialog(const std::string& dialog0);  // -[MLinkerParty showReleaseConfirmationDialog:]
    void yesRelease();                                               // -[MLinkerParty yesRelease]
    void noRelease();                                                // -[MLinkerParty noRelease]
    void showHandCursorOnAllSlots();                                 // -[MLinkerParty showHandCursorOnAllSlots]

protected:
    // A burst of coloured sparks over a slot, shown when an item is used on its monster.
    void spawnItemParticles(ax::Node* target, const ax::Color3B& color);
    ShoppingBars* linkerBars();
    void setLinkerComment(const std::string& text);

    std::string _mode{};                         // 0xec
    std::string _item{};                         // 0xf0
    ax::Sprite* _dialog{nullptr};                // 0xf4
    ax::Sprite* _message{nullptr};               // 0xf8
    ax::Menu* _menu{nullptr};                    // 0xfc
    ax::Menu* _slotsMenu{nullptr};               // 0x100
    ax::MenuItemImage* _infoButton{nullptr};     // 0x104
    ax::MenuItemImage* _swapButton{nullptr};     // 0x108
    ax::MenuItemImage* _skillsButton{nullptr};   // 0x10c
    ax::MenuItemImage* _releaseButton{nullptr};  // 0x110
    ax::MenuItemImage* _backButton{nullptr};     // 0x114
    MLinkerPartyInfo* _infoDialog{nullptr};      // 0x118
    MLinkerPartySkills* _skillsDialog{nullptr};  // 0x11c
    int _selectedIndex{};                        // 0x120
    bool _swapMode{};                            // 0x124
    bool _swapping{};                            // 0x125
    bool _waitingForItemTargetSelection{};       // 0x126
    bool _stopEverything{};                      // 0x127
    ax::Sprite* _confirmationDialog{nullptr};    // 0x128
    std::function<void()> _yesSelector{};        // 0x12c
    std::function<void()> _noSelector{};         // 0x130
    std::string _tempMessageText{};              // 0x134
    ax::Sprite* _handCursor{nullptr};            // 0x138
    bool _usingIPad{};                           // 0x13c
    ax::Sprite* _retrieveSwitchDialog{nullptr};  // 0x140
    bool _retrieveSwitchMode{};                  // 0x144
    bool _enteredOnce{};                         // 0x145
};
}  // namespace mm
