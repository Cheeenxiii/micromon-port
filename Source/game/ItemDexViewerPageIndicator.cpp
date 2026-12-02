#include "game/ItemDexViewerPageIndicator.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ItemDexViewerPageIndicator initWithNumberOfSlots:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool ItemDexViewerPageIndicator::initWithNumberOfSlots(int slots0)
{
  if (!ax::Node::init())
    return false;
  {
    _numberOfSlots = slots0;
    this->loadSlots();
    this->setSlotWhiteAtIndex(0);
  }
  return true;
}

// PORT: -[ItemDexViewerPageIndicator loadSlots]  @ 0x001256ac
void ItemDexViewerPageIndicator::loadSlots()
{
    TODO_PORT();
}

// PORT: -[ItemDexViewerPageIndicator setAllSlotsToBlack]  @ 0x00125890
void ItemDexViewerPageIndicator::setAllSlotsToBlack()
{
    TODO_PORT();
}

// PORT: -[ItemDexViewerPageIndicator setSlotWhiteAtIndex:]  @ 0x00125994
void ItemDexViewerPageIndicator::setSlotWhiteAtIndex(int index0)
{
    TODO_PORT();
}

}  // namespace mm
