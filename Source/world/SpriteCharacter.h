#pragma once
// Port of SpriteCharacter (CCNode): an animated overworld character.
//
// Frames come from "<file>.plist" and are named
// "<file>_<Direction>_<Animation><suffix><n>.png" (e.g. Player_Down_Walk3.png).
// "Right" uses the "Left" frames mirrored when horizontalMirror is set.
// Timings from -[SpriteCharacter initWithFile:...]: idle/walk 0.078 s, run 0.049 s,
// 6 frames each.

#include "axmol.h"

#include <string>

namespace mm
{
class SpriteCharacter : public ax::Node
{
public:
    static SpriteCharacter* create(const std::string& file, bool horizontalMirror, const std::string& direction,
                                   const std::string& animationSuffix = "");

    bool initWithFile(const std::string& file, bool horizontalMirror, const std::string& direction,
                      const std::string& animationSuffix);

    void changeDirection(const std::string& direction);
    void playAnimation(const std::string& animation, bool forced);

    const std::string& direction() const { return _direction; }
    const std::string& animation() const { return _animation; }
    ax::Sprite* sprite() const { return _sprite; }

private:
    void loadCache();
    void loadSprite();
    ax::Action* actionForAnimation(const std::string& animation);

    ax::Sprite* _sprite = nullptr;
    std::string _file, _direction = "Down", _animation, _animationSuffix;
    bool _horizontalMirror = false;
    float _idleInterval = 0.078f, _walkInterval = 0.078f, _runInterval = 0.049f;
    int _idleFrames = 6, _walkFrames = 6, _runFrames = 6;
    static constexpr int kAnimationTag = 0x51;
};
}  // namespace mm
