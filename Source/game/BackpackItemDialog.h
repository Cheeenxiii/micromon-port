#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class BackpackItemDialog : public ax::Layer
{
public:
    BackpackItemDialog()           = default;
    ~BackpackItemDialog() override = default;

    bool initWithItem(const ax::ValueVector& item0);                  // -[BackpackItemDialog initWithItem:]
    void determineUsability();                                        // -[BackpackItemDialog determineUsability]
    void determineDiscardbility();                                    // -[BackpackItemDialog determineDiscardbility]
    void loadDialog();                                                // -[BackpackItemDialog loadDialog]
    void loadItemIcon();                                              // -[BackpackItemDialog loadItemIcon]
    void loadItemName();                                              // -[BackpackItemDialog loadItemName]
    void loadItemDescription();                                       // -[BackpackItemDialog loadItemDescription]
    void setPaddingForLabelTo(const std::string& label0, float to1);  // -[BackpackItemDialog setPaddingForLabel:to:]
    void loadItemQuantity();                                          // -[BackpackItemDialog loadItemQuantity]
    void loadActionButtons();                                         // -[BackpackItemDialog loadActionButtons]
    void loadUseButton();                                             // -[BackpackItemDialog loadUseButton]
    void loadDiscardButton();                                         // -[BackpackItemDialog loadDiscardButton]
    void loadBackButton();                                            // -[BackpackItemDialog loadBackButton]
    void useItem();                                                   // -[BackpackItemDialog useItem]
    void discardItem();                                               // -[BackpackItemDialog discardItem]
    void goBack();                                                    // -[BackpackItemDialog goBack]
    void discardDialogCancel();                                       // -[BackpackItemDialog discardDialogCancel]
    void discardDialogDiscarded();                                    // -[BackpackItemDialog discardDialogDiscarded]
    void partyDialogUsed();                                           // -[BackpackItemDialog partyDialogUsed]
    void partyDialogCancel();                                         // -[BackpackItemDialog partyDialogCancel]
    ax::Object* backpackScene();                                      // -[BackpackItemDialog backpackScene]
    bool canItemBeUsedOnParty();                                      // -[BackpackItemDialog canItemBeUsedOnParty]
    void openPartyDialog();                                           // -[BackpackItemDialog openPartyDialog]
    void loadPartyViewerWithMode(const std::string& mode0);           // -[BackpackItemDialog loadPartyViewerWithMode:]
    void loadMessageWithText(const std::string& text0);               // -[BackpackItemDialog loadMessageWithText:]
    void returningFromPartyScreen();                                  // -[BackpackItemDialog returningFromPartyScreen]
    void preInterpretItemNamed(ax::Object* named0);                   // -[BackpackItemDialog preInterpretItemNamed:]
    void interpretItemNamedOnMonsters(
        ax::Object* named0,
        const ax::ValueVector& monsters1);  // -[BackpackItemDialog interpretItemNamed:onMonsters:]
    void interpretItemOnMonsterDataCalled(
        const ax::ValueMap& data0,
        ax::Object* called1);                          // -[BackpackItemDialog interpretItemOnMonsterData:called:]
    bool isRevivalItem(const ax::ValueVector& item0);  // -[BackpackItemDialog isRevivalItem:]
    bool isHealingItem(const ax::ValueVector& item0);  // -[BackpackItemDialog isHealingItem:]
    bool isStaminaItem(const ax::ValueVector& item0);  // -[BackpackItemDialog isStaminaItem:]
    bool isHealingStaminaItem(const ax::ValueVector& item0);  // -[BackpackItemDialog isHealingStaminaItem:]
    void messageDismissed();                                  // -[BackpackItemDialog messageDismissed]
    void monsterChosenForItemUsage(ax::Object* usage0);       // -[BackpackItemDialog monsterChosenForItemUsage:]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[BackpackItemDialog ccTouchesEnded:withEvent:]

protected:
    std::string _item{};                                 // 0xec
    ax::Sprite* _dialog{nullptr};                        // 0xf0
    ax::Menu* _menu{nullptr};                            // 0xf4
    BackpackItemDiscardDialog* _discardDialog{nullptr};  // 0xf8
    MLinker* _mLinker{nullptr};                          // 0xfc
    bool _canUse{};                                      // 0x100
    bool _canDiscard{};                                  // 0x101
    bool _noOneNeedsThisItemMessage{};                   // 0x102
    ax::Sprite* _message{nullptr};                       // 0x104
    bool _usingIPad{};                                   // 0x108
};
}  // namespace mm
