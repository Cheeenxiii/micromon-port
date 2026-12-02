#include "game/InfiniteDessertLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[InfiniteDessertLayer init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool InfiniteDessertLayer::init()
{
  if (!ax::Node::init())
    return false;
  {
    this->loadBatchNode();
    this->loadSprites();
  }
  return true;
}

// PORT: -[InfiniteDessertLayer loadBatchNode]  @ 0x00129e1c
void InfiniteDessertLayer::loadBatchNode()
{
    TODO_PORT();
}

// PORT: -[InfiniteDessertLayer loadSprites]  @ 0x00129ec4
void InfiniteDessertLayer::loadSprites()
{
    TODO_PORT();
}

// PORT: -[InfiniteDessertLayer playerMovedBy:]  @ 0x0012a0ac
void InfiniteDessertLayer::playerMovedBy(const ax::Vec2& by0)
{
    TODO_PORT();
}

}  // namespace mm
