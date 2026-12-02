#include "game/PremiumShop.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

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

// PORT: -[PremiumShop onExit]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::onExit()
{
  ax::Layer::onExit();
  this->unschedule("updateTrainerTimers");
  return;
}

// PORT: -[PremiumShop goToBuyDiamonds]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyDiamonds()
{
  this->loadViewForButtonTagAtPage(0, 0);
  return;
}

// PORT: -[PremiumShop goToBuyGold]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyGold()
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->setToBuyGold('\x01');
  this->loadViewForButtonTagAtPage(0, 3);
  return;
}

// PORT: -[PremiumShop goToBuySilverEggs]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuySilverEggs()
{
  this->loadViewForButtonTagAtPage(1, 1);
  return;
}

// PORT: -[PremiumShop goToBuyGoldenEggs]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyGoldenEggs()
{
  this->loadViewForButtonTagAtPage(1, 0);
  return;
}

// PORT: -[PremiumShop goToBuyMasterChips]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyMasterChips()
{
  this->loadViewForButtonTagAtPage(2, 0);
  return;
}

// PORT: -[PremiumShop goToBuyAvatars]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyAvatars()
{
  this->loadViewForButtonTagAtPage(3, 0);
  return;
}

// PORT: -[PremiumShop goToBuyPets]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyPets()
{
  this->loadViewForButtonTagAtPage(4, 0);
  return;
}

// PORT: -[PremiumShop goToBuyVehicle]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PremiumShop::goToBuyVehicle()
{
  this->loadViewForButtonTagAtPage(6, 0);
  return;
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

// PORT: -[PremiumShop getBars]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PremiumShop::getBars()
{
  return _bars;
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

// PORT: -[PremiumShop getPromoData]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueMap PremiumShop::getPromoData()
{
  return _promoOfferData;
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
