#include "game/Aguja.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Aguja initWithSprite:andAxis:andID:]  @ 0x000dbf90
bool Aguja::initWithSpriteAndAxisAndID(ax::Object* sprite0, ax::Object* axis1, int id2)
{
    TODO_PORT(); return {};
}

// PORT: -[Aguja setAnchor]  @ 0x000dc0d8
void Aguja::setAnchor()
{
    TODO_PORT();
}

// PORT: -[Aguja rise]  @ 0x000dc128
void Aguja::rise()
{
    TODO_PORT();
}

// PORT: -[Aguja lower]  @ 0x000dc230
void Aguja::lower()
{
    TODO_PORT();
}

// PORT: -[Aguja setAbove]  @ 0x000dc314
void Aguja::setAbove()
{
    TODO_PORT();
}

// PORT: -[Aguja setBelow]  @ 0x000dc368
void Aguja::setBelow()
{
    TODO_PORT();
}

// PORT: -[Aguja stopMoving]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Aguja::stopMoving()
{
  _moving = 0;
  return;
}

// PORT: -[Aguja updateWithPlayerPosition:]  @ 0x000dc3d4
void Aguja::updateWithPlayerPosition(const ax::Vec2& position0)
{
    TODO_PORT();
}

}  // namespace mm
