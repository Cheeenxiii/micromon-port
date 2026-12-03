#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CharacterSprite : public ax::Node
{
public:
    CharacterSprite()           = default;
    ~CharacterSprite() override = default;

    bool initWithFileAndDirection(const std::string& file0,
                                  const std::string& direction1);  // -[CharacterSprite initWithFile:andDirection:]
    void loadVariables();                                          // -[CharacterSprite loadVariables]
    void loadCache();                                              // -[CharacterSprite loadCache]
    void loadSprite();                                             // -[CharacterSprite loadSprite]
    void updateAnimation();                                        // -[CharacterSprite updateAnimation]
    void refreshAnimation();                                       // -[CharacterSprite refreshAnimation]
    void changeDirection(const std::string& direction0);           // -[CharacterSprite changeDirection:]
    std::string getCurrentFrameName();                             // -[CharacterSprite getCurrentFrameName]
    float getCurrentAnimationInterval();                           // -[CharacterSprite getCurrentAnimationInterval]
    int getCurrentAnimationFrames();                               // -[CharacterSprite getCurrentAnimationFrames]
    ax::Sprite* sprite() const { return _sprite; }                 // PORT: -[CharacterSprite sprite] (generated)
    void setSprite(ax::Sprite* v) { _sprite = v; }                 // PORT: -[CharacterSprite setSprite:] (generated)
    std::string& direction() { return _direction; }                // PORT: -[CharacterSprite direction] (generated)
    const std::string& direction() const { return _direction; }
    void setDirection(const std::string& v) { _direction = v; }  // PORT: -[CharacterSprite setDirection:] (generated)

protected:
    std::string _file{};           // 0xe8
    ax::Sprite* _sprite{nullptr};  // 0xec
    std::string _animation{};      // 0xf0
    std::string _direction{};      // 0xf4
    int _animFrame{};              // 0xf8
    float _animTimer{};            // 0xfc
};
}  // namespace mm
