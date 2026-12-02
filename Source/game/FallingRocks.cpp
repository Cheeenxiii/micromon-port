#include "game/FallingRocks.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[FallingRocks init]  @ 0x001c66f0
bool FallingRocks::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[FallingRocks spawnRockAt:]  @ 0x001c6908
void FallingRocks::spawnRockAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[FallingRocks killRock:]  @ 0x001c6ca0
void FallingRocks::killRock(ax::Object* rock0)
{
    TODO_PORT();
}

// PORT: -[FallingRocks loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void FallingRocks::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->addSpriteFramesWithFile(std::string("FallingRocks.plist"));
  return;
}

// PORT: -[FallingRocks unloadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void FallingRocks::unloadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->removeSpriteFramesFromFile(std::string("FallingRocks.plist"));
  return;
}

}  // namespace mm
