#include "game/OnlineCircleBar.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
OnlineCircleBar::~OnlineCircleBar()
{
    AX_SAFE_RELEASE(_mask);
}

// PORT: -[OnlineCircleBar init]  @ 0x000e707c
bool OnlineCircleBar::init()
{
    if (!ax::Node::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    // The file name has no extension, so the original never finds it and the mask stays nil.
    _mask = ax::Sprite::create("OnlineTimerMask");
    if (_mask)
    {
        _mask->setPosition(Vec2::ZERO);
        _mask->retain();
    }
    _barSprite = mm::create<OnlineCircleBarSprite>(
        [](OnlineCircleBarSprite* o) { return o->initWithFile("OnlineTimerBlank.png"); });
    _barSprite->setPosition(Vec2::ZERO);
    addChild(_barSprite, 0);
    _displayBar = ax::Sprite::create();
    _displayBar->setPosition(Vec2(0.0f, _usingIPad ? -18.0f : -9.0f));
    addChild(_displayBar, 0);
    _sprite = ax::Sprite::create("StaminaHUD.png");
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 1);
    _sprite->setOpacity(190);
    _sprite->setVisible(false);
    return true;
}

// PORT: -[OnlineCircleBar updateDisplay]  @ 0x000e7288
void OnlineCircleBar::updateDisplay()
{
    return;
}

// PORT: -[OnlineCircleBar maskedTextureWithSprite:maskSprite:]  @ 0x000e728c
ax::Texture2D* OnlineCircleBar::maskedTextureWithSpriteMaskSprite(ax::Sprite* sprite0, ax::Sprite* sprite1)
{
    // Nothing calls this (updateDisplay is empty). The original sizes both textures at half the content
    // size in pixels, which is the content size in points on its retina setup.
    if (!sprite0 || !sprite1)
        return nullptr;
    const Size ps = sprite0->getContentSize();
    auto rt       = ax::RenderTexture::create(static_cast<int>(ps.width), static_cast<int>(ps.height));
    sprite0->setAnchorPoint(Vec2::ZERO);
    sprite0->setPosition(Vec2::ZERO);
    rt->addChild(sprite0);
    rt->begin();
    sprite0->visit();
    rt->end();
    auto* tex = rt->getSprite()->getTexture();
    rt->removeChild(sprite0, true);
    auto* content = ax::Sprite::createWithTexture(tex);
    const Size ms = sprite1->getContentSize();
    auto rt2      = ax::RenderTexture::create(static_cast<int>(ms.width), static_cast<int>(ms.height));
    sprite1->setPosition(Vec2::ZERO);
    content->setPosition(Vec2::ZERO);
    sprite1->setAnchorPoint(Vec2::ZERO);
    content->setAnchorPoint(Vec2::ZERO);
    content->setBlendFunc(ax::BlendFunc{ax::backend::BlendFactor::DST_ALPHA, ax::backend::BlendFactor::ZERO});
    sprite1->setBlendFunc(ax::BlendFunc{ax::backend::BlendFactor::ONE, ax::backend::BlendFactor::ZERO});
    rt2->begin();
    sprite1->visit();
    content->visit();
    rt2->end();
    return rt2->getSprite()->getTexture();
}

}  // namespace mm
