#include "game/EagleSpriteMap.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[EagleSpriteMap initWithCanvasSize:]  @ 0x0013bb6c
bool EagleSpriteMap::initWithCanvasSize(const ax::Size& size0)
{
    if (!Node::init())
        return false;
    _canvas = size0;
    return true;
}

// PORT: -[EagleSpriteMap updateWithPlayerExtraPosition:]  @ 0x0013bbb0
// Empty in the original.
void EagleSpriteMap::updateWithPlayerExtraPosition(const ax::Vec2& position0)
{
    return;
}

// PORT: -[EagleSpriteMap updateSpritesWithEvents:]  @ 0x0013bbb4
// Empty in the original.
void EagleSpriteMap::updateSpritesWithEvents(const ax::ValueVector& events0)
{
    return;
}

}  // namespace mm
