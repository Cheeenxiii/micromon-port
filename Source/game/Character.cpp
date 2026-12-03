#include "game/Character.h"

using namespace ax;

namespace mm
{
// PORT: -[Character init]  @ 0x000b03c8
bool Character::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Character changeDirection:]  @ 0x000b05f0
void Character::changeDirection(int direction0)
{
    TODO_PORT();
}

// PORT: -[Character getFrontRect]  @ 0x000b0a60
ax::Rect Character::getFrontRect()
{
    TODO_PORT();
    return {};
}

// PORT: -[Character getFurtherFrontRect]  @ 0x000b0bdc
ax::Rect Character::getFurtherFrontRect()
{
    TODO_PORT();
    return {};
}

// PORT: -[Character getCollisionRect]  @ 0x000b0d58
ax::Rect Character::getCollisionRect()
{
    TODO_PORT();
    return {};
}

// PORT: -[Character getOppositeDirection]  @ 0x000b0ddc
std::string Character::getOppositeDirection()
{
    TODO_PORT();
    return {};
}

}  // namespace mm
