#include "game/ChaosLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ChaosLayer init]  @ 0x001c6ea8
bool ChaosLayer::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"Chaos"]: no equivalent in Axmol.
    _usingIPad = GameData::sharedData()->ipad();
    _index     = 1;
    loadBlack();
    return true;
}

// PORT: -[ChaosLayer loadBlack]  @ 0x001c6f70
void ChaosLayer::loadBlack()
{
    _black = fullScreenSprite("BlackScreen.png");
    _black->setAnchorPoint(Vec2::ZERO);
    _black->setPosition(Vec2::ZERO);
    _black->setOpacity(0);
    _black->runAction(Sequence::create(FadeTo::create(1.0f, 255), DelayTime::create(1.0f),
                                       CallFunc::create([this] { nextSprite(); }), nullptr));
    addChild(_black, 0);
}

// PORT: -[ChaosLayer loadSprite]  @ 0x001c70d4
void ChaosLayer::loadSprite()
{
    if (_sprite)
    {
        _sprite->removeFromParentAndCleanup(true);
        _sprite = nullptr;
    }
    _sprite = Sprite::create(nsformat("Chaos%d.png", _index));
    _sprite->setAnchorPoint(Vec2::ZERO);
    _sprite->setPosition(Vec2(0.0f, 0.0f));
    _sprite->setOpacity(0);
    auto* excl = Sprite::create(nsformat("ChaosExclamation%d.png", _index));
    excl->setAnchorPoint(Vec2::ZERO);
    excl->setPosition(Vec2::ZERO);
    excl->setOpacity(0);
    excl->setTag(100);
    _sprite->addChild(excl);
    addChild(_sprite, 1);
    if (_usingIPad)
        _sprite->setScale(1.2f);
}

// PORT: -[ChaosLayer nextSprite]  @ 0x001c7290
void ChaosLayer::nextSprite()
{
    if (_index > 4)
    {
        _black->runAction(Sequence::create(FadeTo::create(1.5f, 0), CallFunc::create([this] { finish(); }), nullptr));
        return;
    }
    loadSprite();
    float dy = _usingIPad ? -100.0f : -50.0f;
    _sprite->runAction(Sequence::create(FadeTo::create(1.0f, 255), DelayTime::create(1.0f),
                                        MoveBy::create(2.0f, Vec2(0.0f, dy)), DelayTime::create(1.0f),
                                        CallFunc::create([this] { shakeSprite(); }), DelayTime::create(3.0f),
                                        CallFunc::create([this] { fadingSpriteOut(); }), FadeTo::create(1.5f, 0),
                                        DelayTime::create(1.0f), CallFunc::create([this] { nextSprite(); }), nullptr));
    _index++;
}

// PORT: -[ChaosLayer shakeSprite]  @ 0x001c751c
void ChaosLayer::shakeSprite()
{
    float d = _usingIPad ? 30.0f : 15.0f;
    _sprite->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.035f, Vec2(0.0f, d)), DelayTime::create(0.01f),
                         MoveBy::create(0.035f, Vec2(0.0f, -d)), DelayTime::create(0.01f), nullptr)));
    if (auto* excl = _sprite->getChildByTag(100))
        static_cast<Sprite*>(excl)->setOpacity(0xff);
    if (GameData::sharedData()->canVibrate())
        Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
}

// PORT: -[ChaosLayer fadingSpriteOut]  @ 0x001c76c8
void ChaosLayer::fadingSpriteOut()
{
    if (auto* excl = _sprite->getChildByTag(100))
        static_cast<Sprite*>(excl)->runAction(FadeTo::create(1.5f, 0));
}

// PORT: -[ChaosLayer finish]  @ 0x001c7728
void ChaosLayer::finish()
{
    removeFromParentAndCleanup(true);
}

}  // namespace mm
