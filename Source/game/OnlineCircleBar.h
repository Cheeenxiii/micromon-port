#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlineCircleBar : public ax::Node
{
public:
    OnlineCircleBar()           = default;
    ~OnlineCircleBar() override = default;

    bool init() override;  // -[OnlineCircleBar init]
    void updateDisplay();  // -[OnlineCircleBar updateDisplay]
    ax::Object* maskedTextureWithSpriteMaskSprite(
        ax::Object* sprite0,
        ax::Object* sprite1);  // -[OnlineCircleBar maskedTextureWithSprite:maskSprite:]
    OnlineCircleBarSprite* barSprite() const { return _barSprite; }  // PORT: -[OnlineCircleBar barSprite] (generated)
    void setBarSprite(OnlineCircleBarSprite* v)
    {
        _barSprite = v;
    }  // PORT: -[OnlineCircleBar setBarSprite:] (generated)

protected:
    OnlineCircleBarSprite* _barSprite{nullptr};  // 0xe8
    ax::Sprite* _displayBar{nullptr};            // 0xec
    ax::Sprite* _sprite{nullptr};                // 0xf0
    ax::Sprite* _mask{nullptr};                  // 0xf4
    bool _usingIPad{};                           // 0xf8
};
}  // namespace mm
