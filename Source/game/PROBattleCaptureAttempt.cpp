#include "game/PROBattleCaptureAttempt.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleCaptureAttempt initWithChipItemName:andChances:andMicromonName:]  @ 0x001720f8
bool PROBattleCaptureAttempt::initWithChipItemNameAndChancesAndMicromonName(const std::string& name0,
                                                                            float chances1,
                                                                            const std::string& name2)
{
    if (!Layer::init())
        return false;
    _chances       = chances1;
    _name          = name2;
    _segment       = 0;
    GameData* data = GameData::sharedData();
    _usingIPad     = data->ipad();
    _chip          = name0;
    data->setKnownCaptureAttempts(data->knownCaptureAttempts() + 1);
    showDex();
    schedule([this](float) { showBar(); }, 1.0f, "showBar");
    return true;
}

// PORT: -[PROBattleCaptureAttempt showDex]  @ 0x0017222c
void PROBattleCaptureAttempt::showDex()
{
    _dexSprite    = Sprite::create("PROBattleCaptureAttemptDex.png");
    const Size ws = winSize();
    _dexSprite->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f - (_usingIPad ? 50.0f : 25.0f)));
    addChild(_dexSprite, 0);
    _dexSprite->setOpacity(0);
    _dexSprite->runAction(Sequence::create(DelayTime::create(1.0f), FadeIn::create(0.3f),
                                           CallFunc::create([this] { showMonster(); }), nullptr));
    vibrateDexWithIntensity(0);
}

// PORT: -[PROBattleCaptureAttempt vibrateDexWithIntensity:]  @ 0x00172430
void PROBattleCaptureAttempt::vibrateDexWithIntensity(int intensity0)
{
    _dexSprite->setRotation(0.0f);
    _dexSprite->stopActionByTag(0x7b);
    if (intensity0 > 3)
        intensity0 = 3;
    // Each step rocks the dex further: swing out, back through the middle and out again, then rest.
    static const float angles[] = {3.0f, 6.0f, 10.0f, 14.0f};
    if (intensity0 < 0)
        return;
    const float angle = angles[intensity0];
    auto* rattle      = RepeatForever::create(Sequence::create(
        CallFunc::create([this] { sound(); }), RotateBy::create(0.06f, angle), RotateBy::create(0.12f, -2.0f * angle),
        RotateBy::create(0.06f, angle), DelayTime::create(0.75f), nullptr));
    rattle->setTag(0x7b);
    _dexSprite->runAction(rattle);
}

// PORT: -[PROBattleCaptureAttempt showMonster]  @ 0x0017275c
void PROBattleCaptureAttempt::showMonster()
{
    // A throwaway level 1 monster supplies the sprite; the sprite outlives it.
    ax::ValueMap data = GameData::sharedData()->generateDataForMicromonWithLevelAndGrowthRate(_name, 1, 0);
    auto* monster     = new PROBattleMonster();
    if (!monster->initWithDataAndDirection(data, "Front"))
    {
        delete monster;
        return;
    }
    Sprite* sprite = monster->sprite();
    AX_SAFE_RETAIN(sprite);
    _monsterSprite = sprite;
    // Keeps the sprite sheets loaded when the monster is released.
    monster->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(0x1c03)));
    _monsterSprite->removeFromParentAndCleanup(false);
    const std::string phonePosition = objc::str(at(monster->getCoreData(), "PhonePosition"));
    monster->release();

    _monsterSprite->runAction(FadeTo::create(0.3f, 180));
    _dexSprite->addChild(_monsterSprite);
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        _monsterSprite->setScale(0.35f);
    }
    else
    {
        _monsterSprite->stopAllActions();
        _monsterSprite->setScale(0.35f);
        _monsterSprite->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.5f, 0.35f, 0.39f), ScaleTo::create(0.8f, 0.35f, 0.35f), nullptr)));
        _monsterSprite->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(0.5f, Vec2(0.0f, _usingIPad ? 4.0f : 2.0f)),
                             MoveBy::create(0.8f, Vec2(0.0f, _usingIPad ? -4.0f : -2.0f)), nullptr)));
    }
    _monsterSprite->setPosition(Vec2::ZERO);
    if (!phonePosition.empty())
    {
        const ValueVector parts = objc::componentsSeparatedByString(phonePosition, ",");
        const int scale         = _usingIPad ? 2 : 1;
        _monsterSprite->setPosition(Vec2(static_cast<float>(objc::intValue(at(parts, 0)) * scale),
                                         static_cast<float>(objc::intValue(at(parts, 1)) * scale)));
    }
    AX_SAFE_RELEASE(_monsterSprite);
    _monsterSprite->runAction(RepeatForever::create(
        Sequence::create(JumpBy::create(0.65f, Vec2::ZERO, 10.0f, 2), DelayTime::create(0.5f), nullptr)));
}

