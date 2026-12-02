#include "game/PROBattlePartyIndicator.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattlePartyIndicator init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattlePartyIndicator::init()
{
  if (!ax::Node::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadBackground();
  }
  return true;
}

// PORT: -[PROBattlePartyIndicator loadBackground]  @ 0x00122460
void PROBattlePartyIndicator::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattlePartyIndicator refreshWithSlots:andAlive:]  @ 0x001224f0
void PROBattlePartyIndicator::refreshWithSlotsAndAlive(int slots0, int alive1)
{
    TODO_PORT();
}

}  // namespace mm
