#include "game/Reboot.h"

using namespace ax;

namespace mm
{
// PORT: -[Reboot init]  @ 0x00018ff4
bool Reboot::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Reboot ccTouchesEnded:withEvent:]  @ 0x0001952c
void Reboot::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Reboot doStuff]  @ 0x000195c0
void Reboot::doStuff()
{
    TODO_PORT();
}

// PORT: -[Reboot finish]  @ 0x000196d0
void Reboot::finish()
{
    TODO_PORT();
}

// PORT: -[Reboot allowTap]  @ 0x0001993c
void Reboot::allowTap()
{
    TODO_PORT();
}

// PORT: -[Reboot sound]  @ 0x00019974
void Reboot::sound()
{
    TODO_PORT();
}

// PORT: -[Reboot change]  @ 0x000199b4
void Reboot::change()
{
    TODO_PORT();
}

// PORT: +[Reboot scene]  @ 0x00018fa4
ax::Scene* Reboot::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
