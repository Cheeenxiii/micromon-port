#include "game/PROBattleChips.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleChips initWithChanceForA:andChanceForB:andCategory:]  @ 0x001b7f78
bool PROBattleChips::initWithChanceForAAndChanceForBAndCategory(float a0, float b1, const std::string& category2)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleChips onEnter]  @ 0x001b8130
void PROBattleChips::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[PROBattleChips loadBackground]  @ 0x001b822c
void PROBattleChips::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips loadSlots]  @ 0x001b862c
void PROBattleChips::loadSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips loadCurrencies]  @ 0x001b9404
void PROBattleChips::loadCurrencies()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips loadBackButton]  @ 0x001b94bc
void PROBattleChips::loadBackButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips loadChances]  @ 0x001b9634
void PROBattleChips::loadChances()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips slotPressed:]  @ 0x001b9728
void PROBattleChips::slotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleChips useChipButtonPressed:]  @ 0x001b97b4
void PROBattleChips::useChipButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleChips getChipButtonPressed:]  @ 0x001b9ab4
void PROBattleChips::getChipButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleChips backButtonPressed]  @ 0x001b9c90
void PROBattleChips::backButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips showNotEnoughGoldDialog]  @ 0x001b9cf4
void PROBattleChips::showNotEnoughGoldDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips dismissNotEnoughGoldDialog]  @ 0x001b9fd0
void PROBattleChips::dismissNotEnoughGoldDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips showNotEnoughDiamondsDialog]  @ 0x001ba0f8
void PROBattleChips::showNotEnoughDiamondsDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips yesGetMoreDiamonds]  @ 0x001ba454
void PROBattleChips::yesGetMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips noGetMoreDiamonds]  @ 0x001ba520
void PROBattleChips::noGetMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips dismissNotEnoughDiamondsDialog]  @ 0x001ba5b0
void PROBattleChips::dismissNotEnoughDiamondsDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips battleScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleScene* PROBattleChips::battleScene()
{
  auto IVar1 = this->getParent();
  return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleChips showErrorSprite]  @ 0x001ba6b4
void PROBattleChips::showErrorSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips killErrorSprite]  @ 0x001baabc
void PROBattleChips::killErrorSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips randomizeChanceLabels]  @ 0x001bac00
void PROBattleChips::randomizeChanceLabels()
{
    TODO_PORT();
}

// PORT: -[PROBattleChips ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleChips::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
  if (_errorSprite == 0) {
    return;
  }
  this->killErrorSprite();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setMenuToEnabledValue(_slotsMenu, '\x01');
  return;
}

}  // namespace mm
