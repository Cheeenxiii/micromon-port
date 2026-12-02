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
    TODO_PORT(); return {};
}

// PORT: -[EagleSpriteMap updateWithPlayerExtraPosition:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleSpriteMap::updateWithPlayerExtraPosition(const ax::Vec2& position0)
{
  return;
}

// PORT: -[EagleSpriteMap updateSpritesWithEvents:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleSpriteMap::updateSpritesWithEvents(const ax::ValueVector& events0)
{
  return;
}

}  // namespace mm
