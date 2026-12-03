#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SpecialEffectThunder : public ax::Node
{
public:
    SpecialEffectThunder()           = default;
    ~SpecialEffectThunder() override = default;

    bool initWithFileWithIntervalAndSpeed(const std::string& file0,
                                          float interval1,
                                          float speed2);  // -[SpecialEffectThunder initWithFile:withInterval:andSpeed:]
    void createSprite();                                  // -[SpecialEffectThunder createSprite]
    void killSprite();                                    // -[SpecialEffectThunder killSprite]

protected:
    ax::Sprite* _sprite{nullptr};  // 0xe8
    std::string _file{};           // 0xec
    float _interval{};             // 0xf0
    float _speed{};                // 0xf4
};
}  // namespace mm