// PORT: -[PROBattleCaptureAttempt showBar]  @ 0x00172d68
void PROBattleCaptureAttempt::showBar()
{
    unschedule("showBar");
    const Size ws = winSize();
    _barOverlay   = Sprite::create("PROBattleCaptureAttemptBarOverlay.png");
    _barOverlay->setPosition(Vec2(ws.width * 0.5f, _usingIPad ? 540.0f : 270.0f));
    addChild(_barOverlay, 2);
    _bar = Sprite::create("PROBattleCaptureAttemptBar.png");
    _bar->setAnchorPoint(Vec2(0.0f, 0.5f));
    const float unit = _usingIPad ? 2.0f : 1.0f;
    _bar->setPosition(Vec2(ws.width * 0.5f - 130.0f * unit - 3.0f * unit, 271.0f * unit));
    if (_usingIPad)
    {
        // The iPad layout sits 75 points higher.
        const Vec2 overlayPos = _barOverlay->getPosition();
        _barOverlay->setPosition(Vec2(overlayPos.x, overlayPos.y + 75.0f));
        const Vec2 barPos = _bar->getPosition();
        _bar->setPosition(Vec2(barPos.x, barPos.y + 75.0f));
    }
    addChild(_bar, 1);
    _bar->setColor(Color3B(255, 0, 0));
    _bar->setScaleX(0.0f);
    GameData* data = GameData::sharedData();
    if (data->lowQualityMode() && !data->ultraLowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    auto* background = Sprite::create("PROBattleCaptureAttemptBarBG.png");
    if (data->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    background->setAnchorPoint(Vec2(0.0f, 0.5f));
    background->setPosition(_bar->getPosition());
    addChild(background, 0);
    decideSuccess();
    fillBar();
    setLabel("Processing data...");
}

// PORT: -[PROBattleCaptureAttempt decideSuccess]  @ 0x001731b8
void PROBattleCaptureAttempt::decideSuccess()
{
    const float roll = static_cast<float>(randomUniform(100));
    _success         = roll < _chances;
    if (_success)
    {
        _growthTarget = 100;
        return;
    }
    // A failed attempt stalls at a random third or two thirds of the bar.
    const uint32_t coin = randomUniform(2);
    _growthTarget       = coin == 1 ? 0x42 : 0x21;
}

// PORT: -[PROBattleCaptureAttempt fillBar]  @ 0x00173250
void PROBattleCaptureAttempt::fillBar()
{
    const float fraction = static_cast<float>(static_cast<double>(_growthTarget) * 0.01);
    const float pause    = static_cast<float>(static_cast<double>(randomUniform(5)) * 0.08 + 0.7);
    int segments         = 1;
    if (_growthTarget == 100)
    {
        _bar->runAction(Sequence::create(DelayTime::create(2.7f), DelayTime::create(pause),
                                         TintTo::create(2.7f, 255, 255, 0), DelayTime::create(pause),
                                         TintTo::create(2.7f, 0, 255, 0), nullptr));
        const double third = static_cast<double>(fraction) / 3.0;
        _bar->runAction(Sequence::create(
            ScaleTo::create(2.7f, static_cast<float>(third), 1.0f), DelayTime::create(pause),
            CallFunc::create([this] { segmentMade(); }), ScaleTo::create(2.7f, static_cast<float>(third + third), 1.0f),
            DelayTime::create(pause), CallFunc::create([this] { segmentMade(); }),
            ScaleTo::create(2.7f, fraction, 1.0f), CallFunc::create([this] { segmentMade(); }), nullptr));
        segments = 3;
    }
    else if (_growthTarget == 0x42)
    {
        _bar->runAction(Sequence::create(DelayTime::create(2.7f), DelayTime::create(pause),
                                         TintTo::create(2.7f, 255, 255, 0), nullptr));
        _bar->runAction(Sequence::create(ScaleTo::create(2.7f, fraction * 0.5f, 1.0f), DelayTime::create(pause),
                                         CallFunc::create([this] { segmentMade(); }),
                                         ScaleTo::create(2.7f, fraction, 1.0f),
                                         CallFunc::create([this] { segmentMade(); }), nullptr));
        segments = 2;
    }
    else if (_growthTarget == 0x21)
    {
        _bar->runAction(Sequence::create(ScaleTo::create(2.7f, fraction, 1.0f),
                                         CallFunc::create([this] { segmentMade(); }), nullptr));
    }
    const float total = static_cast<float>(segments) * 2.7f + pause * static_cast<float>(segments - 1);
    schedule([this](float) { reportResult(); }, static_cast<float>(static_cast<double>(total) + 2.8), "reportResult");
}

// PORT: -[PROBattleCaptureAttempt reportResult]  @ 0x00173804
void PROBattleCaptureAttempt::reportResult()
{
    unschedule("reportResult");
    auto* scene = dynamic_cast<PROBattleScene*>(getParent());
    if (!_success)
    {
        if (scene)
            scene->failToCaptureMonster();
        Audio::shared().playEffect("CaptureFail.wav");
    }
    else
    {
        if (scene)
            scene->captureMonster();
        Audio::shared().stopBackgroundMusic();
        Audio::shared().playEffect("CaptureSuccess.mp3");
    }
    removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleCaptureAttempt setLabel:]  @ 0x00173ad4
void PROBattleCaptureAttempt::setLabel(const std::string& label0)
{
    if (!_label)
    {
        _label = Label::createWithBMFont("KarnivoreBlack22.fnt", label0);
        _label->setAnchorPoint(Vec2(0.0f, 0.5f));
        const Vec2 barPos = _bar->getPosition();
        _label->setPosition(Vec2(barPos.x + (_usingIPad ? 10.0f : 5.0f), barPos.y));
        addChild(_label, 1000);
        _label->setScale(0.8f);
    }
    _label->setString(label0);
}

// PORT: -[PROBattleCaptureAttempt segmentMade]  @ 0x00173c34
void PROBattleCaptureAttempt::segmentMade()
{
    const int finished = _segment;
    _segment           = finished + 1;
    bool corrupted     = false;
    if (finished == 1)
    {
        if (_growthTarget < 0x43)
            corrupted = true;
        else
            setLabel("Transferring information...");
    }
    else if (finished == 0)
    {
        if (_growthTarget < 0x22)
            corrupted = true;
        else
            setLabel("Analyzing micromon data...");
    }
    if (corrupted)
    {
        setLabel("Data corruption encountered!");
        _bar->stopAllActions();
        _bar->runAction(ScaleTo::create(0.8f, 1.0f, 1.0f));
        _bar->runAction(TintTo::create(0.8f, 255, 0, 0));
    }
    vibrateDexWithIntensity(_segment);
}

// PORT: -[PROBattleCaptureAttempt sound]  @ 0x00173d84
void PROBattleCaptureAttempt::sound()
{
    Audio::shared().playEffect("CaptureJiggle.wav");
}

}  // namespace mm
