#include "game/WalkSmokeEmitter.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[WalkSmokeEmitter init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool WalkSmokeEmitter::init()
{
  if (!ax::Node::init())
    return false;
  {
    this->loadCache();
  }
  return true;
}

// PORT: -[WalkSmokeEmitter loadCache]  @ 0x000e3364
void WalkSmokeEmitter::loadCache()
{
    TODO_PORT();
}

// PORT: -[WalkSmokeEmitter spawn]  @ 0x000e33e0
void WalkSmokeEmitter::spawn()
{
    TODO_PORT();
}

// PORT: -[WalkSmokeEmitter killSprite:]  @ 0x000e3708
void WalkSmokeEmitter::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

}  // namespace mm
