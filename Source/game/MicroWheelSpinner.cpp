#include "game/MicroWheelSpinner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelSpinner initWithRewards:]  @ 0x001c5028
bool MicroWheelSpinner::initWithRewards(const ax::ValueVector& rewards0)
{
    TODO_PORT(); return {};
}

// PORT: -[MicroWheelSpinner onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelSpinner::onEnter()
{
  ax::Layer::onEnter();
  return;
}

// PORT: -[MicroWheelSpinner loadTextures]  @ 0x001c5138
void MicroWheelSpinner::loadTextures()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSpinner loadDisplay]  @ 0x001c52a8
void MicroWheelSpinner::loadDisplay()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSpinner spin]  @ 0x001c5348
void MicroWheelSpinner::spin()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSpinner slowDownWithReward:]  @ 0x001c5500
void MicroWheelSpinner::slowDownWithReward(const ax::ValueVector& reward0)
{
    TODO_PORT();
}

// PORT: -[MicroWheelSpinner stop]  @ 0x001c5554
void MicroWheelSpinner::stop()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSpinner getChosenReward]  @ 0x001c5660
ax::ValueVector MicroWheelSpinner::getChosenReward()
{
    TODO_PORT(); return {};
}

}  // namespace mm
