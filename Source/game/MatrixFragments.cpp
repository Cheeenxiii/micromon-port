#include "game/MatrixFragments.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MatrixFragments init]  @ 0x001b0e50
bool MatrixFragments::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[MatrixFragments loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MatrixFragments::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->addSpriteFramesWithFile(std::string("MatrixFragments.plist"));
  return;
}

// PORT: -[MatrixFragments unloadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MatrixFragments::unloadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  (IVar1)->removeSpriteFramesFromFile(std::string("MatrixFragments.plist"));
  return;
}

// PORT: -[MatrixFragments spawnRandomFragment]  @ 0x001b1034
void MatrixFragments::spawnRandomFragment()
{
    TODO_PORT();
}

// PORT: -[MatrixFragments spawnFragmentAt:]  @ 0x001b10a0
void MatrixFragments::spawnFragmentAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[MatrixFragments killSprite:]  @ 0x001b1320
void MatrixFragments::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

}  // namespace mm
