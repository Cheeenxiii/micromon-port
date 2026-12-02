#include "game/PROBattleChipsCurrencies.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleChipsCurrencies init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleChipsCurrencies::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadBackground();
    this->loadButton();
    this->loadLabels();
    this->updateLabels();
  }
  return true;
}

// PORT: -[PROBattleChipsCurrencies loadBackground]  @ 0x001bd0f0
void PROBattleChipsCurrencies::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleChipsCurrencies loadButton]  @ 0x001bd66c
void PROBattleChipsCurrencies::loadButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleChipsCurrencies loadLabels]  @ 0x001bd780
void PROBattleChipsCurrencies::loadLabels()
{
    TODO_PORT();
}

// PORT: -[PROBattleChipsCurrencies updateLabels]  @ 0x001bd8d0
void PROBattleChipsCurrencies::updateLabels()
{
    TODO_PORT();
}

// PORT: -[PROBattleChipsCurrencies plusPressed]  @ 0x001bd9ac
void PROBattleChipsCurrencies::plusPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleChipsCurrencies disable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleChipsCurrencies::disable()
{
  (_plus)->setEnabled(0);
  return;
}

// PORT: -[PROBattleChipsCurrencies enable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleChipsCurrencies::enable()
{
  (_plus)->setEnabled(1);
  return;
}

}  // namespace mm
