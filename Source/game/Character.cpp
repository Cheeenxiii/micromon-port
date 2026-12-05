#include "game/Character.h"

using namespace ax;

namespace mm
{
// PORT: -[Character init]  @ 0x000b03c8
bool Character::init()
{
    if (!Layer::init())
        return false;
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Blue.plist");
    _sprite = Sprite::createWithSpriteFrameName("Blue_Down_Idle1.png");
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 12; ++i)
        frames.pushBack(SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("Blue_Down_Idle%d.png", i)));
    _sprite->runAction(RepeatForever::create(Animate::create(Animation::createWithSpriteFrames(frames, 0.03f))));
    _direction = 2;
    return true;
}

// PORT: -[Character changeDirection:]  @ 0x000b05f0
void Character::changeDirection(int direction0)
{
    if (_direction == direction0)
        return;
    _direction = direction0;
    // Directions are numpad keys: 2 down, 4 left, 6 right, 8 up. Right is the left animation mirrored.
    const char* format = nullptr;
    float delay        = 0.09f;
    switch (direction0)
    {
    case 2:
        format = "Blue_Down_Idle%d.png";
        delay  = 0.03f;  // the down idle keeps the faster speed set in init
        break;
    case 4:
        _sprite->setFlippedX(false);
        format = "Blue_Left_Idle%d.png";
        break;
    case 6:
        _sprite->setFlippedX(true);
        format = "Blue_Left_Idle%d.png";
        break;
    case 8:
        _sprite->setFlippedX(false);
        format = "Blue_Up_Idle%d.png";
        break;
    default:
        return;
    }
    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 12; ++i)
        frames.pushBack(SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat(format, i)));
    // The old animation is not stopped: the new RepeatForever runs on top of it, as in the original.
    _sprite->runAction(RepeatForever::create(Animate::create(Animation::createWithSpriteFrames(frames, delay))));
}

// PORT: -[Character getFrontRect]  @ 0x000b0a60
ax::Rect Character::getFrontRect()
{
    // A thin strip just outside the 45x50 body, on the side the character faces.
    const Vec2 p = getPosition();
    switch (_direction)
    {
    case 2:
        return Rect(p.x - 22.5f, p.y - 25 - 4 - 5, 45, 4);
    case 4:
        return Rect(p.x - 22.5f - 4, p.y - 25, 4, 50);
    case 6:
        return Rect(p.x + 22.5f - 6, p.y - 25, 4, 50);
    case 8:
        return Rect(p.x - 22.5f, p.y + 25, 45, 4);
    }
    return Rect();  // the original returns an uninitialised rect here
}

// PORT: -[Character getFurtherFrontRect]  @ 0x000b0bdc
ax::Rect Character::getFurtherFrontRect()
{
    const Vec2 p = getPosition();
    switch (_direction)
    {
    case 2:
        return Rect(p.x - 22.5f, p.y - 25 - 9 - 5, 45, 9);
    case 4:
        return Rect(p.x - 22.5f - 9, p.y - 25, 9, 50);
    case 6:
        return Rect(p.x + 22.5f - 6, p.y - 25, 9, 50);
    case 8:
        return Rect(p.x - 22.5f, p.y + 25, 45, 9);
    }
    return Rect();  // the original returns an uninitialised rect here
}

// PORT: -[Character getCollisionRect]  @ 0x000b0d58
ax::Rect Character::getCollisionRect()
{
    const Vec2 p = getPosition();
    return Rect(p.x - 20, p.y - 22.5f, 40, 33);
}

// PORT: -[Character getOppositeDirection]  @ 0x000b0ddc
std::string Character::getOppositeDirection()
{
    switch (_direction)
    {
    case 2:
        return "Up";
    case 4:
        return "Right";
    case 6:
        return "Left";
    case 8:
        return "Down";
    }
    return "ERROR";
}

}  // namespace mm
