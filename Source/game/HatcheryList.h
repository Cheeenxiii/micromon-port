#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryList : public ax::Layer
{
public:
    HatcheryList()           = default;
    ~HatcheryList() override = default;

    bool initWithMode(const std::string& mode0);                  // -[HatcheryList initWithMode:]
    void loadDialog();                                            // -[HatcheryList loadDialog]
    void denTryToSwap();                                          // -[HatcheryList denTryToSwap]
    void denTryToRetrieve();                                      // -[HatcheryList denTryToRetrieve]
    void fix();                                                   // -[HatcheryList fix]
    void denTryToRelease();                                       // -[HatcheryList denTryToRelease]
    void denReleaseMicromon();                                    // -[HatcheryList denReleaseMicromon]
    void denDepositMicromonAtIndexFromParty(int party0);          // -[HatcheryList denDepositMicromonAtIndexFromParty:]
    void denFinishedRetrieveSwitch();                             // -[HatcheryList denFinishedRetrieveSwitch]
    void denCancelMicromonDeposit();                              // -[HatcheryList denCancelMicromonDeposit]
    void denCancelMicromonRetrieveSwitch();                       // -[HatcheryList denCancelMicromonRetrieveSwitch]
    void hatcheryTryToHatch();                                    // -[HatcheryList hatcheryTryToHatch]
    void shopTryToDisplayBuyDialog(const ax::ValueMap& dialog0);  // -[HatcheryList shopTryToDisplayBuyDialog:]
    void closeBuyDialog();                                        // -[HatcheryList closeBuyDialog]
    void shopEggsBought();                                        // -[HatcheryList shopEggsBought]
    void acceptHatchEgg();                                        // -[HatcheryList acceptHatchEgg]
    void cancelSwap();                                            // -[HatcheryList cancelSwap]
    void loadMenu();                                              // -[HatcheryList loadMenu]
    void loadScroller();                                          // -[HatcheryList loadScroller]
    void loadMicromonInfo();                                      // -[HatcheryList loadMicromonInfo]
    void loadMLinkerForMicromonRetrieveSwitch();  // -[HatcheryList loadMLinkerForMicromonRetrieveSwitch]
    void loadMLinkerForMicromonDeposit();         // -[HatcheryList loadMLinkerForMicromonDeposit]
    void loadBlackScreen();                       // -[HatcheryList loadBlackScreen]
    ax::MenuItemImage* denSlotForMonster(const ax::ValueMap& monster0);  // -[HatcheryList denSlotForMonster:]
    void buttonPressed(ax::Object* pressed0);                            // -[HatcheryList buttonPressed:]
    void refreshAfterSwap();                                             // -[HatcheryList refreshAfterSwap]
    void removeBlackScreen();                                            // -[HatcheryList removeBlackScreen]
    void attachBoxToSlotWithData(ax::Node* slot0,
                                 const ax::ValueMap& data1);  // -[HatcheryList attachBoxToSlot:withData:]
    int amountOfEmptyStorageSpace();                          // -[HatcheryList amountOfEmptyStorageSpace]
    int indexOfLastEmptyStorageSlot();                        // -[HatcheryList indexOfLastEmptyStorageSlot]
    void updateHatchingEggs();                                // -[HatcheryList updateHatchingEggs]
    std::string convertSecondsToCounterString(int seconds0);  // -[HatcheryList convertSecondsToCounterString:]
    std::string slotImagebaseNameForSlotIndex(int index0);    // -[HatcheryList slotImagebaseNameForSlotIndex:]
    void attachMiniBoxToSlotWithData(ax::Node* slot0,
                                     const ax::ValueMap& data1);  // -[HatcheryList attachMiniBoxToSlot:withData:]
    void refreshMenu();                                           // -[HatcheryList refreshMenu]
    void loadCursorAtIndex(int index0);                           // -[HatcheryList loadCursorAtIndex:]
    void upButton();                                              // -[HatcheryList upButton]
    void downButton();                                            // -[HatcheryList downButton]
    void fixCursorPosition();                                     // -[HatcheryList fixCursorPosition]
    int numberOfScrollerSteps();                                  // -[HatcheryList numberOfScrollerSteps]
    Hatchery* hatcheryScene();                                    // -[HatcheryList hatcheryScene]
    int denStoredMicromon();                                      // -[HatcheryList denStoredMicromon]
    ax::Menu* menu() const { return _menu; }                      // PORT: -[HatcheryList menu] (generated)
    void setMenu(ax::Menu* v) { _menu = v; }                      // PORT: -[HatcheryList setMenu:] (generated)
    PROVerticalScroller* scroller() const { return _scroller; }   // PORT: -[HatcheryList scroller] (generated)
    void setScroller(PROVerticalScroller* v) { _scroller = v; }   // PORT: -[HatcheryList setScroller:] (generated)
    MLinkerPartyInfo* infoDialog() const { return _infoDialog; }  // PORT: -[HatcheryList infoDialog] (generated)
    void setInfoDialog(MLinkerPartyInfo* v) { _infoDialog = v; }  // PORT: -[HatcheryList setInfoDialog:] (generated)
    bool denSwapping() const { return _denSwapping; }             // PORT: -[HatcheryList denSwapping] (generated)
    void setDenSwapping(bool v) { _denSwapping = v; }             // PORT: -[HatcheryList setDenSwapping:] (generated)
    HatcheryBuyDialog* buyDialog() const { return _buyDialog; }   // PORT: -[HatcheryList buyDialog] (generated)
    void setBuyDialog(HatcheryBuyDialog* v) { _buyDialog = v; }   // PORT: -[HatcheryList setBuyDialog:] (generated)
    ax::Sprite* dialog() const { return _dialog; }                // PORT: -[HatcheryList dialog] (generated)
    void setDialog(ax::Sprite* v) { _dialog = v; }                // PORT: -[HatcheryList setDialog:] (generated)

protected:
    int _elements{};                          // 0xec
    int _selectedIndex{};                     // 0xf0
    std::string _mode{};                      // 0xf4
    ax::Menu* _menu{nullptr};                 // 0xf8
    PROVerticalScroller* _scroller{nullptr};  // 0xfc
    ax::Sprite* _cursor{nullptr};             // 0x100
    MLinkerPartyInfo* _infoDialog{nullptr};   // 0x104
    bool _denSwapping{};                      // 0x108
    ax::Sprite* _swapSprite{nullptr};         // 0x10c
    MLinker* _mLinker{nullptr};               // 0x110
    ax::Sprite* _blackScreen{nullptr};        // 0x114
    ax::ValueVector _eggItems{};              // 0x118
    HatcheryBuyDialog* _buyDialog{nullptr};   // 0x11c
    ax::Sprite* _dialog{nullptr};             // 0x120
    int _lastScrollerIndex{};                 // 0x124
    bool _usingIPad{};                        // 0x128
};
}  // namespace mm
