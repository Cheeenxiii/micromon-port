#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SpriteCharacter : public ax::Node
{
public:
    SpriteCharacter()           = default;
    ~SpriteCharacter() override = default;

    bool initWithFileAndHorizontalMirrorAndDirection(
        const std::string& file0,
        bool mirror1,
        const std::string& direction2);  // -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:]
    bool initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(
        const std::string& file0,
        bool mirror1,
        const std::string& direction2,
        const std::string&
            suffix3);   // -[SpriteCharacter initWithFile:andHorizontalMirror:andDirection:withAnimationSuffix:]
    void loadCache();   // -[SpriteCharacter loadCache]
    void loadSprite();  // -[SpriteCharacter loadSprite]
    void reloadWithFileAndDirection(const std::string& file0,
                                    const std::string& direction1);  // -[SpriteCharacter reloadWithFile:andDirection:]
    void changeDirection(const std::string& direction0);             // -[SpriteCharacter changeDirection:]
    void playAnimationAndForced(const std::string& animation0,
                                bool forced1);                          // -[SpriteCharacter playAnimation:andForced:]
    ax::Action* getActionsForAnimation(const std::string& animation0);  // -[SpriteCharacter getActionsForAnimation:]
    std::string getAnimationName();                                     // -[SpriteCharacter getAnimationName]
    std::string& direction() { return _direction; }  // PORT: -[SpriteCharacter direction] (generated)
    const std::string& direction() const { return _direction; }
    void setDirection(const std::string& v) { _direction = v; }  // PORT: -[SpriteCharacter setDirection:] (generated)
    ax::Sprite* sprite() const { return _sprite; }               // PORT: -[SpriteCharacter sprite] (generated)
    void setSprite(ax::Sprite* v) { _sprite = v; }               // PORT: -[SpriteCharacter setSprite:] (generated)

    static constexpr int kAnimationTag = 0x51;  // port: tag of the running frame animation

protected:
    ax::Sprite* _sprite{nullptr};    // 0xe8
    std::string _animation{};        // 0xec
    std::string _file{};             // 0xf0
    std::string _direction{};        // 0xf4
    std::string _animationSuffix{};  // 0xf8
    float _idleInterval{};           // 0xfc
    float _walkInterval{};           // 0x100
    float _runInterval{};            // 0x104
    float _idleFrames{};             // 0x108
    float _walkFrames{};             // 0x10c
    float _runFrames{};              // 0x110
    bool _horizontalMirror{};        // 0x114
    int _friendlyDirection{};        // 0x118
};
}  // namespace mm
