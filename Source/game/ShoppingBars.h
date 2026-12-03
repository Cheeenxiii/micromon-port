#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ShoppingBars : public ax::Layer
{
public:
    ShoppingBars()           = default;
    ~ShoppingBars() override = default;

    bool init() override;                          // -[ShoppingBars init]
    bool initForMLinker();                         // -[ShoppingBars initForMLinker]
    bool initForManual();                          // -[ShoppingBars initForManual]
    void onEnter() override;                       // -[ShoppingBars onEnter]
    void loadBars();                               // -[ShoppingBars loadBars]
    void hideBotBar();                             // -[ShoppingBars hideBotBar]
    void hideCloseButton();                        // -[ShoppingBars hideCloseButton]
    void loadMenu();                               // -[ShoppingBars loadMenu]
    void loadCloseButton();                        // -[ShoppingBars loadCloseButton]
    void loadDiamonds();                           // -[ShoppingBars loadDiamonds]
    void loadGold();                               // -[ShoppingBars loadGold]
    void loadBottomLabel();                        // -[ShoppingBars loadBottomLabel]
    void closeButtonPressed();                     // -[ShoppingBars closeButtonPressed]
    void buyDiamondsButtonPressed();               // -[ShoppingBars buyDiamondsButtonPressed]
    void buyGoldButtonPressed();                   // -[ShoppingBars buyGoldButtonPressed]
    void setBottomText(const std::string& text0);  // -[ShoppingBars setBottomText:]
    void updateData();                             // -[ShoppingBars updateData]
    void updateDisplayedData();                    // -[ShoppingBars updateDisplayedData]
    void disable();                                // -[ShoppingBars disable]
    void enable();                                 // -[ShoppingBars enable]

protected:
    ax::Sprite* _bars{nullptr};                      // 0xec
    ax::Menu* _menu{nullptr};                        // 0xf0
    ax::MenuItemImage* _closeButton{nullptr};        // 0xf4
    ax::MenuItemImage* _buyDiamondsButton{nullptr};  // 0xf8
    ax::MenuItemImage* _buyGoldButton{nullptr};      // 0xfc
    ax::Label* _diamondsLabel{nullptr};              // 0x100
    ax::Label* _goldLabel{nullptr};                  // 0x104
    ax::Label* _bottomLabel{nullptr};                // 0x108
    bool _mLinkerMode{};                             // 0x10c
    bool _manualMode{};                              // 0x10d
    int _displayedGold{};                            // 0x110
    int _displayedDiamonds{};                        // 0x114
    bool _usingIPad{};                               // 0x118
    int _decidedChange{};                            // 0x11c
    int _decidedChangeDiamonds{};                    // 0x120
    bool _enteredOnce{};                             // 0x124
};
}  // namespace mm
