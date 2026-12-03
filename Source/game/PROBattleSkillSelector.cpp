#include "game/PROBattleSkillSelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleSkillSelector init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleSkillSelector::init()
{
  if (!ax::Node::init())
    return false;
  {
    this->loadBackground();
    this->loadBackMenu();
  }
  return true;
}

// PORT: -[PROBattleSkillSelector onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleSkillSelector::onEnter()
{
  ax::Node::onEnter();
  this->loadSkillsMenu();
  this->loadStaminaLabel();
  return;
}

// PORT: -[PROBattleSkillSelector loadBackground]  @ 0x001193bc
void PROBattleSkillSelector::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleSkillSelector loadSkillsMenu]  @ 0x00119444
void PROBattleSkillSelector::loadSkillsMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleSkillSelector loadStaminaLabel]  @ 0x00119738
void PROBattleSkillSelector::loadStaminaLabel()
{
    TODO_PORT();
}

// PORT: -[PROBattleSkillSelector skillSlotForSkillName:]  @ 0x00119880
ax::MenuItemImage* PROBattleSkillSelector::skillSlotForSkillName(const std::string& name0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleSkillSelector skillSlotChosen:]  @ 0x00119f90
void PROBattleSkillSelector::skillSlotChosen(ax::Object* chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattleSkillSelector loadBackMenu]  @ 0x0011a00c
void PROBattleSkillSelector::loadBackMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleSkillSelector backButtonPressed:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleSkillSelector::backButtonPressed(ax::Object* pressed0)
{
  return;
}

// PORT: -[PROBattleSkillSelector battleMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleMenu* PROBattleSkillSelector::battleMenu()
{
  auto IVar1 = this->getParent();
  return dynamic_cast<PROBattleMenu*>(IVar1);
}

// PORT: -[PROBattleSkillSelector battleScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleScene* PROBattleSkillSelector::battleScene()
{
  auto IVar1 = this->getParent();
  IVar1 = (IVar1)->getParent();
  return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleSkillSelector backMonsterSkills]  @ 0x0011a1cc
ax::ValueVector PROBattleSkillSelector::backMonsterSkills()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleSkillSelector getMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Menu* PROBattleSkillSelector::getMenu()
{
  return _skillsMenu;
}

}  // namespace mm
