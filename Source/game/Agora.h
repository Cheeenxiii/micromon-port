#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Agora : public ax::Layer
{
public:
    Agora()           = default;
    ~Agora() override = default;

    bool init() override;                                         // -[Agora init]
    void updateTrainerTimers();                                   // -[Agora updateTrainerTimers]
    void onEnter() override;                                      // -[Agora onEnter]
    void onExit() override;                                       // -[Agora onExit]
    void loadBackground();                                        // -[Agora loadBackground]
    void loadBackIcons();                                         // -[Agora loadBackIcons]
    void repositionScrollingTexture();                            // -[Agora repositionScrollingTexture]
    void loadCurrencyView();                                      // -[Agora loadCurrencyView]
    void loadMainMenu();                                          // -[Agora loadMainMenu]
    void loadBackMenu();                                          // -[Agora loadBackMenu]
    void loadItemViewerWithMode(const std::string& mode0);        // -[Agora loadItemViewerWithMode:]
    void loadDescriptionLabelWithText(const std::string& text0);  // -[Agora loadDescriptionLabelWithText:]
    void loadBars();                                              // -[Agora loadBars]
    void mainMenuButtonPressed(ax::Object* pressed0);             // -[Agora mainMenuButtonPressed:]
    void backButtonPressed();                                     // -[Agora backButtonPressed]
    void updateCurrency();                                        // -[Agora updateCurrency]
    void showMessageDialogWithText(const std::string& text0);     // -[Agora showMessageDialogWithText:]
    void removeMessageDialog();                                   // -[Agora removeMessageDialog]
    void closeItemViewer();                                       // -[Agora closeItemViewer]
    ax::MenuItem* getBackButton();                                // -[Agora getBackButton]
    ax::MenuItemImage* getBuyButton();                            // -[Agora getBuyButton]
    ax::MenuItemImage* getSellButton();                           // -[Agora getSellButton]
    HatcheryCurrencyView* getCurrencyView();                      // -[Agora getCurrencyView]
    void barsCloseButtonPressed();                                // -[Agora barsCloseButtonPressed]
    void barsWantToBuyDiamonds();                                 // -[Agora barsWantToBuyDiamonds]
    void barsWantToBuyGold();                                     // -[Agora barsWantToBuyGold]
    ShoppingBars* getBars();                                      // -[Agora getBars]
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);  // -[Agora loadPromptWithText:andYesSelector:andNoSelector:]
    void yesBuyMoreGold();           // -[Agora yesBuyMoreGold]
    void noBuyMoreGold();            // -[Agora noBuyMoreGold]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[Agora ccTouchesEnded:withEvent:]
    static ax::Scene* scene();                                    // +[Agora scene]

protected:
    ax::Sprite* _background{nullptr};              // 0xec
    ax::Sprite* _scrollingTexture{nullptr};        // 0xf0
    HatcheryCurrencyView* _currencyView{nullptr};  // 0xf4
    ax::Menu* _mainMenu{nullptr};                  // 0xf8
    ax::Menu* _backMenu{nullptr};                  // 0xfc
    AgoraItemViewer* _itemViewer{nullptr};         // 0x100
    ax::Sprite* _messageDialog{nullptr};           // 0x104
    ax::Label* _descriptionLabel{nullptr};         // 0x108
    ax::MenuItemImage* _buyButton{nullptr};        // 0x10c
    ax::MenuItemImage* _sellButton{nullptr};       // 0x110
    ShoppingBars* _bars{nullptr};                  // 0x114
    MicroWheelPrompt* _prompt{nullptr};            // 0x118
    bool _usingIPad{};                             // 0x11c
};
}  // namespace mm
