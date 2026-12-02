#include "game/Bubble.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Bubble initWithType:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool Bubble::initWithType(const std::string& type0)
{
  if (!ax::Node::init())
    return false;
  {
    _type = type0;
    this->loadSprite();
  }
  return true;
}

// PORT: -[Bubble getSprite]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* Bubble::getSprite()
{
  return _sprite;
}

// PORT: -[Bubble loadSprite]  @ 0x000e478c
void Bubble::loadSprite()
{
    TODO_PORT();
}

// PORT: -[Bubble kill]  @ 0x000e5098
void Bubble::kill()
{
    TODO_PORT();
}

}  // namespace mm
