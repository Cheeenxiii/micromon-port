#include "game/LeavesLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LeavesLayer init]  @ 0x001b62d8
bool LeavesLayer::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[LeavesLayer spawnLeaves]  @ 0x001b63d8
void LeavesLayer::spawnLeaves()
{
    TODO_PORT();
}

// PORT: -[LeavesLayer loadBatch]  @ 0x001b6830
void LeavesLayer::loadBatch()
{
    TODO_PORT();
}

// PORT: -[LeavesLayer loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void LeavesLayer::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->addSpriteFramesWithFile(std::string("Leaves.plist"));
  return;
}

// PORT: -[LeavesLayer unloadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void LeavesLayer::unloadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->removeSpriteFramesFromFile(std::string("Leaves.plist"));
  return;
}

// PORT: -[LeavesLayer killSprite:]  @ 0x001b6928
void LeavesLayer::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

}  // namespace mm
