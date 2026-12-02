#include "game/Hatchery.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Hatchery init]  @ 0x0013d680
bool Hatchery::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Hatchery onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Hatchery::onEnter()
{
  ax::Layer::onEnter();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setGameState(1);
  IVar1 = GameData::sharedData();
  (IVar1)->setComingFromShop('\x01');
  (_bars)->updateData();
  return;
}

// PORT: -[Hatchery loadBackground]  @ 0x0013d8d4
void Hatchery::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Hatchery loadBackIcons]  @ 0x0013d9f4
void Hatchery::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[Hatchery repositionScrollingTexture]  @ 0x0013dc20
void Hatchery::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[Hatchery loadBars]  @ 0x0013dcfc
void Hatchery::loadBars()
{
    TODO_PORT();
}

// PORT: -[Hatchery loadNavigation]  @ 0x0013de74
void Hatchery::loadNavigation()
{
    TODO_PORT();
}

// PORT: -[Hatchery loadListWithMode:]  @ 0x0013dee4
void Hatchery::loadListWithMode(const std::string& mode0)
{
    TODO_PORT();
}

// PORT: -[Hatchery loadMainScene]  @ 0x0013df9c
void Hatchery::loadMainScene()
{
    TODO_PORT();
}

// PORT: -[Hatchery loadCurrencyView]  @ 0x0013e00c
void Hatchery::loadCurrencyView()
{
    TODO_PORT();
}

// PORT: -[Hatchery showDialogWithText:]  @ 0x0013e0b8
void Hatchery::showDialogWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[Hatchery showConfirmationDialog:]  @ 0x0013e53c
void Hatchery::showConfirmationDialog(ax::Object* dialog0)
{
    TODO_PORT();
}

// PORT: -[Hatchery askForHatchingEggItemNamed:withTimeString:]  @ 0x0013e990
void Hatchery::askForHatchingEggItemNamedWithTimeString(ax::Object* named0, const std::string& string1)
{
    TODO_PORT();
}

// PORT: -[Hatchery hatchDialogYes]  @ 0x0013ea90
void Hatchery::hatchDialogYes()
{
    TODO_PORT();
}

// PORT: -[Hatchery hatchDialogNo]  @ 0x0013ec04
void Hatchery::hatchDialogNo()
{
    TODO_PORT();
}

// PORT: -[Hatchery confirmationButton:]  @ 0x0013ed4c
void Hatchery::confirmationButton(ax::Object* button0)
{
    TODO_PORT();
}

// PORT: -[Hatchery removeMessageDialog]  @ 0x0013ef4c
void Hatchery::removeMessageDialog()
{
    TODO_PORT();
}

// PORT: -[Hatchery removeConfirmationDialog]  @ 0x0013f2ac
void Hatchery::removeConfirmationDialog()
{
    TODO_PORT();
}

// PORT: -[Hatchery updateHatchingEggs]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Hatchery::updateHatchingEggs()
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->updateEggHatchingCounters();
  return;
}

// PORT: -[Hatchery hideUIForPartySelection]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Hatchery::hideUIForPartySelection()
{
  (_bars)->setVisible(0);
  return;
}

// PORT: -[Hatchery recoverUIFromPartySelection]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Hatchery::recoverUIFromPartySelection()
{
  (_bars)->setVisible(1);
  return;
}

// PORT: -[Hatchery ccTouchesEnded:withEvent:]  @ 0x0013f354
void Hatchery::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Hatchery barsCloseButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Hatchery::barsCloseButtonPressed()
{
  auto IVar1 = ax::Node::create();
  (IVar1)->setTag(99);
  (_navigation)->buttonPressed(IVar1);
  return;
}

// PORT: -[Hatchery barsWantToBuyDiamonds]  @ 0x0013f4fc
void Hatchery::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[Hatchery barsWantToBuyGold]  @ 0x0013f588
void Hatchery::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: +[Hatchery scene]  @ 0x0013d630
ax::Scene* Hatchery::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
