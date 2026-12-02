#include "game/Player.h"

#include "game/GameData.h"
#include "game/SpriteCharacter.h"

using namespace ax;

namespace mm
{
// PORT: -[Player init]  @ 0x000d4654
bool Player::init()
{
    if (!Node::init())
        return false;
    _stamina   = 100.0f;
    _rightFeet = false;
    _base      = Node::create();
    _base->setPosition(Vec2::ZERO);
    addChild(_base, 0);
    loadSprite();
    _usingIPad = false;  // the port always uses the iPhone layout
    return true;
}

// PORT: -[Player loadSprite]  @ 0x000d4764
void Player::loadSprite()
{
    // TODO_PORT: low-quality texture format, vehicles, and the rest of the method.
    unschedule("loadSprite");
    std::string direction = "Down";
    if (_sprite)
    {
        direction = _sprite->direction();
        _sprite->removeFromParentAndCleanup(true);
        _sprite = nullptr;
    }
    auto* gd              = GameData::sharedData();
    const auto& avatars   = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
    std::string avatarKey = gd->usingVehicle() ? "Vehicle" : at(gd->playerData(), "CurrentAvatar").asString();
    std::string file      = at(asMap(at(avatars, avatarKey)), "File").asString();
    _sprite               = mm::create<SpriteCharacter>([&](SpriteCharacter* s) {
        return s->initWithFileAndHorizontalMirrorAndDirection(file, true, direction);
    });
    if (_sprite)
        addChild(_sprite, 1);
}

// PORT: -[Player changeDirection:]  @ 0x000d4a20
void Player::changeDirection(const std::string& direction0)
{
    if (_sprite)
        _sprite->changeDirection(direction0);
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
void Player::displayEmotion(const std::string& emotion0)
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
