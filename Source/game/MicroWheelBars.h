#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelBars : public ax::Layer
{
public:
    MicroWheelBars()           = default;
    ~MicroWheelBars() override = default;

    bool init() override;                          // -[MicroWheelBars init]
    void loadBars();                               // -[MicroWheelBars loadBars]
    void loadMenu();                               // -[MicroWheelBars loadMenu]
    void instant();                                // -[MicroWheelBars instant]
    void loadCloseButton();                        // -[MicroWheelBars loadCloseButton]
    void loadDiamonds();                           // -[MicroWheelBars loadDiamonds]
    void loadSilverEggs();                         // -[MicroWheelBars loadSilverEggs]
    void loadGoldenEgg();                          // -[MicroWheelBars loadGoldenEgg]
    void loadBottomLabel();                        // -[MicroWheelBars loadBottomLabel]
    void closeButtonPressed();                     // -[MicroWheelBars closeButtonPressed]
    void buyDiamondsButtonPressed();               // -[MicroWheelBars buyDiamondsButtonPressed]
    void buyGoldButtonPressed();                   // -[MicroWheelBars buyGoldButtonPressed]
    void buySilverEggsButtonPressed();             // -[MicroWheelBars buySilverEggsButtonPressed]
    void buyGoldenEggsButtonPressed();             // -[MicroWheelBars buyGoldenEggsButtonPressed]
    void setBottomText(const std::string& text0);  // -[MicroWheelBars setBottomText:]
    void updateData();                             // -[MicroWheelBars updateData]
    void updateDisplay();                          // -[MicroWheelBars updateDisplay]
    void disable();                                // -[MicroWheelBars disable]
    void enable();                                 // -[MicroWheelBars enable]
    ax::MenuItemImage* getCloseButton();           // -[MicroWheelBars getCloseButton]

protected:
    ax::Sprite* _bars{nullptr};                        // 0xec
    ax::Menu* _menu{nullptr};                          // 0xf0
    ax::MenuItemImage* _closeButton{nullptr};          // 0xf4
    ax::MenuItemImage* _buyDiamondsButton{nullptr};    // 0xf8
    ax::MenuItemImage* _buySilverEggsButton{nullptr};  // 0xfc
    ax::MenuItemImage* _buyGoldenEggsButton{nullptr};  // 0x100
    ax::Label* _diamondsLabel{nullptr};                // 0x104
    ax::Label* _silverEggsLabel{nullptr};              // 0x108
    ax::Label* _goldenEggsLabel{nullptr};              // 0x10c
    ax::Label* _bottomLabel{nullptr};                  // 0x110
    bool _usingIPad{};                                 // 0x114
    int _displayingDiamonds{};                         // 0x118
    int _decidedChange{};                              // 0x11c
};
}  // namespace mm
