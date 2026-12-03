#include "game/FallingRocks.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[FallingRocks init]  @ 0x001c66f0
bool FallingRocks::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadCache();
    _batchNode = SpriteBatchNode::create("FallingRocks.png");
    _batchNode->setPosition(Vec2::ZERO);
    addChild(_batchNode, 0);
    for (int i = 0xc; i != 0; --i)
    {
        const int k = _usingIPad ? 2 : 1;
        int x = (int)randomUniform((uint32_t)((int)winSize().width - 20 * k)) + (_usingIPad ? 40 : 20);
        int y = (int)randomUniform((uint32_t)((int)winSize().height - (_usingIPad ? 80 : 40))) + k * 180;
        spawnRockAt(Vec2((float)x, (float)y));
    }
    return true;
}

// PORT: -[FallingRocks spawnRockAt:]  @ 0x001c6908
void FallingRocks::spawnRockAt(const ax::Vec2& at0)
{
    auto* rock = Sprite::createWithSpriteFrameName("FallingRock1.png");
    rock->setPosition(at0);
    rock->setScale((float)((double)randomUniform(5) * 0.1 + 0.4));
    rock->setRotation((float)randomUniform(360));
    rock->setOpacity(0);
    float duration = (float)((double)randomUniform(10) * 0.03 + 0.2);
    auto* fall     = MoveBy::create(duration, Vec2(0.0f, _usingIPad ? -240.0f : -120.0f));
    int jx         = (_usingIPad ? -30 : -15) + (int)randomUniform(_usingIPad ? 60 : 30);
    int jh         = (_usingIPad ? 20 : 10) + (int)randomUniform(_usingIPad ? 30 : 15);
    int jumps = (int)(randomUniform(2) & 1) + 1;
    rock->runAction(Sequence::create(fall, JumpBy::create(0.15f, Vec2((float)jx, 0.0f), (float)jh, jumps), nullptr));
    int angle = (randomUniform(2) & 1) ? 360 : -360;  // (-(r & 1) & 0x2d0) - 0x168
    rock->runAction(RepeatForever::create(RotateBy::create(0.4f, (float)angle)));
    rock->runAction(Sequence::create(FadeTo::create(duration + 0.35f, 255),
                                     CallFuncN::create([this](Node* n) { killRock(n); }), nullptr));
    _batchNode->addChild(rock, 0);
}

// PORT: -[FallingRocks killRock:]  @ 0x001c6ca0
void FallingRocks::killRock(ax::Node* rock0)
{
    rock0->removeFromParentAndCleanup(true);
    {
        const int k = _usingIPad ? 2 : 1;
        int x = (int)randomUniform((uint32_t)((int)winSize().width - 20 * k)) + (_usingIPad ? 40 : 20);
        int y = (int)randomUniform((uint32_t)((int)winSize().height - (_usingIPad ? 80 : 40))) + k * 180;
        spawnRockAt(Vec2((float)x, (float)y));
    }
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
