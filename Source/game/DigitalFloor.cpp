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
    if (_staticScreen)  // never created in the original either (nil-safe messaging)
        _staticScreen->setFlippedX(!_staticScreen->isFlippedX());
}

// PORT: -[DigitalFloor showStatic]  @ 0x001b06a0
void DigitalFloor::showStatic()
{
    unschedule("showStatic");
    if (_staticScreen)
        _staticScreen->setVisible(true);
    schedule([this](float) { hideStatic(); }, (float)((double)randomUniform(10) * 0.05 + 0.5), "hideStatic");
}

// PORT: -[DigitalFloor hideStatic]  @ 0x001b0750
void DigitalFloor::hideStatic()
{
    unschedule("hideStatic");
    if (_staticScreen)
        _staticScreen->setVisible(false);
    schedule([this](float) { showStatic(); }, (float)((double)randomUniform(20) * 0.05 + 2.4), "showStatic");
}

// PORT: -[DigitalFloor loadBackground]  @ 0x001b0808
void DigitalFloor::loadBackground()
{
    Sprite* bg = Sprite::create("DigitalFloorTexture.png");
    bg->setAnchorPoint(Vec2::ZERO);
    bg->setPosition(Vec2::ZERO);
    addChild(bg, -1);
    if (_usingIPad)
        bg->setScale(1.3f);
}

// PORT: -[DigitalFloor spawnTriangles]  @ 0x001b08ac
void DigitalFloor::spawnTriangles()
{
    Size ws = winSize();
    int rows = (int)(ws.height + 25.0f);
    int y = 0;
    for (; rows > 0; rows -= 25, y += 25)
    {
        int cols = (int)ws.width;
        int x = 0;  // lifted code does not visibly reset x per row; assumed
        for (; cols > 0; cols -= 25, x += 25)
            spawnTriangleAt(Vec2((float)x, (float)y));
    }
}

// PORT: -[DigitalFloor spawnTriangleAt:]  @ 0x001b09b8
void DigitalFloor::spawnTriangleAt(const ax::Vec2& at0)
{
    Sprite* tri = Sprite::createWithSpriteFrameName("DigitalTriangle1.png");
    tri->setPosition(at0);
    if (_batch)  // never created in the original either (nil-safe messaging)
        _batch->addChild(tri, 0);
    tri->setScale((float)((double)randomUniform(20) * 0.05 + 0.6));
    tri->setRotation((float)randomUniform(0x168));
    tri->setSkewX((float)((double)randomUniform(20) * 0.1 + -1.0));
    tri->setSkewY((float)((double)randomUniform(20) * 0.1 + -1.0));
    tri->setOpacity((uint8_t)(randomUniform(100) + 70));
    refreshActionsForTriangle(tri);
}

// PORT: -[DigitalFloor refreshActionsForTriangle:]  @ 0x001b0ba0
void DigitalFloor::refreshActionsForTriangle(ax::Node* triangle0)
{
    uint32_t r1 = randomUniform(0x50);
    triangle0->stopAllActions();
    uint32_t r2 = randomUniform(0x50);
    uint32_t r3 = randomUniform(0x50);
    float dur = (float)((double)r1 * 0.05 + 0.7);
    triangle0->runAction(ScaleTo::create(dur, (float)((double)r2 * 0.05 + -2.0), (float)((double)r3 * 0.05 + -2.0)));
    triangle0->runAction(RotateTo::create(dur, (float)randomUniform(0x168)));
    triangle0->runAction(Sequence::create(DelayTime::create(dur),
                                          CallFuncN::create([this](Node* n) { refreshActionsForTriangle(n); }),
                                          nullptr));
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
