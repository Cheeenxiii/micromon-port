#include "game/PROBattleItemSelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleItemSelector init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleItemSelector::init()
{
  if (!ax::Layer::init())
    return false;
  {
    _chosenIndex = 0;
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadItemsToDisplay();
    this->loadBackground();
    this->loadScroller();
    this->loadSlots();
  }
  return true;
}

// PORT: -[PROBattleItemSelector loadItemsToDisplay]  @ 0x0014fe34
void PROBattleItemSelector::loadItemsToDisplay()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector loadBackground]  @ 0x0015001c
void PROBattleItemSelector::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector loadSlots]  @ 0x001501b8
void PROBattleItemSelector::loadSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector loadScroller]  @ 0x00150830
void PROBattleItemSelector::loadScroller()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector loadSelectionBoxOnSlot:]  @ 0x00150a60
void PROBattleItemSelector::loadSelectionBoxOnSlot(const ax::ValueVector& slot0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector slotPressed:]  @ 0x00150c38
void PROBattleItemSelector::slotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelector numberOfScrollerSteps]  @ 0x00150f30
int PROBattleItemSelector::numberOfScrollerSteps()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleItemSelector upButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleItemSelector::upButton()
{
  this->loadSlots();
  return;
}

// PORT: -[PROBattleItemSelector downButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleItemSelector::downButton()
{
  this->loadSlots();
  return;
}

// PORT: -[PROBattleItemSelector tryToUseCurrentItem]  @ 0x00150fcc
void PROBattleItemSelector::tryToUseCurrentItem()
{
    TODO_PORT();
}

}  // namespace mm
