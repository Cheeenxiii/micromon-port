#include "game/MicroWheelJackpot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelJackpot initWithMonsters:andInitialLevel:andInitialGrowth:]  @ 0x001c2038
bool MicroWheelJackpot::initWithMonstersAndInitialLevelAndInitialGrowth(const ax::ValueVector& monsters0,
                                                                        int level1,
                                                                        int growth2)
{
    TODO_PORT();
    return {};
}

// PORT: -[MicroWheelJackpot reloadWithMonsters:]  @ 0x001c2134
void MicroWheelJackpot::reloadWithMonsters(const ax::ValueVector& monsters0)
{
    TODO_PORT();
}

// PORT: -[MicroWheelJackpot reloadWithMonsters:withEnterAnimation:]  @ 0x001c21a0
void MicroWheelJackpot::reloadWithMonstersWithEnterAnimation(const ax::ValueVector& monsters0, bool animation1)
{
    TODO_PORT();
}

// PORT: -[MicroWheelJackpot onEnter]
// PORT-AUTO
void MicroWheelJackpot::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelJackpot loadHeader]  @ 0x001c2244
void MicroWheelJackpot::loadHeader()
{
    TODO_PORT();
}

// PORT: -[MicroWheelJackpot loadSlots]
// PORT-AUTO
void MicroWheelJackpot::loadSlots()
{
    this->loadSlotsWithEnterAnimation(0);
    return;
}

// PORT: -[MicroWheelJackpot loadSlotsWithEnterAnimation:]  @ 0x001c2310
void MicroWheelJackpot::loadSlotsWithEnterAnimation(bool animation0)
{
    TODO_PORT();
}

}  // namespace mm
