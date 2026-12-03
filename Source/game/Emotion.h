#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Emotion : public ax::Node
{
public:
    Emotion()           = default;
    ~Emotion() override = default;

    bool initWithEmotion(const std::string& emotion0);  // -[Emotion initWithEmotion:]
    void loadSprite(const std::string& sprite0);        // -[Emotion loadSprite:]
    void finish();                                      // -[Emotion finish]
    ax::Sprite* sprite() const { return _sprite; }      // PORT: -[Emotion sprite] (generated)
    void setSprite(ax::Sprite* v) { _sprite = v; }      // PORT: -[Emotion setSprite:] (generated)

protected:
    ax::Sprite* _sprite{nullptr};  // 0xe8
};
}  // namespace mm
