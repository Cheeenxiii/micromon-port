#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PremiumShop : public ax::Layer
{
public:
    PremiumShop() = default;
    ~PremiumShop() override;

    bool init() override;                                  // -[PremiumShop init]
    bool initWithPromoOffer(const ax::ValueMap& offer0);   // -[PremiumShop initWithPromoOffer:]
    void updateTrainerTimers();                            // -[PremiumShop updateTrainerTimers]
    void onEnter() override;                               // -[PremiumShop onEnter]
    void onExit() override;                                // -[PremiumShop onExit]
    void goToBuyDiamonds();                                // -[PremiumShop goToBuyDiamonds]
    void goToBuyGold();                                    // -[PremiumShop goToBuyGold]
    void goToBuySilverEggs();                              // -[PremiumShop goToBuySilverEggs]
    void goToBuyGoldenEggs();                              // -[PremiumShop goToBuyGoldenEggs]
    void goToBuyMasterChips();                             // -[PremiumShop goToBuyMasterChips]
    void goToBuyAvatars();                                 // -[PremiumShop goToBuyAvatars]
    void goToBuyPets();                                    // -[PremiumShop goToBuyPets]
    void goToBuyVehicle();                                 // -[PremiumShop goToBuyVehicle]
    void loadBackground();                                 // -[PremiumShop loadBackground]
    void loadBackIcons();                                  // -[PremiumShop loadBackIcons]
    void loadBars();                                       // -[PremiumShop loadBars]
    void loadMenu();                                       // -[PremiumShop loadMenu]
    void loadViewForButtonTagAtPage(int tag0, int page1);  // -[PremiumShop loadViewForButtonTag:atPage:]
    void categoryPressed(ax::Object* pressed0);            // -[PremiumShop categoryPressed:]
    void repositionScrollingTexture();                     // -[PremiumShop repositionScrollingTexture]
    void barsCloseButtonPressed();                         // -[PremiumShop barsCloseButtonPressed]
    void barsWantToBuyDiamonds();                          // -[PremiumShop barsWantToBuyDiamonds]
    void barsWantToBuyGold();                              // -[PremiumShop barsWantToBuyGold]
    ShoppingBars* getBars();                               // -[PremiumShop getBars]
    void showDialogForCurrentShoppingTutorialStage();      // -[PremiumShop showDialogForCurrentShoppingTutorialStage]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);                    // -[PremiumShop ccTouchesEnded:withEvent:]
    void showShoppingArrowAt(const ax::Vec2& at0);                      // -[PremiumShop showShoppingArrowAt:]
    void killShoppingArrow();                                           // -[PremiumShop killShoppingArrow]
    void loadMessageWithText(const std::string& text0);                 // -[PremiumShop loadMessageWithText:]
    void closeMessageDialog();                                          // -[PremiumShop closeMessageDialog]
    ax::ValueMap getPromoData();                                        // -[PremiumShop getPromoData]
    static ax::Scene* scene();                                          // +[PremiumShop scene]
    static ax::Scene* sceneForBuyingDiamonds();                         // +[PremiumShop sceneForBuyingDiamonds]
    static ax::Scene* sceneForBuyingGold();                             // +[PremiumShop sceneForBuyingGold]
    static ax::Scene* sceneForBuyingSilverEggs();                       // +[PremiumShop sceneForBuyingSilverEggs]
    static ax::Scene* sceneForBuyingGoldenEggs();                       // +[PremiumShop sceneForBuyingGoldenEggs]
    static ax::Scene* sceneWithPromoOffer(const ax::ValueMap& offer0);  // +[PremiumShop sceneWithPromoOffer:]

protected:
    ax::Sprite* _scrollingTexture{nullptr};   // 0xec
    ShoppingBars* _bars{nullptr};             // 0xf0
    ax::Menu* _menu{nullptr};                 // 0xf4
    PremiumView* _view{nullptr};              // 0xf8
    DialogManager* _dialogManager{nullptr};   // 0xfc
    bool _enteredOnce{};                      // 0x100
    ax::Sprite* _message{nullptr};            // 0x104
    bool _usingIPad{};                        // 0x108
    ax::ValueMap _promoOfferData{};           // 0x10c
    std::string _savedSong{};                 // 0x110
    ax::Sprite* _newsIndicator{nullptr};      // 0x114
    ax::Label* _newsIndicatorLabel{nullptr};  // 0x118
};
}  // namespace mm
