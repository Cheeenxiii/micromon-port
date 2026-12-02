#include "game/AgoraItemViewer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[AgoraItemViewer initWithMode:]  @ 0x0014a438
bool AgoraItemViewer::initWithMode(const std::string& mode0)
{
    TODO_PORT(); return {};
}

// PORT: -[AgoraItemViewer onEnter]  @ 0x0014a57c
void AgoraItemViewer::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[AgoraItemViewer loadCategoryMenu]  @ 0x0014a610
void AgoraItemViewer::loadCategoryMenu()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer loadSlots]  @ 0x0014aa30
void AgoraItemViewer::loadSlots()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer loadSlotCursorAtIndex:]  @ 0x0014b538
void AgoraItemViewer::loadSlotCursorAtIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer loadScroller]  @ 0x0014bae8
void AgoraItemViewer::loadScroller()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer loadBuyDialog]  @ 0x0014bc9c
void AgoraItemViewer::loadBuyDialog()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer loadSellDialog]  @ 0x0014bddc
void AgoraItemViewer::loadSellDialog()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer categoryTabWithName:andTag:]  @ 0x0014beec
std::string AgoraItemViewer::categoryTabWithNameAndTag(const std::string& name0, int tag1)
{
    TODO_PORT(); return {};
}

// PORT: -[AgoraItemViewer categoryButtonPressed:]  @ 0x0014bfd4
void AgoraItemViewer::categoryButtonPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer slotPressed:]  @ 0x0014c164
void AgoraItemViewer::slotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer attachInfoToSlot:fromItem:]  @ 0x0014c3e4
void AgoraItemViewer::attachInfoToSlotFromItem(const ax::ValueVector& slot0, const ax::ValueVector& item1)
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer numberOfScrollerSteps]  @ 0x0014c788
int AgoraItemViewer::numberOfScrollerSteps()
{
    TODO_PORT(); return {};
}

// PORT: -[AgoraItemViewer upButton]  @ 0x0014c7d4
void AgoraItemViewer::upButton()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer downButton]  @ 0x0014c8a0
void AgoraItemViewer::downButton()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer currentItemData]  @ 0x0014c948
ax::ValueMap AgoraItemViewer::currentItemData()
{
    TODO_PORT(); return {};
}

// PORT: -[AgoraItemViewer itemBoughtOrSold]  @ 0x0014c9c0
void AgoraItemViewer::itemBoughtOrSold()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer messageDialogGone]
// PORT-AUTO: tools/codegen/transpile.py (review)
void AgoraItemViewer::messageDialogGone()
{
  this->modifyMenuWithEnabledValue(_slotsMenu, 1);
  auto IVar1 = (_scroller)->menu();
  this->modifyMenuWithEnabledValue(IVar1, 1);
  return;
}

// PORT: -[AgoraItemViewer cancelButtonPressed]  @ 0x0014cb5c
void AgoraItemViewer::cancelButtonPressed()
{
    TODO_PORT();
}

// PORT: -[AgoraItemViewer modifyMenu:withEnabledValue:]  @ 0x0014cc00
void AgoraItemViewer::modifyMenuWithEnabledValue(ax::Object* menu0, bool value1)
{
    TODO_PORT();
}

}  // namespace mm
