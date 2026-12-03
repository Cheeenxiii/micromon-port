#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Darkness : public ax::Layer
{
public:
    Darkness()           = default;
    ~Darkness() override = default;

    bool init() override;         // -[Darkness init]
    void loadCircle();            // -[Darkness loadCircle]
    void beginCircleAnimation();  // -[Darkness beginCircleAnimation]
    void updateDisplayWithPlayerPositionOnScreen(
        const ax::Vec2& screen0);  // -[Darkness updateDisplayWithPlayerPositionOnScreen:]
    ax::Texture2D* maskedTextureWithSpriteMaskSprite(
        ax::Sprite* sprite0,
        ax::Sprite* sprite1);  // -[Darkness maskedTextureWithSprite:maskSprite:]

protected:
    ax::Sprite* _circle{nullptr};  // 0xec
    ax::Vec2 _lastPos{};           // 0xf0
};
}  // namespace mm
