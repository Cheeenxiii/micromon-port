#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryBuyDialog : public ax::Node
{
public:
    HatcheryBuyDialog()           = default;
    ~HatcheryBuyDialog() override = default;

    bool initWithDataAndCurrency(const ax::ValueMap& data0,
                                 int currency1);  // -[HatcheryBuyDialog initWithData:andCurrency:]
    void loadBackground();                        // -[HatcheryBuyDialog loadBackground]
    void loadLabels();                            // -[HatcheryBuyDialog loadLabels]
    void loadMenu();                              // -[HatcheryBuyDialog loadMenu]
    int getCurrentPrice();                        // -[HatcheryBuyDialog getCurrentPrice]
    void buttonPressed(ax::Node* pressed0);       // -[HatcheryBuyDialog buttonPressed:]
    void buyButtonPressed();                      // -[HatcheryBuyDialog buyButtonPressed]
    void cancelButtonPressed();                   // -[HatcheryBuyDialog cancelButtonPressed]

protected:
    int _currency{};                     // 0xe8
    ax::ValueMap _data{};                // 0xec
    ax::Sprite* _background{nullptr};    // 0xf0
    ax::Label* _quantityLabel{nullptr};  // 0xf4
    ax::Label* _priceLabel{nullptr};     // 0xf8
    int _quantity{};                     // 0xfc
};
}  // namespace mm
