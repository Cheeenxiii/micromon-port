#include "game/CircleBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CircleBar init]  @ 0x000e23c4
bool CircleBar::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[CircleBar updateDisplay]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CircleBar::updateDisplay()
{
  return;
}

// PORT: -[CircleBar maskedTextureWithSprite:maskSprite:]  @ 0x000e267c
ax::Object* CircleBar::maskedTextureWithSpriteMaskSprite(ax::Object* sprite0, ax::Object* sprite1)
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
