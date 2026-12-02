#include "game/MicroWheelRewarder.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelRewarder initWithReward:andData:]  @ 0x001c5700
bool MicroWheelRewarder::initWithRewardAndData(const ax::ValueVector& reward0, const ax::ValueMap& data1)
{
    TODO_PORT(); return {};
}

// PORT: -[MicroWheelRewarder onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelRewarder::onEnter()
{
  ax::Layer::onEnter();
  return;
}

// PORT: -[MicroWheelRewarder loadPlatform]  @ 0x001c584c
void MicroWheelRewarder::loadPlatform()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder loadEgg]  @ 0x001c5950
void MicroWheelRewarder::loadEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder sound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelRewarder::sound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("CaptureJiggle.wav"));
  return;
}

// PORT: -[MicroWheelRewarder show]  @ 0x001c5c10
void MicroWheelRewarder::show()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder breakEgg]  @ 0x001c5cc8
void MicroWheelRewarder::breakEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder spawnMonster]  @ 0x001c5d9c
void MicroWheelRewarder::spawnMonster()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder loadMonster]  @ 0x001c6008
void MicroWheelRewarder::loadMonster()
{
    TODO_PORT();
}

// PORT: -[MicroWheelRewarder getRewardName]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string MicroWheelRewarder::getRewardName()
{
  return _reward;
}

}  // namespace mm
