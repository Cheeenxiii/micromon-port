#include "game/WaterGlow.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[WaterGlow init]  @ 0x000e6748
bool WaterGlow::init()
{
    if (!Node::init())
        return false;
    _maxGlows         = 12;
    _minMovement      = 25;
    _movementVariance = 10;
    _usingIPad        = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[WaterGlow loadInitialGlows]  @ 0x000e67e4
void WaterGlow::loadInitialGlows()
{
    for (int i = 0; i < _maxGlows; ++i)
        spawnGlow();
}

// PORT: -[WaterGlow spawnGlow]  @ 0x000e6830
void WaterGlow::spawnGlow()
{
    if (!canSpawn())
        return;
    Sprite* glow = Sprite::createWithSpriteFrameName("WaterGlow1.png");
    Vec2 p       = getPosition();
    float x      = p.x - (_usingIPad ? 30.0f : 15.0f) + (float)randomUniform(_usingIPad ? 60 : 30);
    float y      = p.y - (_usingIPad ? 80.0f : 40.0f) + (float)randomUniform(_usingIPad ? 160 : 80);
    glow->setPosition(Vec2(x, y));
    glow->setScaleX(1.1f);
    glow->setScaleY(0.4f);
    batchNode()->addChild(glow);
    glow->setOpacity(0);
    float d = (float)randomUniform(9) * 0.3f + 0.6f;  // original computes this in double
    glow->runAction(Sequence::create(MoveBy::create(d, Vec2(_usingIPad ? -14.0f : -7.0f, 0.0f)),
                                     DelayTime::create(d - 0.5f), CallFuncN::create([this](Node* n) { removeGlow(n); }),
                                     FadeOut::create(0.25f), nullptr));
    glow->runAction(FadeTo::create(0.25f, 255));
}

// PORT: -[WaterGlow removeGlow:]  @ 0x000e6b78
void WaterGlow::removeGlow(ax::Node* glow0)
{
    SpriteBatchNode* batch = batchNode();
    batch->removeChild(glow0, true);
    spawnGlow();
}

// PORT: -[WaterGlow batchNode]  @ 0x000e6bbc
ax::SpriteBatchNode* WaterGlow::batchNode()
{
    return static_cast<Game*>(getParent())->waterGlowBatchNode();
}

// PORT: -[WaterGlow canSpawn]  @ 0x000e6be4
bool WaterGlow::canSpawn()
{
    return !static_cast<Game*>(getParent())->movingToMap();
}

}  // namespace mm
