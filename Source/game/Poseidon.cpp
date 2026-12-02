#include "game/Poseidon.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Poseidon initWithWidth:andHeight:]  @ 0x001b5d1c
bool Poseidon::initWithWidthAndHeight(float width0, float height1)
{
    TODO_PORT(); return {};
}

// PORT: -[Poseidon loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Poseidon::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->addSpriteFramesWithFile(std::string("PoseidonWaves.plist"));
  return;
}

// PORT: -[Poseidon unloadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Poseidon::unloadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->removeSpriteFramesFromFile(std::string("PoseidonWaves.plist"));
  return;
}

// PORT: -[Poseidon loadBackground]  @ 0x001b5e38
void Poseidon::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Poseidon loadInitialWaves]  @ 0x001b5ef0
void Poseidon::loadInitialWaves()
{
    TODO_PORT();
}

// PORT: -[Poseidon resizeSprite:toWidth:andHeight:]  @ 0x001b61dc
void Poseidon::resizeSpriteToWidthAndHeight(ax::Object* sprite0, float width1, float height2)
{
    TODO_PORT();
}

}  // namespace mm
