#include "game/PROBattleLoot.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleLoot init]  @ 0x00124d74
bool PROBattleLoot::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[PROBattleLoot onEnter]  @ 0x00124dfc
void PROBattleLoot::onEnter()
{
    TODO_PORT();
    ax::Node::onEnter();
}

// PORT: -[PROBattleLoot reportTimesUsedGreed:]  @ 0x00124e50
void PROBattleLoot::reportTimesUsedGreed(int greed0)
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot loadBackground]  @ 0x00124e78
void PROBattleLoot::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot loadBox]  @ 0x00124f2c
void PROBattleLoot::loadBox()
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot loadItems:]  @ 0x00124fe8
void PROBattleLoot::loadItems(const ax::ValueVector& items0)
{
    TODO_PORT();
}

// PORT: -[PROBattleLoot lootSlotForItem:]  @ 0x00125204
ax::ValueVector PROBattleLoot::lootSlotForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleLoot giveItemsToPlayer:]  @ 0x0012549c
void PROBattleLoot::giveItemsToPlayer(ax::Object* player0)
{
    TODO_PORT();
}

}  // namespace mm
