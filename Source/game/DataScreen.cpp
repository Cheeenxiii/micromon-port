#include "game/DataScreen.h"

using namespace ax;

namespace mm
{
// PORT: -[DataScreen init]  @ 0x0019905c
bool DataScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[DataScreen shouldCallSupport]  @ 0x0019911c
void DataScreen::shouldCallSupport()
{
    TODO_PORT();
}

// PORT: -[DataScreen onEnter]  @ 0x00199154
void DataScreen::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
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
