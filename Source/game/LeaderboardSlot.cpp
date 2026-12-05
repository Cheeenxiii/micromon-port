#include "game/LeaderboardSlot.h"

using namespace ax;

namespace mm
{
// PORT: -[LeaderboardSlot initForIndex:]  @ 0x001c62e8
bool LeaderboardSlot::initForIndex(int index0)
{
    if (!ax::Node::init())
        return false;
    _leaderboardIndex = index0;
    return true;
}

// PORT: -[LeaderboardSlot loadSlot]  @ 0x001c6328
// The original is empty: the slot never gets any content.
void LeaderboardSlot::loadSlot() {}

}  // namespace mm
