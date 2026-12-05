#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class FastTravel : public ax::Layer
{
public:
    FastTravel()           = default;
    ~FastTravel() override = default;

    bool init() override;                      // -[FastTravel init]
    void loadBackground();                     // -[FastTravel loadBackground]
    void loadBackgroundIcons();                // -[FastTravel loadBackgroundIcons]
    void loadBars();                           // -[FastTravel loadBars]
    void loadMenu();                           // -[FastTravel loadMenu]
    void buttonPressed(ax::Object* pressed0);  // -[FastTravel buttonPressed:]
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);     // -[FastTravel loadPromptWithText:andYesSelector:andNoSelector:]
    void yesTravel();                   // -[FastTravel yesTravel]
    void noTravel();                    // -[FastTravel noTravel]
    void yesBuyCoins();                 // -[FastTravel yesBuyCoins]
    void noBuyCoins();                  // -[FastTravel noBuyCoins]
    void repositionScrollingTexture();  // -[FastTravel repositionScrollingTexture]
    void barsWantToBuyDiamonds();       // -[FastTravel barsWantToBuyDiamonds]
    void barsWantToBuyGold();           // -[FastTravel barsWantToBuyGold]
    void barsCloseButtonPressed();      // -[FastTravel barsCloseButtonPressed]
    static ax::Scene* scene();          // +[FastTravel scene]

protected:
    ax::Sprite* _background{nullptr};        // 0xec
    ax::Sprite* _scrollingTexture{nullptr};  // 0xf0
    ShoppingBars* _bars{nullptr};            // 0xf4
    ax::Menu* _menu{nullptr};                // 0xf8
    MicroWheelPrompt* _prompt{nullptr};      // 0xfc
    bool _usingIPad{};                       // 0x100
    int _price{};                            // 0x104
    int _lastIndex{};                        // 0x108
};
}  // namespace mm
