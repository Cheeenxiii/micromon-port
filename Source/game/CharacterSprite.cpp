#include "game/CharacterSprite.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CharacterSprite initWithFile:andDirection:]  @ 0x000d5508
bool CharacterSprite::initWithFileAndDirection(const std::string& file0, const std::string& direction1)
{
    if (!ax::Node::init())
        return false;
    _file      = file0;
    _direction = direction1;
    loadVariables();
    loadCache();
    loadSprite();
    schedule([this](float) { updateAnimation(); }, 0.01f, "updateAnimation");
    return true;
}

// PORT: -[CharacterSprite loadVariables]  @ 0x000d55b8
void CharacterSprite::loadVariables()
{
    _animation = "Idle";
    _animFrame = 1;
    _animTimer = 0.0f;
}

// PORT: -[CharacterSprite loadCache]  @ 0x000d55f4
void CharacterSprite::loadCache()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile(nsformat("%@.plist", _file));
}

// PORT: -[CharacterSprite loadSprite]  @ 0x000d5664
void CharacterSprite::loadSprite()
{
    auto* frame = SpriteFrameCache::getInstance()->getSpriteFrameByName(getCurrentFrameName());
    _sprite     = Sprite::createWithSpriteFrame(frame);
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
}

// PORT: -[CharacterSprite updateAnimation]  @ 0x000d5718
void CharacterSprite::updateAnimation()
{
    _animTimer += 0.01f;
    if (getCurrentAnimationInterval() <= _animTimer)
    {
        _animTimer = 0.0f;
        int f      = _animFrame++;
        if (getCurrentAnimationFrames() <= f)
            _animFrame = 1;
        refreshAnimation();
    }
}

// PORT: -[CharacterSprite refreshAnimation]  @ 0x000d57c8
void CharacterSprite::refreshAnimation()
{
    if (!_sprite)
        return;
    auto* frame = SpriteFrameCache::getInstance()->getSpriteFrameByName(getCurrentFrameName());
    if (frame)
        _sprite->setSpriteFrame(frame);
}

// PORT: -[CharacterSprite changeDirection:]  @ 0x000d5838
void CharacterSprite::changeDirection(const std::string& direction0)
{
    _direction = direction0;
    refreshAnimation();
}

// PORT: -[CharacterSprite getCurrentFrameName]  @ 0x000d5858
std::string CharacterSprite::getCurrentFrameName()
{
    if (_sprite)
        _sprite->setFlippedX(false);
    std::string dir = _direction;
    if (dir == "Right")
    {
        // Right-facing frames are the Left frames mirrored.
        if (_sprite)
            _sprite->setFlippedX(true);
        dir = "Left";
    }
    return nsformat("%@_%@_%@%d.png", _file, dir, _animation, _animFrame);
}

// PORT: -[CharacterSprite getCurrentAnimationInterval]  @ 0x000d5948
float CharacterSprite::getCurrentAnimationInterval()
{
    return 0.03f;
}

// PORT: -[CharacterSprite getCurrentAnimationFrames]  @ 0x000d5954
int CharacterSprite::getCurrentAnimationFrames()
{
    return 7;
}

}  // namespace mm
