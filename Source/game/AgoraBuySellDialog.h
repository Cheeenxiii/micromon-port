#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AgoraBuySellDialog : public ax::Node
{
public:
    AgoraBuySellDialog()           = default;
    ~AgoraBuySellDialog() override = default;

    bool initWithDataAndCurrencyAndMode(
        const ax::ValueMap& data0,
        int currency1,
        const std::string& mode2);             // -[AgoraBuySellDialog initWithData:andCurrency:andMode:]
    void onEnter() override;                   // -[AgoraBuySellDialog onEnter]
    void loadBackground();                     // -[AgoraBuySellDialog loadBackground]
    void loadLabels();                         // -[AgoraBuySellDialog loadLabels]
    void loadMenu();                           // -[AgoraBuySellDialog loadMenu]
    int getCurrentPrice();                     // -[AgoraBuySellDialog getCurrentPrice]
    void buttonPressed(ax::Object* pressed0);  // -[AgoraBuySellDialog buttonPressed:]
    void buyButtonPressed();                   // -[AgoraBuySellDialog buyButtonPressed]
    void cancelButtonPressed();                // -[AgoraBuySellDialog cancelButtonPressed]

protected:
    int _currency{};                     // 0xe8
    ax::ValueMap _data{};                // 0xec
    ax::Sprite* _background{nullptr};    // 0xf0
    ax::Label* _quantityLabel{nullptr};  // 0xf4
    ax::Label* _priceLabel{nullptr};     // 0xf8
    int _quantity{};                     // 0xfc
    std::string _mode{};                 // 0x100
    ax::Menu* _menu{nullptr};            // 0x104
    bool _usingIPad{};                   // 0x108
};
}  // namespace mm
