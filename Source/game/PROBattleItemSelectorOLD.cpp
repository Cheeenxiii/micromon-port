#include "game/PROBattleItemSelectorOLD.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleItemSelectorOLD init]  @ 0x0011df98
bool PROBattleItemSelectorOLD::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[PROBattleItemSelectorOLD loadItemsMenu]  @ 0x0011e074
void PROBattleItemSelectorOLD::loadItemsMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD loadCategoryMenu]  @ 0x0011e584
void PROBattleItemSelectorOLD::loadCategoryMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD loadBackMenu]  @ 0x0011e7e0
void PROBattleItemSelectorOLD::loadBackMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD slotForItemNamed:]  @ 0x0011e998
ax::Object* PROBattleItemSelectorOLD::slotForItemNamed(ax::Object* named0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[PROBattleItemSelectorOLD itemSlotPressed:]  @ 0x0011ef4c
void PROBattleItemSelectorOLD::itemSlotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD loadConfirmationMenu]  @ 0x0011f158
void PROBattleItemSelectorOLD::loadConfirmationMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD confirmationMenuYes:]  @ 0x0011f4ec
void PROBattleItemSelectorOLD::confirmationMenuYes(ax::Object* yes0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD confirmationMenuNo:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleItemSelectorOLD::confirmationMenuNo(ax::Object* no0)
{
  this->closeConfirmationMenu();
  return;
}

// PORT: -[PROBattleItemSelectorOLD closeConfirmationMenu]  @ 0x0011f570
void PROBattleItemSelectorOLD::closeConfirmationMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD itemsCategoryPressed:]  @ 0x0011f694
void PROBattleItemSelectorOLD::itemsCategoryPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD chipsCategoryPressed:]  @ 0x0011f6e4
void PROBattleItemSelectorOLD::chipsCategoryPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD scrollLayerMoved:]  @ 0x0011f734
void PROBattleItemSelectorOLD::scrollLayerMoved(ax::Object* moved0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD updateScrollBar]  @ 0x0011f798
void PROBattleItemSelectorOLD::updateScrollBar()
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD backButtonPressed:]  @ 0x0011f7fc
void PROBattleItemSelectorOLD::backButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleItemSelectorOLD battleMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleItemSelectorOLD::battleMenu()
{
  auto IVar1 = this->getParent();
  return IVar1;
}

// PORT: -[PROBattleItemSelectorOLD battleScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleItemSelectorOLD::battleScene()
{
  auto IVar1 = this->getParent();
  IVar1 = (IVar1)->getParent();
  return IVar1;
}

}  // namespace mm
