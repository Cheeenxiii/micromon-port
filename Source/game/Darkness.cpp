#include "game/Darkness.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 6)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[Darkness init]  @ 0x001a3f50
bool Darkness::init()
{
    if (!ax::Layer::init())
        return false;
    _lastPos = Vec2::ZERO;
    loadCircle();
    return true;
}

// PORT: -[Darkness loadCircle]  @ 0x001a3fb8
void Darkness::loadCircle()
{
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(6);
    _circle = Sprite::create("DarknessCircle.png");
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(7);
    _circle->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_circle, 0);
    beginCircleAnimation();
}

// PORT: -[Darkness beginCircleAnimation]  @ 0x001a4158
void Darkness::beginCircleAnimation()
{
    // Subtle "breathing" pulse of the light circle.
    _circle->runAction(
        RepeatForever::create(Sequence::create(ScaleTo::create(0.05f, 1.02f), ScaleTo::create(0.05f, 1.0f), nullptr)));
}

// PORT: -[Darkness updateDisplayWithPlayerPositionOnScreen:]  @ 0x001a4220
void Darkness::updateDisplayWithPlayerPositionOnScreen(const ax::Vec2& screen0)
{
    if (_lastPos.x == screen0.x && _lastPos.y == screen0.y)
        return;
    _lastPos = screen0;
    _circle->setPosition(screen0);  // the decompiled code shows the argument as /*?*/; it is the new screen position
}

// PORT: -[Darkness maskedTextureWithSprite:maskSprite:]  @ 0x001a4280
ax::Texture2D* Darkness::maskedTextureWithSpriteMaskSprite(ax::Sprite* sprite0, ax::Sprite* sprite1)
{
    // Unused by the game (nothing calls it). Renders sprite0 into a texture, then draws sprite1 (blend ONE, ZERO)
    // and the captured sprite (blend DST_ALPHA, ZERO) into a second texture, which is returned.
    if (!sprite0 || !sprite1)
        return nullptr;
    const Size s0 = sprite0->getContentSize();
    auto* rt0     = RenderTexture::create(static_cast<int>(s0.width), static_cast<int>(s0.height));
    sprite0->setAnchorPoint(Vec2::ZERO);
    sprite0->setPosition(Vec2::ZERO);
    rt0->addChild(sprite0);
    rt0->begin();
    sprite0->visit();
    rt0->end();
    Texture2D* tex0 = rt0->getSprite()->getTexture();
    rt0->removeChild(sprite0, true);

    auto* captured = Sprite::createWithTexture(tex0);
    const Size s1  = sprite1->getContentSize();
    auto* rt1      = RenderTexture::create(static_cast<int>(s1.width), static_cast<int>(s1.height));
    sprite1->setPosition(Vec2::ZERO);
    captured->setPosition(Vec2::ZERO);
    sprite1->setAnchorPoint(Vec2::ZERO);
    captured->setAnchorPoint(Vec2::ZERO);
    sprite1->setBlendFunc({backend::BlendFactor::ONE, backend::BlendFactor::ZERO});
    captured->setBlendFunc({backend::BlendFactor::DST_ALPHA, backend::BlendFactor::ZERO});
    rt1->begin();
    sprite1->visit();
    captured->visit();
    rt1->end();
    Texture2D* result = rt1->getSprite()->getTexture();
    AX_SAFE_RETAIN(result);
    result->autorelease();  // the render textures die with this scope
    return result;
}

}  // namespace mm
