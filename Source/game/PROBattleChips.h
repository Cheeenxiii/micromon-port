#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleChips : public ax::Layer
{
public:
    PROBattleChips()           = default;
    ~PROBattleChips() override = default;

    bool initWithChanceForAAndChanceForBAndCategory(
        float a0,
        float b1,
        const std::string& category2);                // -[PROBattleChips initWithChanceForA:andChanceForB:andCategory:]
    void onEnter() override;                          // -[PROBattleChips onEnter]
    void loadBackground();                            // -[PROBattleChips loadBackground]
    void loadSlots();                                 // -[PROBattleChips loadSlots]
    void loadCurrencies();                            // -[PROBattleChips loadCurrencies]
    void loadBackButton();                            // -[PROBattleChips loadBackButton]
    void loadChances();                               // -[PROBattleChips loadChances]
    void slotPressed(ax::Object* pressed0);           // -[PROBattleChips slotPressed:]
    void useChipButtonPressed(ax::Object* pressed0);  // -[PROBattleChips useChipButtonPressed:]
    void getChipButtonPressed(ax::Object* pressed0);  // -[PROBattleChips getChipButtonPressed:]
    void backButtonPressed();                         // -[PROBattleChips backButtonPressed]
    void showNotEnoughGoldDialog();                   // -[PROBattleChips showNotEnoughGoldDialog]
    void dismissNotEnoughGoldDialog();                // -[PROBattleChips dismissNotEnoughGoldDialog]
    void showNotEnoughDiamondsDialog();               // -[PROBattleChips showNotEnoughDiamondsDialog]
    void yesGetMoreDiamonds();                        // -[PROBattleChips yesGetMoreDiamonds]
    void noGetMoreDiamonds();                         // -[PROBattleChips noGetMoreDiamonds]
    void dismissNotEnoughDiamondsDialog();            // -[PROBattleChips dismissNotEnoughDiamondsDialog]
    PROBattleScene* battleScene();                    // -[PROBattleChips battleScene]
    void showErrorSprite();                           // -[PROBattleChips showErrorSprite]
    void killErrorSprite();                           // -[PROBattleChips killErrorSprite]
    void randomizeChanceLabels();                     // -[PROBattleChips randomizeChanceLabels]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PROBattleChips ccTouchesEnded:withEvent:]

protected:
    float _basic_chance{};                           // 0xec
    ax::ValueVector _chances{};                      // 0xf0
    ax::MenuItemImage* _cancelButton{nullptr};       // 0xf4
    PROBattleChipsCurrencies* _currencies{nullptr};  // 0xf8
    ax::Sprite* _notEnoughGoldDialog{nullptr};       // 0xfc
    ax::Sprite* _notEnoughDiamondsDialog{nullptr};   // 0x100
    bool _loadedOnce{};                              // 0x104
    ax::Sprite* _errorSprite{nullptr};               // 0x108
    ax::Menu* _menu{nullptr};                        // 0x10c
    ax::Menu* _backMenu{nullptr};                    // 0x110
    ax::Vector<ax::Label*> _chanceLabels;            // 0x114
    float _timeCalculated{};                         // 0x118
    bool _usingIPad{};                               // 0x11c
    std::string _category{};                         // 0x120
    ax::Menu* _slotsMenu{nullptr};                   // 0x124
};
}  // namespace mm
