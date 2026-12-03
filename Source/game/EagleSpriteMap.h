#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class EagleSpriteMap : public ax::Node
{
public:
    EagleSpriteMap()           = default;
    ~EagleSpriteMap() override = default;

    bool initWithCanvasSize(const ax::Size& size0);                 // -[EagleSpriteMap initWithCanvasSize:]
    void updateWithPlayerExtraPosition(const ax::Vec2& position0);  // -[EagleSpriteMap updateWithPlayerExtraPosition:]
    void updateSpritesWithEvents(const ax::ValueVector& events0);   // -[EagleSpriteMap updateSpritesWithEvents:]

protected:
    ax::Size _canvas{};  // 0xe8
};
}  // namespace mm
