#include "game/DialogCommunicatorSprite.h"

#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[DialogCommunicatorSprite init]  @ 0x00015e28
bool DialogCommunicatorSprite::init()
{
    if (!Layer::init())
        return false;
    _dotIndex = 0;
    _dots.clear();
    _usingIPad = GameData::sharedData()->ipad();
    load();
    return true;
}

// PORT: -[DialogCommunicatorSprite load]  @ 0x00015eec
void DialogCommunicatorSprite::load()
{
    // cocos2d 1.x pixel formats 6 / 7 = RGBA4444 / RGB5A1 (6 is what CCDirector
    // uses for its RGBA4444 FPS label). The original never restores the format.
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    _box = Sprite::create("DialogCommunicatorBox.png");
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _phone = Sprite::create("DialogCommunicatorPhone.png");
    _label = Sprite::create("DialogCommunicatorTag.png");
    _box->setAnchorPoint(Vec2(0.0f, 0.5f));
    _phone->setPosition(Vec2(0.0f, 0.0f));
    _label->setAnchorPoint(Vec2(0.0f, 0.0f));
    // iPhone layout (scale 1; iPad doubles these).
    _label->setPosition(Vec2(22.0f, 9.0f));
    addChild(_box, 0);
    addChild(_phone, 1);
    _box->addChild(_label, 0);
    for (int x = 142; x != 151; x += 3)
    {
        auto* dot = Sprite::create("DialogCommunicatorDot.png");
        dot->setPosition(Vec2(static_cast<float>(x), static_cast<float>(1.0 * 10.5)));
        dot->setVisible(x == 142);
        _box->addChild(dot, 0);
        _dots.pushBack(dot);
    }
    auto* wiggle = Sequence::create(RotateBy::create(0.05f, -12.0f), RotateBy::create(0.05f, 12.0f), nullptr);
    _phone->runAction(
        RepeatForever::create(Sequence::create(Repeat::create(wiggle, 5), DelayTime::create(0.8f), nullptr)));
    _box->setScaleX(0.01f);
    _box->runAction(
        Sequence::create(ScaleTo::create(0.2f, 1.15f, 1.0f), ScaleTo::create(0.09f, 1.0f, 1.0f), nullptr));
    schedule([this](float) { updateDots(); }, 0.6f, "updateDots");
}

// PORT: -[DialogCommunicatorSprite updateDots]  @ 0x00016384
void DialogCommunicatorSprite::updateDots()
{
    int next = _dotIndex + 1;
    if (1 < _dotIndex)
        next = 0;
    _dotIndex = next;
    for (int i = 0; i != 3; ++i)
        _dots.at(i)->setVisible(i <= _dotIndex);
}

}  // namespace mm
