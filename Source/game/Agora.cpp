#include "game/Agora.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Agora init]  @ 0x0013bc08
bool Agora::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Agora updateTrainerTimers]  @ 0x0013bd10
void Agora::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[Agora onEnter]  @ 0x0013bd70
void Agora::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[Agora onExit]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Agora::onExit()
{
  ax::Layer::onExit();
  this->unschedule("updateTrainerTimers");
  return;
}

// PORT: -[Agora loadBackground]  @ 0x0013be74
void Agora::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Agora loadBackIcons]  @ 0x0013bfe0
void Agora::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[Agora repositionScrollingTexture]  @ 0x0013c20c
void Agora::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[Agora loadCurrencyView]  @ 0x0013c2e8
void Agora::loadCurrencyView()
{
    TODO_PORT();
}

// PORT: -[Agora loadMainMenu]  @ 0x0013c3a4
void Agora::loadMainMenu()
{
    TODO_PORT();
}

// PORT: -[Agora loadBackMenu]  @ 0x0013c5c0
void Agora::loadBackMenu()
{
    TODO_PORT();
}

// PORT: -[Agora loadItemViewerWithMode:]  @ 0x0013c770
void Agora::loadItemViewerWithMode(const std::string& mode0)
{
    TODO_PORT();
}

// PORT: -[Agora loadDescriptionLabelWithText:]  @ 0x0013c828
void Agora::loadDescriptionLabelWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[Agora loadBars]  @ 0x0013c848
void Agora::loadBars()
{
    TODO_PORT();
}

// PORT: -[Agora mainMenuButtonPressed:]  @ 0x0013c8b8
void Agora::mainMenuButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[Agora backButtonPressed]  @ 0x0013cb84
void Agora::backButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Agora updateCurrency]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Agora::updateCurrency()
{
  (_bars)->updateData();
  return;
}

// PORT: -[Agora showMessageDialogWithText:]  @ 0x0013cc10
void Agora::showMessageDialogWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[Agora removeMessageDialog]  @ 0x0013cf58
void Agora::removeMessageDialog()
{
    TODO_PORT();
}

// PORT: -[Agora closeItemViewer]  @ 0x0013d070
void Agora::closeItemViewer()
{
    TODO_PORT();
}

// PORT: -[Agora getBackButton]  @ 0x0013d134
ax::Object* Agora::getBackButton()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Agora getBuyButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Agora::getBuyButton()
{
  return _buyButton;
}

// PORT: -[Agora getSellButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Agora::getSellButton()
{
  return _sellButton;
}

// PORT: -[Agora getCurrencyView]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Agora::getCurrencyView()
{
  return _currencyView;
}

// PORT: -[Agora barsCloseButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Agora::barsCloseButtonPressed()
{
  this->backButtonPressed();
  return;
}

// PORT: -[Agora barsWantToBuyDiamonds]  @ 0x0013d1ac
void Agora::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[Agora barsWantToBuyGold]  @ 0x0013d204
void Agora::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[Agora getBars]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Agora::getBars()
{
  return _bars;
}

// PORT: -[Agora loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x0013d26c
void Agora::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0, SEL_NAME selector1, SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[Agora yesBuyMoreGold]  @ 0x0013d360
void Agora::yesBuyMoreGold()
{
    TODO_PORT();
}

// PORT: -[Agora noBuyMoreGold]  @ 0x0013d4bc
void Agora::noBuyMoreGold()
{
    TODO_PORT();
}

// PORT: -[Agora ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Agora::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
  return;
}

// PORT: +[Agora scene]  @ 0x0013bbb8
ax::Scene* Agora::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
