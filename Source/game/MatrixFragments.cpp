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
    if (!ax::Layer::init())
        return false;
    // FPToFixed: float -> int truncation.
    _width  = (int)winSize().width;
    _height = (int)winSize().height;
    loadCache();
    _batch = SpriteBatchNode::create("MatrixFragments.png");
    _batch->setPosition(Vec2::ZERO);
    addChild(_batch, 0);
    for (int i = 10; i != 0; --i)
        spawnRandomFragment();
    return true;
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
    float x = (float)randomUniform((uint32_t)_width);
    float y = (float)randomUniform((uint32_t)_height);
    spawnFragmentAt(Vec2(x, y));
}

// PORT: -[MatrixFragments spawnFragmentAt:]  @ 0x001b10a0
void MatrixFragments::spawnFragmentAt(const ax::Vec2& at0)
{
    auto* sprite = Sprite::createWithSpriteFrameName("MatrixFragment.png");
    sprite->setPosition(at0);
    _batch->addChild(sprite, 0);
    auto* flip = Sequence::create(ScaleTo::create(0.2f, -1.0f, 1.0f), ScaleTo::create(0.4f, 1.0f, 1.0f),
                                  ScaleTo::create(0.2f, -1.0f, 1.0f), nullptr);
    sprite->runAction(RepeatForever::create(flip));
    float duration = (float)((double)randomUniform(30) * 0.05 + 0.7);
    sprite->runAction(MoveBy::create(duration, Vec2(0.0f, 100.0f)));
    sprite->runAction(Sequence::create(FadeOut::create(duration),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    sprite->setColor(Color3B(0, 0, 1));  // (_ccColor3B)0x10000
    sprite->runAction(TintTo::create(duration, 0, 0, 1));
}

// PORT: -[MatrixFragments killSprite:]  @ 0x001b1320
void MatrixFragments::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
    spawnRandomFragment();
}

}  // namespace mm
