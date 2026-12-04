#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Hatchery : public ax::Layer
{
public:
    Hatchery()           = default;
    ~Hatchery() override = default;

    bool init() override;                                     // -[Hatchery init]
    void onEnter() override;                                  // -[Hatchery onEnter]
    void loadBackground();                                    // -[Hatchery loadBackground]
    void loadBackIcons();                                     // -[Hatchery loadBackIcons]
    void repositionScrollingTexture();                        // -[Hatchery repositionScrollingTexture]
    void loadBars();                                          // -[Hatchery loadBars]
    void loadNavigation();                                    // -[Hatchery loadNavigation]
    void loadListWithMode(const std::string& mode0);          // -[Hatchery loadListWithMode:]
    void loadMainScene();                                     // -[Hatchery loadMainScene]
    void loadCurrencyView();                                  // -[Hatchery loadCurrencyView]
    void showDialogWithText(const std::string& text0);        // -[Hatchery showDialogWithText:]
    void showConfirmationDialog(const std::string& dialog0);  // -[Hatchery showConfirmationDialog:]
    void askForHatchingEggItemNamedWithTimeString(
        const std::string& named0,
        const std::string& string1);             // -[Hatchery askForHatchingEggItemNamed:withTimeString:]
    void hatchDialogYes();                       // -[Hatchery hatchDialogYes]
    void hatchDialogNo();                        // -[Hatchery hatchDialogNo]
    void confirmationButton(ax::Node* button0);  // -[Hatchery confirmationButton:]
    void removeMessageDialog();                  // -[Hatchery removeMessageDialog]
    void removeConfirmationDialog();             // -[Hatchery removeConfirmationDialog]
    void updateHatchingEggs();                   // -[Hatchery updateHatchingEggs]
    void hideUIForPartySelection();              // -[Hatchery hideUIForPartySelection]
    void recoverUIFromPartySelection();          // -[Hatchery recoverUIFromPartySelection]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);                // -[Hatchery ccTouchesEnded:withEvent:]
    void barsCloseButtonPressed();                                  // -[Hatchery barsCloseButtonPressed]
    void barsWantToBuyDiamonds();                                   // -[Hatchery barsWantToBuyDiamonds]
    void barsWantToBuyGold();                                       // -[Hatchery barsWantToBuyGold]
    HatcheryList* list() const { return _list; }                    // PORT: -[Hatchery list] (generated)
    void setList(HatcheryList* v) { _list = v; }                    // PORT: -[Hatchery setList:] (generated)
    HatcheryNavigation* navigation() const { return _navigation; }  // PORT: -[Hatchery navigation] (generated)
    void setNavigation(HatcheryNavigation* v) { _navigation = v; }  // PORT: -[Hatchery setNavigation:] (generated)
    ax::Sprite* messageDialog() const { return _messageDialog; }    // PORT: -[Hatchery messageDialog] (generated)
    void setMessageDialog(ax::Sprite* v) { _messageDialog = v; }    // PORT: -[Hatchery setMessageDialog:] (generated)
    ax::Sprite* confirmationDialog() const
    {
        return _confirmationDialog;
    }  // PORT: -[Hatchery confirmationDialog] (generated)
    void setConfirmationDialog(ax::Sprite* v)
    {
        _confirmationDialog = v;
    }  // PORT: -[Hatchery setConfirmationDialog:] (generated)
    HatcheryCurrencyView* currencyView() const { return _currencyView; }  // PORT: -[Hatchery currencyView] (generated)
    void setCurrencyView(HatcheryCurrencyView* v)
    {
        _currencyView = v;
    }  // PORT: -[Hatchery setCurrencyView:] (generated)
    static ax::Scene* scene();  // +[Hatchery scene]

protected:
    ShoppingBars* _bars{nullptr};                  // 0xec
    HatcheryNavigation* _navigation{nullptr};      // 0xf0
    HatcheryList* _list{nullptr};                  // 0xf4
    HatcheryCurrencyView* _currencyView{nullptr};  // 0xf8
    HatcheryHatchDialog* _hatchDialog{nullptr};    // 0xfc
    ax::Sprite* _messageDialog{nullptr};           // 0x100
    ax::Sprite* _confirmationDialog{nullptr};      // 0x104
    ax::Sprite* _scrollingTexture{nullptr};        // 0x108
    bool _usingIPad{};                             // 0x10c
};
}  // namespace mm
