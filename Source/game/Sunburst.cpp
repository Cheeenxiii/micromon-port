#include "game/Sunburst.h"

using namespace ax;

namespace mm
{
// PORT: -[Sunburst init]  @ 0x001c1cf0
bool Sunburst::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Sunburst initWithScaling:]  @ 0x001c1d48
bool Sunburst::initWithScaling(float scaling0)
{
    TODO_PORT(); return {};
}

// PORT: -[Sunburst loadSprite]  @ 0x001c1da8
void Sunburst::loadSprite()
{
    TODO_PORT();
}

// PORT: -[Sunburst getBase]  @ 0x001c1ffc
ax::Object* Sunburst::getBase()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
