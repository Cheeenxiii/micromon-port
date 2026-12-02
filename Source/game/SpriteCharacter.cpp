#include "game/SpriteCharacter.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:]
bool SpriteCharacter::initWithFileAndHorizontalMirrorAndDirection(const std::string& file0, bool mirror1,
                                                                  const std::string& direction2)
{
    return initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(file0, mirror1, direction2, "");
}

// PORT: -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:withAnimationSuffix:]
bool SpriteCharacter::initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(const std::string& file0,
                                                                                     bool mirror1,
                                                                                     const std::string& direction2,
                                                                                     const std::string& suffix3)
{
    // TODO_PORT: per-file frame counts (some NPCs use 11 idle frames) not ported.
    if (!Node::init())
        return false;
    _file             = file0;
    _horizontalMirror = mirror1;
    _direction        = direction2.empty() ? "Down" : direction2;
    _animationSuffix  = suffix3;
    _idleInterval     = 0.078f;
    _walkInterval     = 0.078f;
    _runInterval      = 0.049f;
    _idleFrames = _walkFrames = _runFrames = 6.0f;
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
    // TODO_PORT: verify against the original (only the frame name format was read).
    std::string dir  = (_direction == "Right" && _horizontalMirror) ? "Left" : _direction;
    std::string name = nsformat("%@_%@_%@%@1.png", _file, dir, "Idle", _animationSuffix);
    auto* frame      = SpriteFrameCache::getInstance()->getSpriteFrameByName(name);
    if (!frame)
    {
        AXLOGW("SpriteCharacter: missing frame {}", name);
        return;
    }
    _sprite = Sprite::createWithSpriteFrame(frame);
    _sprite->setFlippedX(_direction == "Right" && _horizontalMirror);
    addChild(_sprite);
    playAnimationAndForced("Idle", true);
}

// PORT: -[SpriteCharacter reloadWithFile:andDirection:]  @ 0x000dcdc0
void SpriteCharacter::reloadWithFileAndDirection(const std::string& file0, const std::string& direction1)
{
    TODO_PORT();
}

// PORT: -[SpriteCharacter changeDirection:]
void SpriteCharacter::changeDirection(const std::string& direction0)
{
    // TODO_PORT: verify against the original (behaviour inferred from callers).
    if (direction0 == _direction)
        return;
    _direction = direction0;
    playAnimationAndForced(_animation.empty() ? "Idle" : _animation, true);
}

// PORT: -[SpriteCharacter playAnimation:andForced:]
void SpriteCharacter::playAnimationAndForced(const std::string& animation0, bool forced1)
{
    // TODO_PORT: verify against the original (behaviour inferred from callers).
    if (!_sprite || (!forced1 && animation0 == _animation))
        return;
    _animation = animation0;
    _sprite->stopActionByTag(kAnimationTag);
    if (auto* a = getActionsForAnimation(animation0))
        _sprite->runAction(a);
}

// PORT: -[SpriteCharacter getActionsForAnimation:]  @ 0x000dd2c4
Action* SpriteCharacter::getActionsForAnimation(const std::string& animation0)
{
    std::string dir = _direction;
    _sprite->setFlippedX(false);
    if (dir == "Right")
    {
        dir = "Left";
        if (_horizontalMirror)
            _sprite->setFlippedX(true);
    }
    std::string anim = animation0.empty() ? "Idle" : animation0;
    int frames       = 0;
    float interval   = 0;
    if (anim == "Idle")
        frames = static_cast<int>(_idleFrames), interval = _idleInterval;
    else if (anim == "Walk")
        frames = static_cast<int>(_walkFrames), interval = _walkInterval;
    else if (anim == "Run")
        frames = static_cast<int>(_runFrames), interval = _runInterval;
    if (lowercase(_file) == "b002npc" && lowercase(_animation) == "run")
        anim = "Walk";  // this NPC has no run frames

    Vector<SpriteFrame*> list;
    auto* cache = SpriteFrameCache::getInstance();
    for (int i = 1; i <= frames; ++i)
        if (auto* f = cache->getSpriteFrameByName(nsformat("%@_%@_%@%@%d.png", _file, dir, anim, _animationSuffix, i)))
            list.pushBack(f);
    if (list.empty())
        return nullptr;
    auto* a = RepeatForever::create(Animate::create(Animation::createWithSpriteFrames(list, interval)));
    a->setTag(kAnimationTag);
    return a;
}

// PORT: -[SpriteCharacter getAnimationName]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string SpriteCharacter::getAnimationName()
{
  auto IVar1 = std::string(_animation);
  return IVar1;
}

}  // namespace mm
