#include "game/RewardBox.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[RewardBox initWithRewardID:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool RewardBox::initWithRewardID(int id0)
{
  if (!ax::Node::init())
    return false;
  {
    _rewardID = id0;
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->load();
  }
  return true;
}

// PORT: -[RewardBox load]  @ 0x00039788
void RewardBox::load()
{
    TODO_PORT();
}

// PORT: -[RewardBox canClaim]  @ 0x00039df4
bool RewardBox::canClaim()
{
    TODO_PORT(); return {};
}

// PORT: -[RewardBox buttonPressed]  @ 0x00039e9c
void RewardBox::buttonPressed()
{
    TODO_PORT();
}

// PORT: -[RewardBox enable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void RewardBox::enable()
{
  (_button)->setEnabled(1);
  return;
}

// PORT: -[RewardBox disable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void RewardBox::disable()
{
  (_button)->setEnabled(0);
  return;
}

}  // namespace mm
