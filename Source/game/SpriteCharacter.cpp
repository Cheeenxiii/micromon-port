#include "game/SpriteCharacter.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [s capitalizedString]: first letter upper case, the rest lower case.
std::string capitalized(const std::string& s)
{
    std::string r = lowercase(s);
    if (!r.empty())
        r[0] = (char)std::toupper((unsigned char)r[0]);
    return r;
}
}  // namespace

// PORT: -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:]  @ 0x000dc944
bool SpriteCharacter::initWithFileAndHorizontalMirrorAndDirection(const std::string& file0,
                                                                  bool mirror1,
                                                                  const std::string& direction2)
{
    if (!Node::init())
        return false;
    _file             = file0;
    _horizontalMirror = mirror1;
    _animation        = "Idle";
    // Port safety: the original stores the direction as is (nil would print "(null)" in frame names).
    _direction    = direction2.empty() ? "Down" : direction2;
    _idleInterval = 0.078f;
    _walkInterval = 0.078f;
    _runInterval  = 0.049f;
    _idleFrames = _walkFrames = _runFrames = 6.0f;
    _animationSuffix                       = "";
    loadCache();
    loadSprite();
    playAnimationAndForced(_animation, true);
    return true;
}

// PORT: -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:withAnimationSuffix:]  @ 0x000dcaa0
bool SpriteCharacter::initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(const std::string& file0,
                                                                                     bool mirror1,
                                                                                     const std::string& direction2,
                                                                                     const std::string& suffix3)
{
    if (!Node::init())
        return false;
    _file             = file0;
    _horizontalMirror = mirror1;
    _animation        = "Idle";
    _direction        = direction2.empty() ? "Down" : direction2;  // see above
    _idleInterval     = 0.078f;
    _walkInterval     = 0.078f;
    _runInterval      = 0.049f;
    _idleFrames       = 6.0f;
    if (lowercase(file0) == "vaithenpc")
        _idleFrames = 11.0f;  // only this variant of the init knows about it (as in the original)
    _walkFrames      = 6.0f;
    _runFrames       = 6.0f;
    _animationSuffix = suffix3;
    loadCache();
    loadSprite();
    playAnimationAndForced(_animation, true);
    return true;
}

// PORT: -[SpriteCharacter loadCache]  @ 0x000dcc40
void SpriteCharacter::loadCache()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile(nsformat("%@.plist", _file));
}

// PORT: -[SpriteCharacter loadSprite]  @ 0x000dccb0
void SpriteCharacter::loadSprite()
{
    if (_sprite)
    {
        _sprite->removeFromParentAndCleanup(true);
        _sprite = nullptr;
    }
    auto* cache      = SpriteFrameCache::getInstance();
    std::string name = nsformat("%@_%@_%@%@1.png", _file, _direction, _animation, _animationSuffix);
    auto* frame      = cache->getSpriteFrameByName(name);
    if (!frame && _direction == "Right")
    {
        // Port safety: there are no "Right" frames (they are the mirrored "Left" ones, see
        // getActionsForAnimation); cocos2d would assert here, so use the Left frame.
        frame = cache->getSpriteFrameByName(nsformat("%@_Left_%@%@1.png", _file, _animation, _animationSuffix));
    }
    if (!frame)
    {
        AXLOGW("SpriteCharacter: missing frame {}", name);
        return;
    }
    _sprite = Sprite::createWithSpriteFrame(frame);
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
}

// PORT: -[SpriteCharacter reloadWithFile:andDirection:]  @ 0x000dcdc0
void SpriteCharacter::reloadWithFileAndDirection(const std::string& file0, const std::string& direction1)
{
    _file = file0;
    loadCache();
    changeDirection("Down");
    loadSprite();
    changeDirection(direction1.empty() ? std::string("Down") : direction1);  // nil -> "Down"
}

// PORT: -[SpriteCharacter changeDirection:]  @ 0x000dcf1c
void SpriteCharacter::changeDirection(const std::string& direction0)
{
    if (lowercase(_direction) != lowercase(direction0))
    {
        _direction = capitalized(direction0);
        playAnimationAndForced(_animation, true);
    }
}

// PORT: -[SpriteCharacter playAnimation:andForced:]  @ 0x000dd0e4
void SpriteCharacter::playAnimationAndForced(const std::string& animation0, bool forced1)
{
    if (_animation != animation0 || forced1)
    {
        _animation = animation0;
        if (!_sprite)
            return;
        // PORT: the original just runs another action; the previous animation is stopped here by tag so
        // two frame animations never fight over the sprite.
        _sprite->stopActionByTag(kAnimationTag);
        if (auto* a = getActionsForAnimation(animation0))
        {
            auto* forever = RepeatForever::create(static_cast<ActionInterval*>(a));
            forever->setTag(kAnimationTag);
            _sprite->runAction(forever);
        }
    }
}

// PORT: -[SpriteCharacter getActionsForAnimation:]  @ 0x000dd1c8
// Returns the Animate action (the caller wraps it in a RepeatForever), or nullptr when no frame exists.
Action* SpriteCharacter::getActionsForAnimation(const std::string& animation0)
{
    if (_sprite)
        _sprite->setFlippedX(false);
    std::string dir  = _direction;
    std::string anim = animation0.empty() ? "Idle" : animation0;
    if (dir == "Right")
    {
        dir = "Left";
        if (_horizontalMirror && _sprite)
            _sprite->setFlippedX(true);
    }
    int frames     = 0;
    float interval = 0;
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
    auto add    = [&](int index) {
        // addObject:nil would raise in ObjC; missing frames are skipped.
        if (auto* f =
                cache->getSpriteFrameByName(nsformat("%@_%@_%@%@%d.png", _file, dir, anim, _animationSuffix, index)))
            list.pushBack(f);
    };
    // Forward pass 1..N.
    for (int i = 1; i <= frames; ++i)
        add(i);
    // Second pass: Walk/Run facing Left (also Right, mirrored) continue with frames N+1..2N, every other
    // animation plays back N..1 (ping-pong).
    const bool continues = (anim == "Walk" || anim == "Run") && dir == "Left";
    for (int i = 0, n = frames; n > 0; --n, ++i)
        add(continues ? frames + 1 + i : n);
    if (list.empty())
        return nullptr;
    return Animate::create(Animation::createWithSpriteFrames(list, interval));
}

// PORT: -[SpriteCharacter getAnimationName]
// PORT-AUTO
std::string SpriteCharacter::getAnimationName()
{
    auto IVar1 = std::string(_animation);
    return IVar1;
}

}  // namespace mm
