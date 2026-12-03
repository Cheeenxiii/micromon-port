#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CircleBar : public ax::Node
{
public:
    CircleBar() = default;
    ~CircleBar() override { AX_SAFE_RELEASE(_mask); }

    bool init() override;  // -[CircleBar init]
    void updateDisplay();  // -[CircleBar updateDisplay]
    ax::Texture2D* maskedTextureWithSpriteMaskSprite(
        ax::Sprite* sprite,
        ax::Sprite* maskSprite);                               // -[CircleBar maskedTextureWithSprite:maskSprite:]
    CircleBarSprite* barSprite() const { return _barSprite; }  // PORT: -[CircleBar barSprite] (generated)
    void setBarSprite(CircleBarSprite* v) { _barSprite = v; }  // PORT: -[CircleBar setBarSprite:] (generated)

protected:
    CircleBarSprite* _barSprite{nullptr};  // 0xe8
    ax::Sprite* _displayBar{nullptr};      // 0xec
    ax::Sprite* _sprite{nullptr};          // 0xf0
    ax::Sprite* _mask{nullptr};            // 0xf4
    bool _usingIPad{};                     // 0xf8
};
}  // namespace mm
