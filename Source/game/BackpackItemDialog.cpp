#include "game/BackpackItemDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[BackpackItemDialog initWithItem:]  @ 0x001337d0
bool BackpackItemDialog::initWithItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog determineUsability]  @ 0x001338f4
void BackpackItemDialog::determineUsability()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog determineDiscardbility]  @ 0x00133978
void BackpackItemDialog::determineDiscardbility()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadDialog]  @ 0x00133a48
void BackpackItemDialog::loadDialog()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadItemIcon]  @ 0x00133b4c
void BackpackItemDialog::loadItemIcon()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadItemName]  @ 0x00133c9c
void BackpackItemDialog::loadItemName()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadItemDescription]  @ 0x00133e08
void BackpackItemDialog::loadItemDescription()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog setPaddingForLabel:to:]  @ 0x00134140
void BackpackItemDialog::setPaddingForLabelTo(const std::string& label0, float to1)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadItemQuantity]  @ 0x00134260
void BackpackItemDialog::loadItemQuantity()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadActionButtons]  @ 0x001343fc
void BackpackItemDialog::loadActionButtons()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadUseButton]  @ 0x001344b0
void BackpackItemDialog::loadUseButton()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadDiscardButton]  @ 0x001345b8
void BackpackItemDialog::loadDiscardButton()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadBackButton]  @ 0x001346c0
void BackpackItemDialog::loadBackButton()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog useItem]  @ 0x00134788
void BackpackItemDialog::useItem()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog discardItem]  @ 0x00134904
void BackpackItemDialog::discardItem()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog goBack]  @ 0x00134a5c
void BackpackItemDialog::goBack()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog discardDialogCancel]  @ 0x00134ac0
void BackpackItemDialog::discardDialogCancel()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog discardDialogDiscarded]  @ 0x00134b34
void BackpackItemDialog::discardDialogDiscarded()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog partyDialogUsed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void BackpackItemDialog::partyDialogUsed()
{
  return;
}

// PORT: -[BackpackItemDialog partyDialogCancel]  @ 0x00134ba4
void BackpackItemDialog::partyDialogCancel()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog backpackScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* BackpackItemDialog::backpackScene()
{
  auto IVar1 = this->getParent();
  return IVar1;
}

// PORT: -[BackpackItemDialog canItemBeUsedOnParty]  @ 0x00134c20
bool BackpackItemDialog::canItemBeUsedOnParty()
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog openPartyDialog]  @ 0x00134d54
void BackpackItemDialog::openPartyDialog()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadPartyViewerWithMode:]  @ 0x00134df8
void BackpackItemDialog::loadPartyViewerWithMode(const std::string& mode0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog loadMessageWithText:]  @ 0x00134e88
void BackpackItemDialog::loadMessageWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog returningFromPartyScreen]  @ 0x00135224
void BackpackItemDialog::returningFromPartyScreen()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog preInterpretItemNamed:]  @ 0x00135278
void BackpackItemDialog::preInterpretItemNamed(ax::Object* named0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog interpretItemNamed:onMonsters:]  @ 0x001354e8
void BackpackItemDialog::interpretItemNamedOnMonsters(ax::Object* named0, const ax::ValueVector& monsters1)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog interpretItemOnMonsterData:called:]  @ 0x00135680
void BackpackItemDialog::interpretItemOnMonsterDataCalled(const ax::ValueMap& data0, ax::Object* called1)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog isRevivalItem:]  @ 0x00135c90
bool BackpackItemDialog::isRevivalItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog isHealingItem:]  @ 0x00135dd4
bool BackpackItemDialog::isHealingItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog isStaminaItem:]  @ 0x00135f18
bool BackpackItemDialog::isStaminaItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog isHealingStaminaItem:]  @ 0x0013605c
bool BackpackItemDialog::isHealingStaminaItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[BackpackItemDialog messageDismissed]  @ 0x001360a0
void BackpackItemDialog::messageDismissed()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog monsterChosenForItemUsage:]  @ 0x001360f8
void BackpackItemDialog::monsterChosenForItemUsage(ax::Object* usage0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDialog ccTouchesEnded:withEvent:]  @ 0x001361b8
void BackpackItemDialog::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

}  // namespace mm
