#include "game/Sunburst.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Sunburst init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool Sunburst::init()
{
  if (!ax::Layer::init())
    return false;
  {
    _spriteScaling = 0.75f;
    this->loadSprite();
  }
  return true;
}

// PORT: -[Sunburst initWithScaling:]  @ 0x001c1d48
bool Sunburst::initWithScaling(float scaling0)
{
    TODO_PORT(); return {};
}

// PORT: -[Sunburst loadSprite]  @ 0x001c1da8
void Sunburst::loadSprite()
{
    TODO_PORT();
}

// PORT: -[Sunburst getBase]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Sunburst::getBase()
{
  return _base;
}

}  // namespace mm
