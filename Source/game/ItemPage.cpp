#include "game/ItemPage.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ItemPage initWithItems:]  @ 0x0012ed34
bool ItemPage::initWithItems(const ax::ValueVector& items0)
{
    TODO_PORT(); return {};
}

// PORT: -[ItemPage loadBackground]  @ 0x0012ee0c
void ItemPage::loadBackground()
{
    TODO_PORT();
}

// PORT: -[ItemPage loadItems]  @ 0x0012ee84
void ItemPage::loadItems()
{
    TODO_PORT();
}

// PORT: -[ItemPage loadArrowsMenu]  @ 0x0012f2fc
void ItemPage::loadArrowsMenu()
{
    TODO_PORT();
}

// PORT: -[ItemPage buttonPressed:]  @ 0x0012f4ec
void ItemPage::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[ItemPage rightArrowPressed]  @ 0x0012f878
void ItemPage::rightArrowPressed()
{
    TODO_PORT();
}

// PORT: -[ItemPage leftArrowPressed]  @ 0x0012f8e8
void ItemPage::leftArrowPressed()
{
    TODO_PORT();
}

// PORT: -[ItemPage itemButtonForItem:withTag:]  @ 0x0012f958
ax::ValueVector ItemPage::itemButtonForItemWithTag(const ax::ValueVector& item0, int tag1)
{
    TODO_PORT(); return {};
}

// PORT: -[ItemPage setMenuActive:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ItemPage::setMenuActive(bool active0)
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->setMenuToEnabledValue(_menu, active0);
  return;
}

// PORT: -[ItemPage backpackScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* ItemPage::backpackScene()
{
  auto IVar1 = this->getParent();
  return IVar1;
}

// PORT: -[ItemPage getFirstItemName]  @ 0x0012fd28
std::string ItemPage::getFirstItemName()
{
    TODO_PORT(); return {};
}

// PORT: -[ItemPage getCurrentItemName]  @ 0x0012fd6c
std::string ItemPage::getCurrentItemName()
{
    TODO_PORT(); return {};
}

// PORT: -[ItemPage getRightArrow]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* ItemPage::getRightArrow()
{
  return _rightArrow;
}

// PORT: -[ItemPage getLeftArrow]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* ItemPage::getLeftArrow()
{
  return _leftArrow;
}

}  // namespace mm
