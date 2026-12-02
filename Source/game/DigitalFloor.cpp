#include "game/DigitalFloor.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[DigitalFloor init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool DigitalFloor::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadBackground();
  }
  return true;
}

// PORT: -[DigitalFloor flipStatic]  @ 0x001b0658
void DigitalFloor::flipStatic()
{
    TODO_PORT();
}

// PORT: -[DigitalFloor showStatic]  @ 0x001b06a0
void DigitalFloor::showStatic()
{
    TODO_PORT();
}

// PORT: -[DigitalFloor hideStatic]  @ 0x001b0750
void DigitalFloor::hideStatic()
{
    TODO_PORT();
}

// PORT: -[DigitalFloor loadBackground]  @ 0x001b0808
void DigitalFloor::loadBackground()
{
    TODO_PORT();
}

// PORT: -[DigitalFloor spawnTriangles]  @ 0x001b08ac
void DigitalFloor::spawnTriangles()
{
    TODO_PORT();
}

// PORT: -[DigitalFloor spawnTriangleAt:]  @ 0x001b09b8
void DigitalFloor::spawnTriangleAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[DigitalFloor refreshActionsForTriangle:]  @ 0x001b0ba0
void DigitalFloor::refreshActionsForTriangle(ax::Object* triangle0)
{
    TODO_PORT();
}

// PORT: -[DigitalFloor loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DigitalFloor::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->addSpriteFramesWithFile(std::string("DigitalTriangles.plist"));
  return;
}

// PORT: -[DigitalFloor unloadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DigitalFloor::unloadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->removeSpriteFramesFromFile(std::string("DigitalTriangles.plist"));
  return;
}

}  // namespace mm
