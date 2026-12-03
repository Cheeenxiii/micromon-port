#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CurrencyView : public ax::Layer
{
public:
    CurrencyView()           = default;
    ~CurrencyView() override = default;

    bool init() override;             // -[CurrencyView init]
    void onEnter() override;          // -[CurrencyView onEnter]
    void loadMenu();                  // -[CurrencyView loadMenu]
    void loadEggsIndicator();         // -[CurrencyView loadEggsIndicator]
    void updateCurrencyLabels();      // -[CurrencyView updateCurrencyLabels]
    void disable();                   // -[CurrencyView disable]
    void hideEverythingButNumbers();  // -[CurrencyView hideEverythingButNumbers]
    void showEverything();            // -[CurrencyView showEverything]
    void enable();                    // -[CurrencyView enable]
    void goldButtonPressed();         // -[CurrencyView goldButtonPressed]
    void diamondsButtonPressed();     // -[CurrencyView diamondsButtonPressed]
    void shopButtonPressed();         // -[CurrencyView shopButtonPressed]
    void wheelButtonPressed();        // -[CurrencyView wheelButtonPressed]
    void onlineButtonPressed();       // -[CurrencyView onlineButtonPressed]

protected:
    ax::Menu* _menu{nullptr};                   // 0xec
    ax::Label* _basicCurrencyLabel{nullptr};    // 0xf0
    ax::Label* _specialCurrencyLabel{nullptr};  // 0xf4
    int _displayingDiamonds{};                  // 0xf8
    ax::Sprite* _eggsIndicatorSprite{nullptr};  // 0xfc
    ax::Label* _eggsIndicatorLabel{nullptr};    // 0x100
    int _displayedTotalEggs{};                  // 0x104
    bool _pressAble{};                          // 0x108
};
}  // namespace mm
