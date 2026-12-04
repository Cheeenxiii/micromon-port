#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PremiumView : public ax::Layer
{
public:
    PremiumView()           = default;
    ~PremiumView() override = default;

    bool initWithCategoryIndexAtPage(int index0, int page1);         // -[PremiumView initWithCategoryIndex:atPage:]
    void onEnter() override;                                         // -[PremiumView onEnter]
    void onExit() override;                                          // -[PremiumView onExit]
    void loadTitle();                                                // -[PremiumView loadTitle]
    void loadMenu();                                                 // -[PremiumView loadMenu]
    void loadItemData();                                             // -[PremiumView loadItemData]
    void loadDots();                                                 // -[PremiumView loadDots]
    void loadArrowsMenu();                                           // -[PremiumView loadArrowsMenu]
    void showItemsFrom(int from0);                                   // -[PremiumView showItemsFrom:]
    void createSlotForItemIndexAt(int index0, const ax::Vec2& at1);  // -[PremiumView createSlotForItemIndex:at:]
    void slotPressed(ax::Object* pressed0);                          // -[PremiumView slotPressed:]
    void yesBuySelectedItemWithDiamonds();                           // -[PremiumView yesBuySelectedItemWithDiamonds]
    void noBuySelectedItemWithDiamonds();                            // -[PremiumView noBuySelectedItemWithDiamonds]
    void yesBuyDiamonds();                                           // -[PremiumView yesBuyDiamonds]
    void noBuyDiamonds();                                            // -[PremiumView noBuyDiamonds]
    void leftArrowPressed();                                         // -[PremiumView leftArrowPressed]
    void rightArrowPressed();                                        // -[PremiumView rightArrowPressed]
    void updateArrowAvailability();                                  // -[PremiumView updateArrowAvailability]
    void updateDots();                                               // -[PremiumView updateDots]
    std::string categoryName();                                      // -[PremiumView categoryName]
    PremiumShop* scene();                                            // -[PremiumView scene]
    // The original is given two selectors; here the caller passes what the Yes and No buttons do.
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);  // -[PremiumView loadPromptWithText:andYesSelector:andNoSelector:]
    void disable();                  // -[PremiumView disable]
    void enable();                   // -[PremiumView enable]
    void performInappPurchaseForProductID(const std::string& id0);  // -[PremiumView performInappPurchaseForProductID:]
    void closeInappBuyer();                                         // -[PremiumView closeInappBuyer]

protected:
    int _categoryIndex{};                     // 0xec
    int _pageSize{};                          // 0xf0
    int _pageIndex{};                         // 0xf4
    int _lastSelectedItemIndex{};             // 0xf8
    ax::ValueVector _itemData{};              // 0xfc
    ax::Vector<ax::Sprite*> _dots{};          // 0x100
    ax::Menu* _menu{nullptr};                 // 0x104
    ax::Menu* _arrowsMenu{nullptr};           // 0x108
    ax::MenuItemImage* _leftArrow{nullptr};   // 0x10c
    ax::MenuItemImage* _rightArrow{nullptr};  // 0x110
    MicroWheelPrompt* _prompt{nullptr};       // 0x114
    IAPBuyer* _inappBuyer{nullptr};           // 0x118
    bool _usingIPad{};                        // 0x11c
    bool _loadedOnce{};                       // 0x11d
};
}  // namespace mm
