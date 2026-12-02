#include "game/DataScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[DataScreen init]  @ 0x0019905c
bool DataScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[DataScreen shouldCallSupport]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DataScreen::shouldCallSupport()
{
  this->unschedule("shouldCallSupport");
  _callSupport = 1;
  return;
}

// PORT: -[DataScreen onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DataScreen::onEnter()
{
  ax::Layer::onEnter();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setGameState(1);
  return;
}

// PORT: -[DataScreen loadBG]  @ 0x001991b0
void DataScreen::loadBG()
{
    TODO_PORT();
}

// PORT: -[DataScreen loadButtons]  @ 0x00199434
void DataScreen::loadButtons()
{
    TODO_PORT();
}

// PORT: -[DataScreen newGameWarning]  @ 0x0019a224
void DataScreen::newGameWarning()
{
    TODO_PORT();
}

// PORT: -[DataScreen newGame]  @ 0x0019a53c
void DataScreen::newGame()
{
    TODO_PORT();
}

// PORT: -[DataScreen yesNew]  @ 0x0019a8c0
void DataScreen::yesNew()
{
    TODO_PORT();
}

// PORT: -[DataScreen noNew]  @ 0x0019a9d8
void DataScreen::noNew()
{
    TODO_PORT();
}

// PORT: -[DataScreen loadGame]  @ 0x0019aa84
void DataScreen::loadGame()
{
    TODO_PORT();
}

// PORT: +[DataScreen scene]  @ 0x0019900c
ax::Scene* DataScreen::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
