#include "game/PROBattleMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleMenu init]  @ 0x001157e0
bool PROBattleMenu::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[PROBattleMenu updateSkillButtonPress]  @ 0x001158c8
void PROBattleMenu::updateSkillButtonPress()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu disableAllButtonsExceptFor:]  @ 0x00115b84
void PROBattleMenu::disableAllButtonsExceptFor(const std::string& for0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu loadPrimaryMenu]  @ 0x00115f8c
void PROBattleMenu::loadPrimaryMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu loadPartySelectorWithMode:]  @ 0x001163dc
void PROBattleMenu::loadPartySelectorWithMode(const std::string& mode0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu loadItemSelector]  @ 0x001167ec
void PROBattleMenu::loadItemSelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu loadSkillsMenuWithSkills:andPassive:]  @ 0x00116948
void PROBattleMenu::loadSkillsMenuWithSkillsAndPassive(const ax::ValueVector& skills0, const std::string& passive1)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu primaryButtonPressed:]  @ 0x00117050
void PROBattleMenu::primaryButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu partyButtonPressed:]  @ 0x00117760
void PROBattleMenu::partyButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu showPrimaryMenu]  @ 0x00117dc4
void PROBattleMenu::showPrimaryMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu hidePrimaryMenu]  @ 0x00117fec
void PROBattleMenu::hidePrimaryMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu modifyMenu:withEnabledValue:]  @ 0x00118194
void PROBattleMenu::modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu runFailed]  @ 0x00118234
void PROBattleMenu::runFailed()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu glowOnButton:]  @ 0x00118364
void PROBattleMenu::glowOnButton(ax::Node* button0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu removeButtonGlow]  @ 0x001184e8
void PROBattleMenu::removeButtonGlow()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu showBlackScreen]  @ 0x0011851c
void PROBattleMenu::showBlackScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu hideBlackScreen]  @ 0x00118670
void PROBattleMenu::hideBlackScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu skillSlotChosen:]  @ 0x00118728
void PROBattleMenu::skillSlotChosen(ax::Object* chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu skillChosen:]  @ 0x001189f0
void PROBattleMenu::skillChosen(const std::string& chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu monsterChosen:]  @ 0x00118a3c
void PROBattleMenu::monsterChosen(int chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu monsterChosenForRevival:]  @ 0x00118bf0
void PROBattleMenu::monsterChosenForRevival(int revival0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu monsterChosenForItem:]  @ 0x00118c60
void PROBattleMenu::monsterChosenForItem(int item0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu itemChosen:]  @ 0x00118d64
void PROBattleMenu::itemChosen(const std::string& chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu partySelectorBackButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMenu::partySelectorBackButtonPressed()
{
  this->closePartySelector();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setMenuToEnabledValue(_primaryMenu, '\x01');
  return;
}

// PORT: -[PROBattleMenu itemSelectorBackButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMenu::itemSelectorBackButtonPressed()
{
  this->closeItemSelector();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setMenuToEnabledValue(_primaryMenu, '\x01');
  return;
}

// PORT: -[PROBattleMenu removeSender:]  @ 0x00118e74
void PROBattleMenu::removeSender(ax::Node* sender0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu battleScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleScene* PROBattleMenu::battleScene()
{
  auto IVar1 = this->getParent();
  return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleMenu closePartySelector]  @ 0x00118e98
void PROBattleMenu::closePartySelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu closeItemSelector]  @ 0x00118f38
void PROBattleMenu::closeItemSelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleMenu getPrimaryMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Menu* PROBattleMenu::getPrimaryMenu()
{
  return _primaryMenu;
}

// PORT: -[PROBattleMenu getSkillsMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Menu* PROBattleMenu::getSkillsMenu()
{
  return _skillsMenu;
}

// PORT: -[PROBattleMenu getPartySelector]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattlePartySelector* PROBattleMenu::getPartySelector()
{
  return _partySelector;
}

// PORT: -[PROBattleMenu getItemSelector]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleItemSelector* PROBattleMenu::getItemSelector()
{
  return _itemSelector;
}

}  // namespace mm
