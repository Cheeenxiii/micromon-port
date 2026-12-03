#include "game/LeavesLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[LeavesLayer init]  @ 0x001b62d8
bool LeavesLayer::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadCache();
    loadBatch();
    schedule([this](float) { spawnLeaves(); }, (float)((double)randomUniform(60) * 0.1 + 1.8), "spawnLeaves");
    return true;
}

// PORT: -[LeavesLayer spawnLeaves]  @ 0x001b63d8
void LeavesLayer::spawnLeaves()
{
    const int k = _usingIPad ? 2 : 1;
    uint32_t count = 0;
    do
    {
        auto* leaf = Sprite::createWithSpriteFrameName(nsformat("Leaf%d.png", (int)randomUniform(3) + 1));
        // Original draws x then y (both also depend on the iPad flag).
        int px = (int)randomUniform((uint32_t)(k * 180)) + (_usingIPad ? -100 : -50);
        int py = (int)randomUniform(_usingIPad ? 620 : 310) + k * 120;
        leaf->setPosition(Vec2((float)px, (float)py));
        leaf->setScale((float)((double)randomUniform(5) * 0.1 + 0.8));
        leaf->setRotation((float)randomUniform(360));
        leaf->runAction(RepeatForever::create(RotateBy::create(3.5f, 360.0f)));
        float mx = (float)((int)randomUniform((uint32_t)(k * 400)) + (_usingIPad ? 600 : 300));
        // The lifted code hides the modulus of this one; the binary uses 300 (600 on iPad).
        float my = (float)(k * -250 - (int)randomUniform(_usingIPad ? 600 : 300));
        leaf->runAction(MoveBy::create(8.0f, Vec2(mx, my)));
        leaf->runAction(Sequence::create(DelayTime::create(1.5f), FadeOut::create(8.5f),
                                         CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
        _batch->addChild(leaf, 0);
        ++count;
    } while (count < (randomUniform(2) & 1) + 1);
    unschedule("spawnLeaves");
    schedule([this](float) { spawnLeaves(); }, (float)((double)randomUniform(60) * 0.1 + 1.8), "spawnLeaves");
}

// PORT: -[LeavesLayer loadBatch]  @ 0x001b6830
void LeavesLayer::loadBatch()
{
    _batch = SpriteBatchNode::create("Leaves.png");
    _batch->setPosition(Vec2::ZERO);
    addChild(_batch, 0);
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
void LeavesLayer::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

}  // namespace mm
