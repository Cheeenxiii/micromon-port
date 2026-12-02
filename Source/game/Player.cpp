#include "game/Player.h"

using namespace ax;

namespace mm
{
// PORT: -[Player init]  @ 0x000d4654
bool Player::init()
{
    TODO_PORT(); return ax::Node::init();
}

// PORT: -[Player loadSprite]  @ 0x000d4764
void Player::loadSprite()
{
    TODO_PORT();
}

// PORT: -[Player changeDirection:]  @ 0x000d4a20
void Player::changeDirection(const std::string& direction0)
{
    TODO_PORT();
}

// PORT: -[Player getFrontRect]  @ 0x000d4a40
ax::Rect Player::getFrontRect()
{
    TODO_PORT(); return {};
}

// PORT: -[Player getOppositeDirection]  @ 0x000d4d98
std::string Player::getOppositeDirection()
{
    TODO_PORT(); return {};
}

// PORT: -[Player displayEmotion:]  @ 0x000d4e78
void Player::displayEmotion(ax::Object* emotion0)
{
    TODO_PORT();
}

// PORT: -[Player vehicleExplosion]  @ 0x000d4fe0
void Player::vehicleExplosion()
{
    TODO_PORT();
}

// PORT: -[Player showGrassParticleWithIndex:]  @ 0x000d5204
void Player::showGrassParticleWithIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[Player killSprite:]  @ 0x000d541c
void Player::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[Player killGrassParticleSprite]  @ 0x000d5430
void Player::killGrassParticleSprite()
{
    TODO_PORT();
}

}  // namespace mm
