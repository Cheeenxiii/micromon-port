#include "game/PROBattleBuyLegendaryMissingDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuyLegendaryMissingDialog init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleBuyLegendaryMissingDialog::init()
{
  if (!ax::Layer::init())
    return false;
  {
    this->loadDialog();
    this->loadMenu();
  }
  return true;
}

// PORT: -[PROBattleBuyLegendaryMissingDialog loadDialog]  @ 0x001bbd38
void PROBattleBuyLegendaryMissingDialog::loadDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendaryMissingDialog loadMenu]  @ 0x001bbe90
void PROBattleBuyLegendaryMissingDialog::loadMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendaryMissingDialog yesPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleBuyLegendaryMissingDialog::yesPressed()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("UI Select Option.wav"));
  return;
}

// PORT: -[PROBattleBuyLegendaryMissingDialog noPressed]  @ 0x001bc044
void PROBattleBuyLegendaryMissingDialog::noPressed()
{
    TODO_PORT();
}

}  // namespace mm
