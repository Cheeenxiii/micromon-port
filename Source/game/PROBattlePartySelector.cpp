#include "game/PROBattlePartySelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattlePartySelector initWithMode:]  @ 0x0011a228
bool PROBattlePartySelector::initWithMode(const std::string& mode0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattlePartySelector onEnter]  @ 0x0011a2dc
void PROBattlePartySelector::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[PROBattlePartySelector loadBackground]  @ 0x0011a3b8
void PROBattlePartySelector::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector loadMonsters]  @ 0x0011a538
void PROBattlePartySelector::loadMonsters()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector refreshBars]  @ 0x0011a588
void PROBattlePartySelector::refreshBars()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector killSprite:]  @ 0x0011a960
void PROBattlePartySelector::killSprite(ax::Node* sprite0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector showHandCursorOnAllSlots]  @ 0x0011a974
void PROBattlePartySelector::showHandCursorOnAllSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector destroy]  @ 0x0011ac24
void PROBattlePartySelector::destroy()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector loadMenu]  @ 0x0011ac58
void PROBattlePartySelector::loadMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector slotForMonsterData:]  @ 0x0011af70
ax::MenuItemImage* PROBattlePartySelector::slotForMonsterData(const ax::ValueMap& data0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattlePartySelector monsterSlotPressed:]  @ 0x0011bcd8
void PROBattlePartySelector::monsterSlotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector backButtonPressed]  @ 0x0011ca10
void PROBattlePartySelector::backButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector showMessageWithText:]  @ 0x0011cb10
void PROBattlePartySelector::showMessageWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector battleMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleMenu* PROBattlePartySelector::battleMenu()
{
  auto IVar1 = this->getParent();
  return dynamic_cast<PROBattleMenu*>(IVar1);
}

// PORT: -[PROBattlePartySelector battleScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleScene* PROBattlePartySelector::battleScene()
{
  auto IVar1 = this->getParent();
  IVar1 = (IVar1)->getParent();
  return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattlePartySelector setItemName:]  @ 0x0011ce78
void PROBattlePartySelector::setItemName(const std::string& name0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector showConfirmationWithText:]  @ 0x0011d08c
void PROBattlePartySelector::showConfirmationWithText(const ax::ValueVector& text0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector confirmationYesPressed]  @ 0x0011d538
void PROBattlePartySelector::confirmationYesPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector confirmationNoPressed]  @ 0x0011db98
void PROBattlePartySelector::confirmationNoPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector closeConfirmationBox]  @ 0x0011dc04
void PROBattlePartySelector::closeConfirmationBox()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector getMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Menu* PROBattlePartySelector::getMenu()
{
  return _menu;
}

// PORT: -[PROBattlePartySelector ccTouchesEnded:withEvent:]  @ 0x0011dcec
void PROBattlePartySelector::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    TODO_PORT();
}

// PORT: -[PROBattlePartySelector modifyMenu:withEnabledValue:]  @ 0x0011de80
void PROBattlePartySelector::modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1)
{
    TODO_PORT();
}

}  // namespace mm
