#include "game/PROBattleIntro.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleIntro initWithType:]  @ 0x001dd410
bool PROBattleIntro::initWithType(int type0)
{
    if (!ax::Layer::init())
        return false;
    _introType = type0;
    _usingIPad = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[PROBattleIntro start]  @ 0x001dd48c
void PROBattleIntro::start()
{
    const float w = winSize().width;
    const float h = winSize().height;
    // cocos2d 1.x pixel formats: 6 = RGBA4444, 7 = RGB5A1 (the low quality default).
    bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);

    _bg = Sprite::create("PROBattleIntroBG.png");
    _bg->setPosition(Vec2(w * 0.5f, h * 0.5f + (_usingIPad ? 20.0f : 10.0f)));
    addChild(_bg, 0);

    if (lowQuality)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);

    // The two bars start off screen on opposite sides, the message sits off screen to the left.
    _top = Sprite::create("PROBattleIntroLine.png");
    _top->setAnchorPoint(Vec2::ZERO);
    _top->setPosition(Vec2(-w, _usingIPad ? 78.0f : 39.0f));
    _bg->addChild(_top, 0);

    _bottom = Sprite::create("PROBattleIntroLine.png");
    _bottom->setAnchorPoint(Vec2::ZERO);
    _bottom->setPosition(Vec2(_bg->getContentSize().width + w, _usingIPad ? 16.0f : 8.0f));
    _bg->addChild(_bottom, 0);
    _bottom->setRotation(180.0f);

    const char* msgFile = "PROBattleIntroMSG3.png";
    if (_introType == 0)
        msgFile = "PROBattleIntroMSG1.png";
    else if (_introType == 1)
        msgFile = "PROBattleIntroMSG2.png";
    _msg       = Sprite::create(msgFile);
    float msgX = 0.0f;
    if (!_usingIPad)
        msgX = GameData::sharedData()->iphone5() ? 0.0f : 70.0f;
    _msg->setPosition(Vec2(msgX - w, _bg->getContentSize().height * 0.5f));
    _bg->addChild(_msg, 0);

    _msg->runAction(Sequence::create(MoveBy::create(0.4f, Vec2(w + w * 0.5f, 0.0f)), DelayTime::create(0.3f),
                                     CallFunc::create([this] { blink(); }), DelayTime::create(0.5f),
                                     MoveBy::create(0.4f, Vec2(w, 0.0f)), nullptr));
    _top->runAction(Sequence::create(MoveBy::create(0.4f, Vec2(w, 0.0f)), DelayTime::create(0.3f),
                                     DelayTime::create(0.5f), MoveBy::create(0.4f, Vec2(-w, 0.0f)), nullptr));
    _bottom->runAction(Sequence::create(MoveBy::create(0.4f, Vec2(-w, 0.0f)), DelayTime::create(0.3f),
                                        DelayTime::create(0.5f), MoveBy::create(0.4f, Vec2(w, 0.0f)), nullptr));
    _bg->runAction(Sequence::create(DelayTime::create(1.2f), FadeTo::create(0.01f, 0), nullptr));
    schedule([this](float) { finish(); }, 1.8f, "finish");
}

// PORT: -[PROBattleIntro finish]  @ 0x001ddda4
void PROBattleIntro::finish()
{
    unschedule("finish");
    removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleIntro blink]  @ 0x001ddde0
void PROBattleIntro::blink()
{
    // A white copy of the message flashes over it and fades out.
    const char* file = "PROBattleIntroMSG3White.png";
    if (_introType == 0)
        file = "PROBattleIntroMSG1White.png";
    else if (_introType == 1)
        file = "PROBattleIntroMSG2White.png";
    auto sprite = Sprite::create(file);
    sprite->setPosition(_msg ? _msg->getPosition() : Vec2::ZERO);
    _bg->addChild(sprite, 100);
    sprite->runAction(
        Sequence::create(FadeOut::create(0.3f), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
}

// PORT: -[PROBattleIntro killSprite:]  @ 0x001ddf3c
void PROBattleIntro::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

}  // namespace mm
