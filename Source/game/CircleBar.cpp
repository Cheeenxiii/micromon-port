#include "game/CircleBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CircleBar init]  @ 0x000e23c4
bool CircleBar::init()
{
    if (!ax::Node::init())
        return false;
    auto gd    = GameData::sharedData();
    _usingIPad = gd->ipad();
    _mask      = ax::Sprite::create("StaminaHUDMask.png");
    _mask->setPosition(Vec2::ZERO);
    AX_SAFE_RETAIN(_mask);
    _barSprite = mm::create<CircleBarSprite>([](CircleBarSprite* o) { return o->initWithFile("Blank2.png"); });
    _barSprite->setPosition(Vec2::ZERO);
    // iPhone layout: scale 1 (iPad would be 2)
    float s = _usingIPad ? 2.0f : 1.0f;
    _barSprite->setPosition(Vec2(-6.0f * s, -5.0f * s));
    addChild(_barSprite, 0);
    _displayBar = ax::Sprite::create();
    _displayBar->setPosition(Vec2(0.0f, _usingIPad ? -18.0f : -9.0f));
    addChild(_displayBar, 0);
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    _sprite = ax::Sprite::create("StaminaHUD.png");
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 1);
    _sprite->setOpacity(190);
    return true;
}

// PORT: -[CircleBar updateDisplay]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CircleBar::updateDisplay()
{
  return;
}

// PORT: -[CircleBar maskedTextureWithSprite:maskSprite:]  @ 0x000e267c
ax::Texture2D* CircleBar::maskedTextureWithSpriteMaskSprite(ax::Sprite* sprite, ax::Sprite* maskSprite)
{
    // contentSizeInPixels * 0.5 == contentSize in points on the original's retina setup.
    // Unused by the game (updateDisplay is empty); kept for completeness.
    Size ps = sprite->getContentSize();
    auto rt = ax::RenderTexture::create(static_cast<int>(ps.width), static_cast<int>(ps.height));
    sprite->setAnchorPoint(Vec2(0.0f, 0.0f));
    sprite->setPosition(Vec2(0.0f, 0.0f));
    rt->addChild(sprite);
    rt->begin();
    sprite->visit();
    rt->end();
    auto tex = rt->getSprite()->getTexture();
    rt->removeChild(sprite, true);
    auto content = ax::Sprite::createWithTexture(tex);
    Size ms      = maskSprite->getContentSize();
    auto rt2     = ax::RenderTexture::create(static_cast<int>(ms.width), static_cast<int>(ms.height));
    maskSprite->setPosition(Vec2(0.0f, 0.0f));
    content->setPosition(Vec2(0.0f, 0.0f));
    maskSprite->setAnchorPoint(Vec2(0.0f, 0.0f));
    content->setAnchorPoint(Vec2(0.0f, 0.0f));
    content->setBlendFunc(ax::BlendFunc{ax::backend::BlendFactor::DST_ALPHA, ax::backend::BlendFactor::ZERO});
    maskSprite->setBlendFunc(ax::BlendFunc{ax::backend::BlendFactor::ONE, ax::backend::BlendFactor::ZERO});
    rt2->begin();
    maskSprite->visit();
    content->visit();
    rt2->end();
    return rt2->getSprite()->getTexture();
}

}  // namespace mm
