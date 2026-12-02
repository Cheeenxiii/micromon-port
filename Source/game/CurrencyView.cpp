#include "game/CurrencyView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CurrencyView init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool CurrencyView::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar1 = GameData::sharedData();
    auto iVar2 = (IVar1)->diamonds();
    _displayingDiamonds = iVar2;
    _displayedTotalEggs = 0;
    _pressAble = 1;
    this->loadMenu();
    this->updateCurrencyLabels();
    this->schedule([this](float dt) { (void)dt; updateCurrencyLabels(); }, 0.09f, "updateCurrencyLabels");
    this->loadEggsIndicator();
  }
  return true;
}

// PORT: -[CurrencyView onEnter]  @ 0x00127d64
void CurrencyView::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[CurrencyView loadMenu]  @ 0x00127e2c
void CurrencyView::loadMenu()
{
    TODO_PORT();
}

// PORT: -[CurrencyView loadEggsIndicator]  @ 0x00128508
void CurrencyView::loadEggsIndicator()
{
    TODO_PORT();
}

// PORT: -[CurrencyView updateCurrencyLabels]  @ 0x00128a18
void CurrencyView::updateCurrencyLabels()
{
    TODO_PORT();
}

// PORT: -[CurrencyView disable]  @ 0x00128da4
void CurrencyView::disable()
{
    TODO_PORT();
}

// PORT: -[CurrencyView hideEverythingButNumbers]  @ 0x00128e7c
void CurrencyView::hideEverythingButNumbers()
{
    TODO_PORT();
}

// PORT: -[CurrencyView showEverything]  @ 0x00128f5c
void CurrencyView::showEverything()
{
    TODO_PORT();
}

// PORT: -[CurrencyView enable]  @ 0x00129024
void CurrencyView::enable()
{
    TODO_PORT();
}

// PORT: -[CurrencyView goldButtonPressed]  @ 0x001290fc
void CurrencyView::goldButtonPressed()
{
    TODO_PORT();
}

// PORT: -[CurrencyView diamondsButtonPressed]  @ 0x00129214
void CurrencyView::diamondsButtonPressed()
{
    TODO_PORT();
}

// PORT: -[CurrencyView shopButtonPressed]  @ 0x0012932c
void CurrencyView::shopButtonPressed()
{
    TODO_PORT();
}

// PORT: -[CurrencyView wheelButtonPressed]  @ 0x00129488
void CurrencyView::wheelButtonPressed()
{
    TODO_PORT();
}

// PORT: -[CurrencyView onlineButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CurrencyView::onlineButtonPressed()
{
  auto IVar1 = ax::Director::getInstance();
  auto IVar2 = OnlineArena::scene();
  (IVar1)->pushScene(IVar2);
  return;
}

}  // namespace mm
