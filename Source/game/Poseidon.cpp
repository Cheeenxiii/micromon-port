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
    if (!Layer::init())
        return false;
    _width  = width0;
    _height = height1;
    loadCache();
    loadBackground();
    loadInitialWaves();
    return true;
}

// PORT: -[Poseidon loadCache]
// PORT-AUTO
void Poseidon::loadCache()
{
    auto IVar1 = ax::SpriteFrameCache::getInstance();
    (IVar1)->addSpriteFramesWithFile(std::string("PoseidonWaves.plist"));
    return;
}

// PORT: -[Poseidon unloadCache]
// PORT-AUTO
void Poseidon::unloadCache()
{
    auto IVar1 = ax::SpriteFrameCache::getInstance();
    (IVar1)->removeSpriteFramesFromFile(std::string("PoseidonWaves.plist"));
    return;
}

// PORT: -[Poseidon loadBackground]  @ 0x001b5e38
void Poseidon::loadBackground()
{
    _background = Sprite::create("PoseidonBG.png");
    resizeSpriteToWidthAndHeight(_background, _width, _height);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[Poseidon loadInitialWaves]  @ 0x001b5ef0
void Poseidon::loadInitialWaves()
{
    // Two wave strips with the same frames out of phase: the first plays 1..7..1, the second
    // starts one frame later (2..7, 1, 7..2), so the waves never peak together.
    auto* cache = SpriteFrameCache::getInstance();
    Vector<SpriteFrame*> first;
    Vector<SpriteFrame*> second;
    for (int i = 2; i != 9; ++i)
    {
        first.pushBack(cache->getSpriteFrameByName(nsformat("PoseidonWave%d.png", i - 1)));
        second.pushBack(cache->getSpriteFrameByName(nsformat("PoseidonWave%d.png", i < 8 ? i : 1)));
    }
    for (int i = 6; i > 0; --i)
    {
        first.pushBack(cache->getSpriteFrameByName(nsformat("PoseidonWave%d.png", i)));
        second.pushBack(cache->getSpriteFrameByName(nsformat("PoseidonWave%d.png", i + 1)));
    }
    for (int x = -25; x <= -17; x += 8)
    {
        auto* animate = Animate::create(Animation::createWithSpriteFrames(x == -25 ? first : second, 0.1f));
        auto* wave    = Sprite::createWithSpriteFrameName("PoseidonWave1.png");
        wave->setAnchorPoint(Vec2::ZERO);
        wave->setPosition(Vec2(static_cast<float>(x), -25.0f));
        wave->setOpacity(110);
        wave->runAction(RepeatForever::create(animate));
        // Added to the background, so the waves take its stretch to the screen size.
        _background->addChild(wave, 0);
    }
}

// PORT: -[Poseidon resizeSprite:toWidth:andHeight:]  @ 0x001b61dc
void Poseidon::resizeSpriteToWidthAndHeight(ax::Object* sprite0, float width1, float height2)
{
    auto* node = dynamic_cast<Node*>(sprite0);
    if (!node)
        return;  // the original messages nil here, which does nothing
    node->setScaleX(width1 / node->getContentSize().width);
    node->setScaleY(height2 / node->getContentSize().height);
}

// PORT: -[Poseidon dealloc]  @ 0x001b6298
Poseidon::~Poseidon()
{
    unloadCache();
}

}  // namespace mm
