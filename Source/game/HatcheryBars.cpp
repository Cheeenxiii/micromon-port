#include "game/HatcheryBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryBars init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool HatcheryBars::init()
{
  if (!ax::Layer::init())
    return false;
  {
    this->loadBars();
    this->loadLabels();
  }
  return true;
}

// PORT: -[HatcheryBars loadBars]  @ 0x0013f770
void HatcheryBars::loadBars()
{
    TODO_PORT();
}

// PORT: -[HatcheryBars loadLabels]  @ 0x0013f8e4
void HatcheryBars::loadLabels()
{
    TODO_PORT();
}

}  // namespace mm
