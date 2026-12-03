#include "game/PROBattleLoot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleLoot init]  @ 0x00124d74
bool PROBattleLoot::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[PROBattleLoot onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleLoot::onEnter()
{
  ax::Node::onEnter();
  this->loadBackground();
  this->loadBox();
  return;
}

// PORT: -[PROBattleLoot reportTimesUsedGreed:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleLoot::reportTimesUsedGreed(int greed0)
{
  _timesUsedGreed = greed0;
  auto iVar1 = greed0 * 3;
  if (10 < iVar1) {
    iVar1 = 10;
  }
  _extraLoot = iVar1;
  return;
}

// PORT: -[PROBattleLoot loadBackground]  @ 0x00124e78
void PROBattleLoot::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot loadBox]  @ 0x00124f2c
void PROBattleLoot::loadBox()
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot loadItems:]  @ 0x00124fe8
void PROBattleLoot::loadItems(const ax::ValueVector& items0)
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot lootSlotForItem:]  @ 0x00125204
ax::Sprite* PROBattleLoot::lootSlotForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleLoot giveItemsToPlayer:]  @ 0x0012549c
void PROBattleLoot::giveItemsToPlayer(const ax::ValueVector& player0)
{
    TODO_PORT();
}

}  // namespace mm
