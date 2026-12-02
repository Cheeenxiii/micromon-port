#include "world/SpriteCharacter.h"

using namespace ax;

namespace mm
{
SpriteCharacter* SpriteCharacter::create(const std::string& file, bool horizontalMirror, const std::string& direction,
                                         const std::string& animationSuffix)
{
    auto* c = new SpriteCharacter();
    if (c->initWithFile(file, horizontalMirror, direction, animationSuffix))
    {
        c->autorelease();
        return c;
    }
    delete c;
    return nullptr;
}

// PORT: -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:withAnimationSuffix:]
bool SpriteCharacter::initWithFile(const std::string& file, bool horizontalMirror, const std::string& direction,
                                   const std::string& animationSuffix)
{
    if (!Node::init())
        return false;
    _file             = file;
    _horizontalMirror = horizontalMirror;
    _direction        = direction.empty() ? "Down" : direction;
    _animationSuffix  = animationSuffix;
    loadCache();
    loadSprite();
    return _sprite != nullptr;
}

// PORT: -[SpriteCharacter loadCache]
void SpriteCharacter::loadCache()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile(_file + ".plist");
}

// PORT: -[SpriteCharacter loadSprite]
void SpriteCharacter::loadSprite()
{
    // -[SpriteCharacter loadSprite]: first idle frame of the current direction.
    std::string dir = (_direction == "Right" && _horizontalMirror) ? "Left" : _direction;
    std::string name = fmt::format("{}_{}_Idle{}1.png", _file, dir, _animationSuffix);
    auto* frame      = SpriteFrameCache::getInstance()->getSpriteFrameByName(name);
    if (!frame)
    {
        AXLOGW("SpriteCharacter: missing frame {}", name);
        return;
    }
    _sprite = Sprite::createWithSpriteFrame(frame);
    _sprite->setFlippedX(_direction == "Right" && _horizontalMirror);
    addChild(_sprite);
    playAnimation("Idle", true);
}

// PORT: -[SpriteCharacter getActionsForAnimation:]
Action* SpriteCharacter::actionForAnimation(const std::string& animation)
{
    // -[SpriteCharacter getActionsForAnimation:]
    std::string dir = _direction;
    _sprite->setFlippedX(false);
    if (dir == "Right" && _horizontalMirror)
    {
        dir = "Left";
        _sprite->setFlippedX(true);
    }
    int frames     = 0;
    float interval = 0;
    if (animation == "Idle")
        frames = _idleFrames, interval = _idleInterval;
    else if (animation == "Walk")
        frames = _walkFrames, interval = _walkInterval;
    else if (animation == "Run")
        frames = _runFrames, interval = _runInterval;

    std::string anim = animation;
    if (_file == "b002npc" && anim == "Run")  // this NPC has no run frames
        anim = "Walk";

    Vector<SpriteFrame*> list;
    auto* cache = SpriteFrameCache::getInstance();
    for (int i = 1; i <= frames; ++i)
    {
        auto* f = cache->getSpriteFrameByName(fmt::format("{}_{}_{}{}{}.png", _file, dir, anim, _animationSuffix, i));
        if (f)
            list.pushBack(f);
    }
    if (list.empty())
        return nullptr;
    auto* a = RepeatForever::create(Animate::create(Animation::createWithSpriteFrames(list, interval)));
    a->setTag(kAnimationTag);
    return a;
}

// PORT: -[SpriteCharacter playAnimation:andForced:]
void SpriteCharacter::playAnimation(const std::string& animation, bool forced)
{
    if (!_sprite || (!forced && animation == _animation))
        return;
    _animation = animation;
    _sprite->stopActionByTag(kAnimationTag);
    if (auto* a = actionForAnimation(animation))
        _sprite->runAction(a);
}

// PORT: -[SpriteCharacter changeDirection:]
void SpriteCharacter::changeDirection(const std::string& direction)
{
    if (direction == _direction)
        return;
    _direction = direction;
    playAnimation(_animation.empty() ? "Idle" : _animation, true);
}
}  // namespace mm
