#include "game/PremiumShop.h"

using namespace ax;

namespace mm
{
// PORT: -[PremiumShop init]  @ 0x001cf3ac
bool PremiumShop::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[PremiumShop initWithPromoOffer:]  @ 0x001cf598
bool PremiumShop::initWithPromoOffer(ax::Object* offer0)
{
    TODO_PORT(); return {};
}

// PORT: -[PremiumShop updateTrainerTimers]  @ 0x001cfac0
void PremiumShop::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[PremiumShop onEnter]  @ 0x001cfb20
void PremiumShop::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[PremiumShop onExit]  @ 0x001cfce4
void PremiumShop::onExit()
{
    TODO_PORT();
    ax::Layer::onExit();
}

// PORT: -[PremiumShop goToBuyDiamonds]  @ 0x001cfd30
void PremiumShop::goToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyGold]  @ 0x001cfd44
void PremiumShop::goToBuyGold()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuySilverEggs]  @ 0x001cfd94
void PremiumShop::goToBuySilverEggs()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyGoldenEggs]  @ 0x001cfda8
void PremiumShop::goToBuyGoldenEggs()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyMasterChips]  @ 0x001cfdbc
void PremiumShop::goToBuyMasterChips()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyAvatars]  @ 0x001cfdd0
void PremiumShop::goToBuyAvatars()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyPets]  @ 0x001cfde4
void PremiumShop::goToBuyPets()
{
    TODO_PORT();
}

// PORT: -[PremiumShop goToBuyVehicle]  @ 0x001cfdf8
void PremiumShop::goToBuyVehicle()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadBackground]  @ 0x001cfe0c
void PremiumShop::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadBackIcons]  @ 0x001cfecc
void PremiumShop::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadBars]  @ 0x001d00f8
void PremiumShop::loadBars()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadMenu]  @ 0x001d0268
void PremiumShop::loadMenu()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadViewForButtonTag:atPage:]  @ 0x001d0b14
void PremiumShop::loadViewForButtonTagAtPage(int tag0, int page1)
{
    TODO_PORT();
}

// PORT: -[PremiumShop categoryPressed:]  @ 0x001d0bf4
void PremiumShop::categoryPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[PremiumShop repositionScrollingTexture]  @ 0x001d0da4
void PremiumShop::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[PremiumShop barsCloseButtonPressed]  @ 0x001d0e80
void PremiumShop::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PremiumShop barsWantToBuyDiamonds]  @ 0x001d0ffc
void PremiumShop::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[PremiumShop barsWantToBuyGold]  @ 0x001d1080
void PremiumShop::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[PremiumShop getBars]  @ 0x001d1104
ax::Object* PremiumShop::getBars()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[PremiumShop showDialogForCurrentShoppingTutorialStage]  @ 0x001d1114
void PremiumShop::showDialogForCurrentShoppingTutorialStage()
{
    TODO_PORT();
}

// PORT: -[PremiumShop ccTouchesEnded:withEvent:]  @ 0x001d134c
void PremiumShop::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[PremiumShop showShoppingArrowAt:]  @ 0x001d1898
void PremiumShop::showShoppingArrowAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[PremiumShop killShoppingArrow]  @ 0x001d1ac8
void PremiumShop::killShoppingArrow()
{
    TODO_PORT();
}

// PORT: -[PremiumShop loadMessageWithText:]  @ 0x001d1ae0
void PremiumShop::loadMessageWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PremiumShop closeMessageDialog]  @ 0x001d1e64
void PremiumShop::closeMessageDialog()
{
    TODO_PORT();
}

// PORT: -[PremiumShop getPromoData]  @ 0x001d1fd8
ax::ValueMap PremiumShop::getPromoData()
{
    TODO_PORT(); return {};
}

// PORT: +[PremiumShop scene]  @ 0x001cef9c
ax::Scene* PremiumShop::scene()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[PremiumShop sceneForBuyingDiamonds]  @ 0x001cf034
ax::Object* PremiumShop::sceneForBuyingDiamonds()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[PremiumShop sceneForBuyingGold]  @ 0x001cf0e0
ax::Object* PremiumShop::sceneForBuyingGold()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[PremiumShop sceneForBuyingSilverEggs]  @ 0x001cf18c
ax::Object* PremiumShop::sceneForBuyingSilverEggs()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[PremiumShop sceneForBuyingGoldenEggs]  @ 0x001cf238
ax::Object* PremiumShop::sceneForBuyingGoldenEggs()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[PremiumShop sceneWithPromoOffer:]  @ 0x001cf2e4
ax::Object* PremiumShop::sceneWithPromoOffer(ax::Object* offer0)
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
