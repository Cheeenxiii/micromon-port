#include "game/AnimationEngine.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Effect sprites that grow upward are anchored at the middle of their bottom edge.
const Vec2 kBottomCenter(0.5f, 0.0f);
}  // namespace

// PORT: -[AnimationEngine animation_scratch]  @ 0x0015fc70
void AnimationEngine::animation_scratch()
{
    scheduleSoundWithFileWithDelay("scratch_demo.mp3", 0.1f);
    const int s     = _usingIPad ? 2 : 1;
    const int width = _usingIPad ? 130 : 65;
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            auto* claw = Sprite::create("Scratch1.png");
            if (i == 0)
                claw->setFlippedX(true);
            claw->setAnchorPoint(Vec2((float)i, 1.0f));
            float x = (float)(0 - width) + (float)(i * width * 2);
            float y = claw->getContentSize().height - (float)(s * 25) - (float)(j * 30 * s);
            claw->setPosition(Vec2(x, y));
            claw->setScale(0.0f);
            claw->runAction(Sequence::create(DelayTime::create((float)((double)i * 0.2)),
                                             ScaleTo::create(0.17f, _targetDirection == 0 ? 1.3f : 1.0f),
                                             DelayTime::create((float)((double)j * 0.2 + 0.1)), FadeOut::create(0.4f),
                                             nullptr));
            addChild(claw, 0);
        }
    }
    scheduleFinish(2.67f);
}

// PORT: -[AnimationEngine animation_splash]  @ 0x001602e0
void AnimationEngine::animation_splash()
{
    scheduleSoundWithFileWithDelay("splash_demo.wav", 0.1f);
    const int width = _usingIPad ? 120 : 60;
    for (int i = 0; i < 4; ++i)
    {
        auto* drop = Sprite::create("Splash1.png");
        float x    = (float)(0 - width) + (float)randomUniform(width * 2);
        float y    = (float)(0 - width) + (float)randomUniform(width * 2);
        drop->setPosition(Vec2(x, y));
        drop->setScale(0.0f);
        drop->setOpacity(0);
        float delay = (float)((double)i * 0.05);
        drop->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.19f, 110), nullptr));
        drop->runAction(Sequence::create(DelayTime::create(delay),
                                         ScaleTo::create(0.19f, _targetDirection == 0 ? 0.9f : 0.7f),
                                         DelayTime::create(0.7f), FadeTo::create(0.9f, 0), nullptr));
        addChild(drop, 0);
    }
    scheduleFinish(2.99f);
}

// PORT: -[AnimationEngine animation_waterdrill]  @ 0x00160b08
void AnimationEngine::animation_waterdrill()
{
    scheduleSoundWithFileWithDelay("waterdrill_demo.wav", 0.1f);
    cacheFrames("anim_WaterDrill.plist");
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 60);
        y = (float)(s * 130);
    }
    else
    {
        x = (float)(s * -110);
        y = (float)(s * 100);
    }
    auto* drill = Sprite::createWithSpriteFrameName("WaterDrill_1.png");
    drill->setAnchorPoint(Vec2(0.5f, 0.5f));
    drill->setPosition(Vec2(x, y));
    drill->setOpacity(0);
    drill->setScale(_targetDirection == 0 ? 0.6f : 0.3f);
    drill->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("WaterDrill", 6, 0.04f)));
    drill->runAction(Sequence::create(FadeIn::create(0.2f), DelayTime::create(0.4f), FadeOut::create(0.2f), nullptr));
    drill->runAction(
        Sequence::create(DelayTime::create(0.02f), ScaleTo::create(0.7f, _targetDirection == 0 ? 2.2f : 1.9f),
                         DelayTime::create(0.4f), ScaleTo::create(0.2f, _targetDirection == 0 ? 0.6f : 0.3f), nullptr));
    // The drill dips down toward the target and comes back, mirrored when it points the other way.
    const float side = _targetDirection == 0 ? 1.0f : 0.0f;
    const float unit = (float)(s * 100);
    const float half = (float)(s * 50);
    drill->runAction(Sequence::create(
        MoveBy::create(0.2f, Vec2((float)((double)half - (double)unit * side), -half)), DelayTime::create(0.4f),
        MoveBy::create(0.2f, Vec2((float)(-(double)half + (double)unit * side), half)), nullptr));
    addChild(drill, 0);
    drill->setFlippedX(_targetDirection == 0);
    double shift = 0.0;
    if (_targetDirection == 0)
        shift = _usingIPad ? 180.0 : 90.0;
    drill->setPosition(Vec2((float)((double)drill->getPosition().x + shift), drill->getPosition().y));
    scheduleFinish(2.0f);
}

// PORT: -[AnimationEngine animation_retribution]  @ 0x0016145c
void AnimationEngine::animation_retribution()
{
    scheduleSoundWithFileWithDelay("Recover2.wav", 0.1f);
    cacheFrames("anim_Retribution.plist");
    auto* sprite = Sprite::createWithSpriteFrameName("Retribution_1.png");
    sprite->setPosition(Vec2::ZERO);
    sprite->setScale(_targetDirection == 0 ? 3.3f : 2.8f);
    sprite->runAction(Sequence::create(animateActionWithNameAndFramesAndDelay("Retribution", 13, 0.04f),
                                       FadeOut::create(0.02f), nullptr));
    sprite->setFlippedX(_targetDirection == 0);
    sprite->runAction(Sequence::create(
        DelayTime::create(0.07f), ScaleTo::create(0.05f, _targetDirection == 0 ? 4.6f : 3.8f), DelayTime::create(0.04f),
        ScaleTo::create(0.05f, _targetDirection == 0 ? 3.3f : 2.8f), nullptr));
    scheduleFinish(2.54f);
    addChild(sprite, 0);
}

// PORT: -[AnimationEngine animation_safebet]  @ 0x00162ac0
void AnimationEngine::animation_safebet()
{
    scheduleSoundWithFileWithDelay("Ice2.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.4f);
    const int s     = _usingIPad ? 2 : 1;
    const int width = _usingIPad ? 64 : 32;
    for (int i = 0; i < 6; ++i)
    {
        auto* chip = Sprite::create(nsformat("SafeBet%d.png", (int)(randomUniform(3) + 1)));
        float side = (float)randomUniform(width);
        float x, y;
        if (i < 3)
        {
            x = side;
            y = (float)(0 - width) + (float)randomUniform(width * 2);
        }
        else
        {
            x = 0.0f - side;
            y = (float)(0 - width) + (float)randomUniform(width * 2);
        }
        chip->setPosition(Vec2(x, y));
        chip->setScale((float)((double)randomUniform(10) * 0.05 + 0.4));
        chip->setRotation((float)randomUniform(360));
        chip->runAction(
            RepeatForever::create(RotateBy::create((float)((double)randomUniform(10) * 0.05 + 0.6), 360.0f)));
        // Chips on the right of the target jump right, the others jump left.
        float jumpX = chip->getPosition().x >= 0.0f ? (float)(s * 75) : (float)(s * -75);
        chip->runAction(JumpBy::create(1.0f, Vec2(jumpX, (float)(s * -50)), _usingIPad ? 110.0f : 55.0f, 2));
        chip->runAction(Sequence::create(DelayTime::create(0.7f), FadeOut::create(0.3f), nullptr));
        addChild(chip, 0);
    }
    scheduleFinish(5.8f);
}

// PORT: -[AnimationEngine animation_turtle]  @ 0x00163328
void AnimationEngine::animation_turtle()
{
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Ice4b.wav", 0.3f);
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 30);
        y = (float)(s * 25);
    }
    else
    {
        x = (float)(s * -25);
        y = 0.0f;
    }
    auto* turtle = Sprite::create("TurtleSprite.png");
    turtle->setPosition(Vec2(x, y));
    turtle->setFlippedX(_targetDirection == 0);
    addChild(turtle);
    float scale = _targetDirection == 0 ? 1.5f : 1.3f;
    turtle->setScale(0.01f);
    turtle->setOpacity(0);
    turtle->runAction(FadeTo::create(0.45f, 255));
    turtle->runAction(Sequence::create(ScaleTo::create(0.2f, scale),
                                       ScaleTo::create(0.1f, (float)((double)scale + -0.4)), DelayTime::create(1.0f),
                                       FadeOut::create(0.5f), nullptr));
    scheduleFinish(2.65f);
}

// PORT: -[AnimationEngine animation_powerray]  @ 0x00163908
void AnimationEngine::animation_powerray()
{
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        scheduleSoundWithFileWithDelay("Explosion1.wav", 0.3f);
        scheduleSoundWithFileWithDelay("Explosion1.wav", 0.6f);
        const int s = _usingIPad ? 2 : 1;
        float x, y;
        if (_targetDirection == 0)
        {
            x = (float)(s * -300);
            y = (float)(s * -30);
        }
        else
        {
            x = (float)(s * -285);
            y = (float)(s * -85);
        }
        auto* ray = mm::create<SpawnAnimation>([](SpawnAnimation* o) { return o->initForPowerRay(); });
        ray->setPosition(Vec2(x, y));
        addChild(ray, 1000);
        ray->getBody()->setColor(Color3B(0xff, 0x4b, 0x69));
        ray->setScale(_targetDirection == 0 ? 1.2f : 0.9f);
    }
    else
    {
        cacheFrames("anim_PowerRay.plist");
        const int s = _usingIPad ? 2 : 1;
        float x, y;
        if (_targetDirection == 0)
        {
            x = 0.0f;
            y = (float)(s * 35);
        }
        else
        {
            x = (float)(s * 10);
            y = x;
        }
        for (int i = 0; i < 2; ++i)
        {
            auto* ray = Sprite::createWithSpriteFrameName("PowerRay_1.png");
            ray->setPosition(Vec2(x, y));
            ray->setScale(_targetDirection == 0 ? 2.8f : 2.3f);
            ray->runAction(animateActionWithNameAndFramesAndDelay("PowerRay", 10, 0.04f));
            ray->setFlippedX(_targetDirection == 1);
            ray->runAction(Sequence::create(DelayTime::create(0.4f), FadeTo::create(0.8f, 0), nullptr));
            addChild(ray, 0);
        }
    }
    scheduleFinish(2.16f);
}

// PORT: -[AnimationEngine animation_tsunami]  @ 0x00163fb4
void AnimationEngine::animation_tsunami()
{
    scheduleSoundWithFileWithDelay("Water1.wav", 0.1f);
    cacheFrames("anim_Tsunami.plist");
    float y = 0.0f;
    if (_targetDirection == 0)
        y = _usingIPad ? 30.0f : 15.0f;
    auto* surge = Sprite::createWithSpriteFrameName("Tsunami_1.png");
    surge->setPosition(Vec2(0.0f, y));
    surge->setScale(_targetDirection == 0 ? 2.8f : 2.3f);
    surge->runAction(animateActionWithNameAndFramesAndDelay("Tsunami", 11, 0.05f));
    surge->setFlippedX(_targetDirection == 0);
    surge->runAction(Sequence::create(DelayTime::create(0.5f), FadeTo::create(0.2f, 0), nullptr));
    addChild(surge, 0);
    scheduleFinish(1.5f);
}

// PORT: -[AnimationEngine animation_smokescreen]  @ 0x00164218
void AnimationEngine::animation_smokescreen()
{
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.4f);
    float base = 0.0f;
    if (_targetDirection == 0)
        base = _usingIPad ? -40.0f : -20.0f;
    const float scale = _targetDirection == 0 ? 0.4f : 0.2f;
    const int width   = _usingIPad ? 120 : 60;
    for (int i = 0; i < 7; ++i)
    {
        auto* smoke = Sprite::create("SmokeSprite.png");
        int trim    = _usingIPad ? 60 : 30;
        float x     = (float)(0 - width) + (float)randomUniform(width * 2);
        int trimY   = _usingIPad ? 60 : 30;
        float y     = (base - (float)(width - trim)) + (float)randomUniform((width - trimY) * 2);
        smoke->setPosition(Vec2(x, y));
        addChild(smoke);
        smoke->setOpacity(0);
        smoke->setScale(scale);
        float delay = (float)((double)i * 0.06);
        smoke->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 120), DelayTime::create(0.3f),
                                          FadeTo::create(0.75f, 0), nullptr));
        smoke->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(1.2f, 2.5f), nullptr));
    }
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_poisongas]  @ 0x00164570
void AnimationEngine::animation_poisongas()
{
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Water3.wav", 0.1f);
    float base = 0.0f;
    if (_targetDirection == 0)
        base = _usingIPad ? -40.0f : -20.0f;
    const float scale = _targetDirection == 0 ? 0.4f : 0.2f;
    const int width   = _usingIPad ? 120 : 60;
    const int s       = _usingIPad ? 2 : 1;
    for (int i = 0; i < 7; ++i)
    {
        auto* gas = Sprite::create("PoisonGasSprite.png");
        int trim  = _usingIPad ? 60 : 30;
        float x   = (float)(0 - width) + (float)randomUniform(width * 2);
        int trimY = _usingIPad ? 60 : 30;
        float y   = (base - (float)(width - trim)) + (float)randomUniform((width - trimY) * 2);
        gas->setPosition(Vec2(x, y));
        addChild(gas);
        gas->setOpacity(0);
        gas->setScale(scale);
        float delay = (float)((double)i * 0.06);
        gas->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 120), DelayTime::create(0.3f),
                                        FadeTo::create(0.75f, 0), nullptr));
        gas->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(1.2f, 2.5f), nullptr));
        for (int j = 0; j < 5; ++j)
        {
            // The bubbles are placed around the bubble sprite's own position, not the cloud's.
            auto* bubble = Sprite::create("PoisonGasBubble.png");
            float bx = bubble->getPosition().x - (_usingIPad ? 160.0f : 80.0f) + (float)(s * (int)randomUniform(160));
            float by = bubble->getPosition().y - (_usingIPad ? 110.0f : 55.0f) + (float)(s * (int)randomUniform(70));
            bubble->setPosition(Vec2(bx, by));
            addChild(bubble, 1);
            bubble->setOpacity(0);
            bubble->setScale((float)((double)randomUniform(10) * 0.03 + 0.8));
            bubble->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 120),
                                               DelayTime::create(0.3f), FadeTo::create(0.75f, 0), nullptr));
            bubble->runAction(Sequence::create(
                DelayTime::create(delay), MoveBy::create(1.55f, Vec2(0.0f, _usingIPad ? 180.0f : 90.0f)), nullptr));
        }
    }
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_rockwall]  @ 0x00165b38
void AnimationEngine::animation_rockwall()
{
    scheduleSoundWithFileWithDelay("QuakeStereo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Quake.wav", 0.5f);
    const int s = _usingIPad ? 2 : 1;
    int x, baseY;
    if (_targetDirection == 0)
    {
        x     = s * 55;
        baseY = s * 5;
    }
    else
    {
        x     = s * -15;
        baseY = s * -60;
    }
    for (int i = 0; i < 3; ++i)
    {
        auto* wall = Sprite::create(nsformat("RockWall%d.png", i + 1));
        wall->setPosition(Vec2((float)x, (float)baseY + (float)(i * 50 * s)));
        wall->setScale(_targetDirection == 0 ? 1.3f : 1.1f);
        wall->setOpacity(0);
        double delay = (double)i * 0.25;
        wall->runAction(Sequence::create(DelayTime::create((float)delay), FadeTo::create(0.3f, 255),
                                         DelayTime::create((float)(1.2 - delay)), FadeTo::create(0.8f, 0), nullptr));
        addChild(wall, 0);
    }
    scheduleFinish(5.0f);
    // Walls rising in front of the target are drawn behind the other layers.
    if (_targetDirection == 0 && getParent())
        getParent()->reorderChild(this, -1);
}

// PORT: -[AnimationEngine animation_tornado]  @ 0x00165e80
void AnimationEngine::animation_tornado()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.4f);
    cacheFrames("anim_Tornado.plist");
    const int s   = _usingIPad ? 2 : 1;
    auto* tornado = Sprite::createWithSpriteFrameName("Tornado_1.png");
    tornado->setPosition(Vec2((float)(s * -30), (float)(s * -70)));
    tornado->setAnchorPoint(kBottomCenter);
    tornado->setScale(_targetDirection == 0 ? 2.2f : 1.8f);
    tornado->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Tornado", 12, 0.03f)));
    tornado->setFlippedX(_targetDirection == 0);
    tornado->runAction(
        Sequence::create(FadeTo::create(0.3f, 220), DelayTime::create(1.2f), FadeTo::create(0.8f, 0), nullptr));
    const float drift = _usingIPad ? 140.0f : 70.0f;
    tornado->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(1.0f, Vec2(drift, 0.0f)), MoveBy::create(1.0f, Vec2(-drift, 0.0f)), nullptr)));
    addChild(tornado, 0);
    scheduleFinish(3.3f);
}

// PORT: -[AnimationEngine animation_windtunnel]  @ 0x0016621c
void AnimationEngine::animation_windtunnel()
{
    scheduleSoundWithFileWithDelay("Wind3.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Wind1.wav", 0.5f);
    cacheFrames("anim_WindTunnel.plist");
    auto* tunnel = Sprite::createWithSpriteFrameName("WindTunnel_1.png");
    tunnel->setPosition(Vec2::ZERO);
    tunnel->setScale(_targetDirection == 0 ? 4.7f : 3.8f);
    tunnel->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("WindTunnel", 8, 0.02f)));
    tunnel->setFlippedX(_targetDirection == 0);
    tunnel->setOpacity(0);
    tunnel->runAction(
        Sequence::create(FadeTo::create(0.3f, 255), DelayTime::create(0.8f), FadeTo::create(0.5f, 0), nullptr));
    addChild(tunnel, 0);
    scheduleFinish(2.6f);
    // The tunnel is drawn behind the other layers of the battle scene.
    if (getParent())
        getParent()->reorderChild(this, -1);
}

// PORT: -[AnimationEngine animation_snakeeyes]  @ 0x001664e8
void AnimationEngine::animation_snakeeyes()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.4f);
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * 60 : s * 25;
    auto* eyes  = Sprite::create("SnakeEyes.png");
    eyes->setPosition(Vec2(0.0f, (float)y));
    eyes->setFlippedX(_targetDirection == 0);
    addChild(eyes);
    float scale = _targetDirection == 0 ? 1.5f : 1.3f;
    eyes->setScaleX(scale);
    eyes->setScaleY(0.1f);
    eyes->runAction(Sequence::create(ScaleTo::create(0.08f, scale, scale), DelayTime::create(0.08f),
                                     CallFuncN::create([this](Node* n) { helper_snakeeyes(n); }), nullptr));
    scheduleFinish(1.96f);
}

// PORT: -[AnimationEngine animation_piercingdrill]  @ 0x001668c0
void AnimationEngine::animation_piercingdrill()
{
    scheduleSoundWithFileWithDelay("waterdrill_demo.wav", 0.1f);
    cacheFrames("anim_PiercingDrill.plist");
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 60);
        y = (float)(s * 130);
    }
    else
    {
        x = (float)(s * -110);
        y = (float)(s * 100);
    }
    auto* drill = Sprite::createWithSpriteFrameName("PiercingDrill_1.png");
    drill->setAnchorPoint(Vec2(0.5f, 0.5f));
    drill->setPosition(Vec2(x, y));
    drill->setOpacity(0);
    drill->setScale(_targetDirection == 0 ? 0.6f : 0.3f);
    drill->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("PiercingDrill", 5, 0.04f)));
    drill->runAction(Sequence::create(FadeIn::create(0.2f), DelayTime::create(0.4f), FadeOut::create(0.2f), nullptr));
    drill->runAction(
        Sequence::create(DelayTime::create(0.02f), ScaleTo::create(0.7f, _targetDirection == 0 ? 2.2f : 1.9f),
                         DelayTime::create(0.4f), ScaleTo::create(0.2f, _targetDirection == 0 ? 0.6f : 0.3f), nullptr));
    // The drill dips down toward the target and comes back, mirrored when it points the other way.
    const float side = _targetDirection == 0 ? 1.0f : 0.0f;
    const float unit = (float)(s * 100);
    const float half = (float)(s * 50);
    drill->runAction(Sequence::create(
        MoveBy::create(0.2f, Vec2((float)((double)half - (double)unit * side), -half)), DelayTime::create(0.4f),
        MoveBy::create(0.2f, Vec2((float)(-(double)half + (double)unit * side), 50.0f)), nullptr));
    addChild(drill, 0);
    drill->setFlippedX(_targetDirection == 0);
    double shift = 0.0;
    if (_targetDirection == 0)
        shift = _usingIPad ? 180.0 : 90.0;
    drill->setPosition(Vec2((float)((double)drill->getPosition().x + shift), drill->getPosition().y));
    scheduleFinish(2.0f);
}

// PORT: -[AnimationEngine animation_slash]  @ 0x00167100
void AnimationEngine::animation_slash()
{
    scheduleSoundWithFileWithDelay("Slash1.wav", 0.1f);
    cacheFrames("anim_Slash.plist");
    float x = 0.0f;
    float y = 0.0f;
    if (_targetDirection != 0)
    {
        const int s = _usingIPad ? 2 : 1;
        x           = (float)(s * -25);
        y           = (float)(s * 10);
    }
    auto* slash = Sprite::createWithSpriteFrameName("Slash_1.png");
    slash->setPosition(Vec2(x, y));
    slash->setScale(_targetDirection == 0 ? 1.8f : 1.6f);
    slash->runAction(animateActionWithNameAndFramesAndDelay("Slash", 5, 0.03f));
    slash->runAction(Sequence::create(DelayTime::create(0.12f), FadeOut::create(0.7f), nullptr));
    addChild(slash, 0);
    slash->setFlippedX(_targetDirection == 0);
    if (_targetDirection == 1)
        slash->setRotation(45.0f);
    scheduleFinish(2.12f);
}

// PORT: -[AnimationEngine animation_volcano]  @ 0x001673a8
void AnimationEngine::animation_volcano()
{
    scheduleSoundWithFileWithDelay("QuakeStereo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.4f);
    scheduleSoundWithFileWithDelay("Fire2.wav", 0.8f);
    scheduleSoundWithFileWithDelay("Mineral1.wav", 1.0f);
    scheduleSoundWithFileWithDelay("Fire3.wav", 1.3f);
    const int s          = _usingIPad ? 2 : 1;
    const float top      = _usingIPad ? 240.0f : 120.0f;
    const double minSize = _targetDirection == 0 ? 1.0 : 0.7;
    for (int i = 0; i < 12; ++i)
    {
        auto* rock = Sprite::create("VolcanoSprite.png");
        rock->setScale((float)(minSize + (double)randomUniform(10) * 0.05));
        float x;
        if (_targetDirection == 0)
            x = (float)(s * 10) + (float)randomUniform(_usingIPad ? 400 : 200);
        else
            x = (float)0 - (float)(s * 210) + (float)randomUniform(_usingIPad ? 400 : 200);
        rock->setPosition(Vec2(x, top));
        rock->setOpacity(0);
        float delay = (float)((double)i * 0.08);
        rock->runAction(Sequence::create(DelayTime::create(delay),
                                         FadeTo::create(0.05f, (uint8_t)(170 + randomUniform(85))), nullptr));
        int sideX = _targetDirection == 0 ? -200 : 200;
        rock->runAction(Sequence::create(DelayTime::create(delay),
                                         MoveBy::create(0.3f, Vec2((float)(sideX * s), _usingIPad ? -380.0f : -190.0f)),
                                         nullptr));
        rock->runAction(
            Sequence::create(DelayTime::create(delay), DelayTime::create(0.15f), FadeTo::create(0.15f, 0), nullptr));
        addChild(rock, 0);
        rock->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(2.26f);
}

// PORT: -[AnimationEngine animation_meteor]  @ 0x00167840
void AnimationEngine::animation_meteor()
{
    scheduleSoundWithFileWithDelay("QuakeStereo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire3.wav", 0.5f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.8f);
    scheduleSoundWithFileWithDelay("Mineral1.wav", 1.0f);
    const int s = _usingIPad ? 2 : 1;
    float baseX = 0.0f;
    int y;
    if (_targetDirection == 0)
    {
        y = s * 130;
    }
    else
    {
        y     = s * 140;
        baseX = (float)(s * 10);
    }
    const double minSize = _targetDirection == 0 ? 0.8 : 0.6;
    for (int i = 0; i < 3; ++i)
    {
        auto* meteor = Sprite::create("MeteorSprite.png");
        meteor->setScale((float)(minSize + (double)randomUniform(7) * 0.05));
        float x;
        if (_targetDirection == 0)
            x = (baseX + (float)(s * 50)) + (float)randomUniform(_usingIPad ? 200 : 100);
        else
            x = (baseX - (float)(s * 150)) + (float)randomUniform(_usingIPad ? 260 : 130);
        meteor->setPosition(Vec2(x, (float)y));
        meteor->setOpacity(0);
        float delay = (float)((double)i * 0.18);
        meteor->runAction(Sequence::create(DelayTime::create(delay),
                                           FadeTo::create(0.05f, (uint8_t)(150 + randomUniform(105))), nullptr));
        int sideX = _targetDirection == 0 ? -200 : 200;
        meteor->runAction(
            Sequence::create(DelayTime::create(delay),
                             MoveBy::create(0.55f, Vec2((float)(sideX * s), _usingIPad ? -380.0f : -190.0f)), nullptr));
        meteor->runAction(
            Sequence::create(DelayTime::create(delay), DelayTime::create(0.4f), FadeTo::create(0.15f, 0), nullptr));
        meteor->setFlippedX(_targetDirection != 0);
        addChild(meteor, 0);
    }
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_sacrifice]  @ 0x001680d0
void AnimationEngine::animation_sacrifice()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Recover2.wav", 0.3f);
    auto* offering = Sprite::create("SacrificeSprite.png");
    offering->setPosition(Vec2(0.0f, _usingIPad ? 180.0f : 90.0f));
    offering->setFlippedX(_targetDirection == 0);
    addChild(offering);
    offering->setScale(_targetDirection == 0 ? 1.4f : 1.0f);
    offering->setOpacity(0);
    offering->runAction(
        Sequence::create(FadeTo::create(0.2f, 255), DelayTime::create(0.8f), FadeTo::create(0.2f, 0), nullptr));
    offering->runAction(Sequence::create(MoveBy::create(0.2f, Vec2(0.0f, -90.0f)), DelayTime::create(0.8f),
                                         MoveBy::create(0.2f, Vec2(0.0f, -90.0f)), nullptr));
    // After a short wait it shakes: a quick tilt, then 21 half-turns of 30 degrees.
    ax::Vector<FiniteTimeAction*> shake;
    shake.pushBack(DelayTime::create(0.2f));
    shake.pushBack(RotateBy::create(0.05f, 15.0f));
    for (int i = 0; i < 21; ++i)
        shake.pushBack(RotateBy::create(0.1f, i % 2 == 0 ? -30.0f : 30.0f));
    offering->runAction(Sequence::create(shake));
    scheduleFinish(2.2f);
}

// PORT: -[AnimationEngine animation_megaslash]  @ 0x00168c80
void AnimationEngine::animation_megaslash()
{
    scheduleSoundWithFileWithDelay("Slash3.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Slash3.wav", 0.35f);
    cacheFrames("anim_MegaSlash.plist");
    Vec2 at = Vec2::ZERO;
    if (_targetDirection != 0)
    {
        const int s = _usingIPad ? 2 : 1;
        at          = Vec2((float)(s * -25), (float)(s * 10));
    }
    const float scale = _targetDirection == 0 ? 1.8f : 1.6f;
    auto* first       = Sprite::createWithSpriteFrameName("MegaSlash_1.png");
    first->setPosition(at);
    first->setScale(scale);
    first->runAction(animateActionWithNameAndFramesAndDelay("MegaSlash", 5, 0.03f));
    first->runAction(Sequence::create(DelayTime::create(0.12f), FadeOut::create(0.7f), nullptr));
    addChild(first, 0);
    first->setFlippedX(_targetDirection == 0);
    // The second stroke follows after a pause, mirrored the other way.
    auto* second = Sprite::createWithSpriteFrameName("MegaSlash_1.png");
    second->setPosition(at);
    second->setOpacity(0);
    second->setScale(scale);
    second->runAction(Sequence::create(DelayTime::create(0.4f), FadeIn::create(0.001f),
                                       animateActionWithNameAndFramesAndDelay("MegaSlash", 5, 0.03f), nullptr));
    second->runAction(Sequence::create(DelayTime::create(0.52f), FadeOut::create(0.7f), nullptr));
    addChild(second, 0);
    second->setFlippedX(_targetDirection == 1);
    scheduleFinish(3.12f);
}

// PORT: -[AnimationEngine animation_poisonsting]  @ 0x001690a0
void AnimationEngine::animation_poisonsting()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.3f);
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 60);
        y = (float)(s * 130);
    }
    else
    {
        x = (float)(s * -110);
        y = (float)(s * 100);
    }
    auto* sting = Sprite::create("PoisonStingSprite.png");
    sting->setPosition(Vec2(x, y));
    sting->setOpacity(0);
    sting->setScale(_targetDirection == 0 ? 1.2f : 1.0f);
    sting->runAction(Sequence::create(FadeIn::create(0.2f), DelayTime::create(0.5f), FadeOut::create(0.2f), nullptr));
    const float side = _targetDirection == 0 ? 1.0f : 0.0f;
    const float unit = (float)(s * 100);
    const float half = (float)(s * 50);
    sting->runAction(Sequence::create(
        MoveBy::create(0.2f, Vec2((float)((double)half - (double)unit * side), -half)), DelayTime::create(0.2f),
        MoveBy::create(0.2f, Vec2((float)(-(double)half + (double)unit * side), half)), nullptr));
    addChild(sting, 0);
    sting->setFlippedX(_targetDirection == 1);
    double shift = 0.0;
    if (_targetDirection == 0)
        shift = _usingIPad ? 180.0 : 90.0;
    sting->setPosition(Vec2((float)((double)sting->getPosition().x + shift), sting->getPosition().y));
    for (int i = 0; i < 20; ++i)
    {
        auto* ball = Sprite::create("PoisonStingBall.png");
        // The offsets are unsigned in the original, so a negative one wraps to a huge coordinate and that
        // ball lands far off screen.
        uint32_t rx = randomUniform(100 * s);
        uint32_t ry = randomUniform(100 * s);
        ball->setPosition(Vec2((float)(rx - (uint32_t)(20 * s)), (float)(ry - (uint32_t)(50 * s))));
        ball->setScale((float)((double)randomUniform(12) * 0.05 + 0.5));
        ball->setOpacity(0);
        float delay = (float)((double)i * 0.03 + 0.4);
        ball->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.05f, 150), DelayTime::create(0.15f),
                                         FadeTo::create(0.25f, 0), nullptr));
        ball->runAction(Sequence::create(DelayTime::create(delay),
                                         MoveBy::create(2.4f, Vec2(0.0f, _usingIPad ? 400.0f : 200.0f)), nullptr));
        addChild(ball, 0);
    }
    scheduleFinish(6.0f);
}

// PORT: -[AnimationEngine animation_stimpack]  @ 0x0016a188
void AnimationEngine::animation_stimpack()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.2f);
    cacheFrames("anim_StimPack.plist");
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 140);
        y = (float)(s * 120);
    }
    else
    {
        x = (float)(s * -110);
        y = (float)(s * 90);
    }
    auto* pack = Sprite::createWithSpriteFrameName("StimPack_1.png");
    pack->setPosition(Vec2(x, y));
    pack->setOpacity(0);
    pack->setScale(_targetDirection == 0 ? 1.7f : 1.4f);
    pack->runAction(Sequence::create(FadeIn::create(0.2f), DelayTime::create(0.9f), FadeOut::create(0.2f), nullptr));
    const double side = _targetDirection == 0 ? 1.0 : 0.0;
    pack->runAction(Sequence::create(
        MoveBy::create(0.2f, Vec2((float)((double)(s * 50) - (double)(s * 100) * side), (float)(s * -50))), nullptr));
    pack->runAction(Sequence::create(DelayTime::create(0.2f),
                                     animateActionWithNameAndFramesAndDelay("StimPack", 12, 0.04f), nullptr));
    addChild(pack, 0);
    pack->setFlippedX(_targetDirection == 0);
    double shift = 0.0;
    if (_targetDirection == 0)
        shift = _usingIPad ? 180.0 : 90.0;
    pack->setPosition(Vec2((float)((double)pack->getPosition().x + shift), pack->getPosition().y));
    scheduleFinish(6.0f);
}

// PORT: -[AnimationEngine animation_taunt]  @ 0x0016ae88
void AnimationEngine::animation_taunt()
{
    scheduleSoundWithFileWithDelay("Run.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.2f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.4f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.5f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.7f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.8f);
    cacheFrames("anim_Taunt.plist");
    float y = 0.0f;
    if (_targetDirection == 0)
        y = _usingIPad ? 100.0f : 50.0f;
    auto* taunt = Sprite::createWithSpriteFrameName("Taunt_1.png");
    taunt->setPosition(Vec2(0.0f, y));
    taunt->setOpacity(0);
    taunt->setScale(0.01f);
    taunt->runAction(ScaleTo::create(0.2f, _targetDirection == 0 ? 2.4f : 2.0f));
    taunt->runAction(
        Sequence::create(FadeTo::create(0.2f, 255), DelayTime::create(1.2f), FadeTo::create(0.2f, 0), nullptr));
    taunt->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Taunt", 9, 0.005f)));
    addChild(taunt, 0);
    taunt->setFlippedX(_targetDirection == 0);
    scheduleFinish(2.6f);
}

// PORT: -[AnimationEngine animation_screech]  @ 0x0016b99c
void AnimationEngine::animation_screech()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
    const int s   = _usingIPad ? 2 : 1;
    const float x = (float)(s * (_targetDirection == 0 ? 25 : -25));
    const float y = (float)(s * 20);
    for (int i = 0; i < 3; ++i)
    {
        auto* ring = Sprite::create("ScreechSprite.png");
        ring->setPosition(Vec2(x, y));
        ring->setScale(0.01f);
        ring->setOpacity(0);
        float delay = (float)((double)i * 0.25);
        ring->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.25f, 255), DelayTime::create(0.45f),
                                         FadeTo::create(0.3f, 0), nullptr));
        ring->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(2.0f, 3.0f), nullptr));
        float travel = (float)((_targetDirection == 0 ? 150 : -150) * s);
        ring->runAction(
            Sequence::create(DelayTime::create(delay), MoveBy::create(1.4f, Vec2(travel, travel)), nullptr));
        addChild(ring, 0);
        ring->setFlippedX(_targetDirection == 1);
        ring->setFlippedY(_targetDirection == 1);
    }
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_rocksmash]  @ 0x0016bd48
void AnimationEngine::animation_rocksmash()
{
    scheduleSoundWithFileWithDelay("Mineral2.wav", 0.3f);
    auto* rock = Sprite::create("AvalancheSprite1.png");
    rock->setPosition(Vec2::ZERO);
    rock->setScale(_targetDirection == 0 ? 2.5f : 2.1f);
    rock->runAction(RotateBy::create(0.35f, 360.0f));
    rock->runAction(ScaleTo::create(0.28f, 0.1f));
    rock->runAction(FadeOut::create(0.5f));
    addChild(rock, 10);
    const int s = _usingIPad ? 2 : 1;
    for (int i = 0; i < 12; ++i)
    {
        auto* chip = Sprite::create("AvalancheSprite1.png");
        chip->setPosition(Vec2::ZERO);
        chip->setScale(0.25f);
        chip->runAction(RotateBy::create(0.88f, randomUniform(2) == 0 ? -360.0f : 360.0f));
        uint32_t flight  = randomUniform(10);
        uint32_t spreadX = randomUniform(320);
        uint32_t fallY   = randomUniform(25);
        uint32_t arc     = randomUniform(70);
        float height     = (float)((arc + 40) * s);
        float y          = 0.0f - (float)((fallY + 45) * s);
        float x          = (_usingIPad ? -320.0f : -160.0f) + (float)(spreadX * s);
        chip->runAction(Sequence::create(DelayTime::create(0.28f),
                                         JumpTo::create((float)((double)flight * 0.03 + 0.42), Vec2(x, y), height, 1),
                                         nullptr));
        chip->runAction(Sequence::create(DelayTime::create(0.8f), FadeOut::create(1.5f), nullptr));
        addChild(chip, 10);
    }
    scheduleFinish(3.5f);
}

// PORT: -[AnimationEngine animation_meditate]  @ 0x0016c160
void AnimationEngine::animation_meditate()
{
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.1f);
    cacheFrames("anim_Meditate.plist");
    const int s     = _usingIPad ? 2 : 1;
    const int baseY = _targetDirection == 0 ? s * -30 : s * -50;
    const int step  = _usingIPad ? 100 : 50;
    for (int i = 0; i < 3; ++i)
    {
        auto* figure = Sprite::createWithSpriteFrameName("Meditate_1.png");
        // The three figures stand in a column: the first in the middle, the others to either side.
        int x = 0;
        if (i == 1)
            x = (_targetDirection == 0 ? 35 : -35) * s;
        else if (i == 2)
            x = (_targetDirection == 0 ? -35 : 35) * s;
        figure->setPosition(Vec2((float)x, (float)baseY + (float)(i * step)));
        figure->setScale(_targetDirection == 0 ? 1.5f : 1.2f);
        figure->setOpacity(0);
        float delay = (float)((double)i * 0.13);
        figure->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.01f, 255),
                                           DelayTime::create(1.4f), FadeOut::create(0.4f), nullptr));
        figure->runAction(Sequence::create(DelayTime::create(delay),
                                           animateActionWithNameAndFramesAndDelay("Meditate", 10, 0.05f), nullptr));
        addChild(figure, 0);
        figure->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(2.5f);
}

// PORT: -[AnimationEngine animation_sworddance]  @ 0x0016c560
void AnimationEngine::animation_sworddance()
{
    scheduleSoundWithFileWithDelay("scratch_demo.mp3", 0.1f);
    const int s       = _usingIPad ? 2 : 1;
    const float scale = _targetDirection == 0 ? 1.3f : 1.0f;
    for (int i = 0; i < 8; ++i)
    {
        auto* sword = Sprite::create("SwordDanceSprite.png");
        sword->setAnchorPoint(Vec2::ZERO);
        const int odd = i % 2;
        sword->setFlippedX(odd != 0);
        sword->setOpacity(0);
        sword->setScale(scale);
        int offset = s * (odd != 0 ? -5 : 5) * 16;
        sword->setPosition(Vec2((float)(s * -20) + (float)offset, (float)(s * -40)));
        sword->setRotation(odd == 0 ? 40.0f : -40.0f);
        float delay = (float)((double)i * 0.12);
        sword->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 210), DelayTime::create(0.1f),
                                          FadeTo::create(0.1f, 0), nullptr));
        sword->runAction(
            Sequence::create(DelayTime::create(delay), RotateBy::create(0.5f, odd == 0 ? -180.0f : 120.0f), nullptr));
        addChild(sword, 0);
    }
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_waterslash]  @ 0x0016cbc8
void AnimationEngine::animation_waterslash()
{
    scheduleSoundWithFileWithDelay("Water2.wav", 0.1f);
    cacheFrames("anim_WaterSlash.plist");
    Vec2 at = Vec2::ZERO;
    if (_targetDirection != 0)
    {
        const int s = _usingIPad ? 2 : 1;
        at          = Vec2((float)(s * -25), (float)(s * 10));
    }
    auto* slash = Sprite::createWithSpriteFrameName("WaterSlash_1.png");
    slash->setPosition(at);
    slash->setScale(_targetDirection == 0 ? 1.8f : 1.6f);
    slash->runAction(animateActionWithNameAndFramesAndDelay("WaterSlash", 6, 0.03f));
    slash->runAction(Sequence::create(DelayTime::create(0.12f), FadeOut::create(0.7f), nullptr));
    addChild(slash, 0);
    slash->setFlippedX(_targetDirection == 0);
    scheduleFinish(2.12f);
}

// PORT: -[AnimationEngine animation_windcutter]  @ 0x0016da38
void AnimationEngine::animation_windcutter()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.2f);
    scheduleSoundWithFileWithDelay("Wind3.wav", 0.3f);
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 130);
        y = (float)(s * 110);
    }
    else
    {
        x = (float)(s * -140);
        y = (float)(s * -80);
    }
    for (int i = 0; i < 2; ++i)
    {
        auto* blade = Sprite::create(nsformat("WindCutter%d.png", i + 1));
        blade->setPosition(Vec2(x, y));
        blade->setOpacity(0);
        blade->setScale(_targetDirection == 0 ? 1.2f : 1.0f);
        float delay = (float)((double)i * 0.1);
        blade->runAction(Sequence::create(DelayTime::create(delay), FadeIn::create(0.1f), DelayTime::create(0.1f),
                                          FadeOut::create(0.1f), nullptr));
        float sweepX = (float)((_targetDirection == 0 ? -200 : 200) * s);
        float sweepY = (float)((_targetDirection == 0 ? -100 : 100) * s);
        blade->runAction(
            Sequence::create(DelayTime::create(delay), MoveBy::create(0.2f, Vec2(sweepX, sweepY)), nullptr));
        addChild(blade, 0);
        blade->setFlippedY(_targetDirection == 1);
        blade->setFlippedX(_targetDirection == 1);
        double shift = 0.0;
        if (_targetDirection == 0)
            shift = _usingIPad ? 180.0 : 90.0;
        blade->setPosition(Vec2((float)((double)blade->getPosition().x + shift), blade->getPosition().y));
        if (i == 1)
            blade->setRotation(15.0f);
    }
    scheduleFinish(6.0f);
}

// PORT: -[AnimationEngine animation_punch]  @ 0x0016e128
void AnimationEngine::animation_punch()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    const float scale = _targetDirection == 0 ? 2.0f : 1.6f;
    auto* fist        = Sprite::create("Fist.png");
    fist->setPosition(Vec2::ZERO);
    fist->setOpacity(0);
    fist->setRotation(30.0f);
    fist->setScale(scale);
    fist->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    fist->runAction(Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.08f, scale + -1.0f), nullptr));
    fist->runAction(Sequence::create(DelayTime::create(0.1f), RotateBy::create(0.1f, -30.0f), nullptr));
    addChild(fist, 0);
    fist->setFlippedX(_targetDirection == 0);
    auto* impact = Sprite::create("Punch1.png");
    impact->setPosition(Vec2::ZERO);
    impact->setOpacity(0);
    impact->runAction(Sequence::create(DelayTime::create(0.15f), DelayTime::create(0.1f), FadeTo::create(0.05f, 255),
                                       DelayTime::create(0.1f), FadeTo::create(0.65f, 0), nullptr));
    impact->runAction(Sequence::create(DelayTime::create(0.15f), DelayTime::create(0.1f),
                                       ScaleTo::create(0.1f, (float)((double)scale + 0.8)), nullptr));
    addChild(impact, 0);
    impact->setFlippedX(_targetDirection == 0);
    scheduleFinish(2.5f);
}

// PORT: -[AnimationEngine animation_tackle]  @ 0x0016e5d0
void AnimationEngine::animation_tackle()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        // Drawn behind the other layers when the hit lands on the enemy side.
        if (getParent())
            getParent()->reorderChild(this, -1);
        x = (float)(s * 40);
        y = x;
    }
    else
    {
        x = (float)(s * -30);
        y = (float)(s * -15);
    }
    auto* body = Sprite::create("Tackle.png");
    body->setPosition(Vec2(x, y));
    body->setOpacity(0);
    body->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    body->runAction(
        Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.1f, _targetDirection == 0 ? 1.7f : 1.3f), nullptr));
    addChild(body, 0);
    body->setFlippedX(_targetDirection == 0);
    body->setFlippedY(_targetDirection == 1);
    scheduleFinish(1.6f);
}

// PORT: -[AnimationEngine animation_slam]  @ 0x0016e8c4
void AnimationEngine::animation_slam()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    auto* slam = Sprite::create("Slam1.png");
    slam->setPosition(Vec2(0.0f, _usingIPad ? -120.0f : -60.0f));
    slam->setOpacity(0);
    slam->setAnchorPoint(kBottomCenter);
    slam->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    slam->runAction(
        Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.1f, _targetDirection == 0 ? 2.4f : 2.1f), nullptr));
    addChild(slam, 0);
    slam->setFlippedX(_targetDirection == 0);
    scheduleFinish(1.6f);
}

// PORT: -[AnimationEngine animation_sharpshooter]  @ 0x0016faa0
void AnimationEngine::animation_sharpshooter()
{
    scheduleSoundWithFileWithDelay("LaserBeam.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    int x       = _targetDirection == 0 ? -50 : -70;
    // The crosshair sweeps sideways inside an outer node that bobs up and down; both stop after 0.3 s.
    auto* bob = Node::create();
    bob->setPosition(Vec2::ZERO);
    addChild(bob, 0);
    auto* sweep = Node::create();
    sweep->setPosition(Vec2::ZERO);
    bob->addChild(sweep, 0);
    auto* crosshair = Sprite::create("BullsEye.png");
    crosshair->setPosition(Vec2((float)(x * s), 0.0f));
    sweep->addChild(crosshair);
    const float scale = _targetDirection == 0 ? 1.4f : 1.2f;
    crosshair->setScale((float)((double)scale + 0.4));
    crosshair->setOpacity(255);
    sweep->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.3f, Vec2(_usingIPad ? 200.0f : 100.0f, 0.0f)),
                         MoveBy::create(0.3f, Vec2(_usingIPad ? -200.0f : -100.0f, 0.0f)), nullptr)));
    bob->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.15f, Vec2(0.0f, _usingIPad ? 60.0f : 30.0f)),
                         MoveBy::create(0.15f, Vec2(0.0f, _usingIPad ? -120.0f : -60.0f)),
                         MoveBy::create(0.15f, Vec2(0.0f, _usingIPad ? 60.0f : 30.0f)), nullptr)));
    sweep->runAction(
        Sequence::create(DelayTime::create(0.3f), CallFunc::create([bob]() { bob->stopAllActions(); }), nullptr));
    sweep->runAction(
        Sequence::create(DelayTime::create(0.3f), CallFunc::create([sweep]() { sweep->stopAllActions(); }), nullptr));
    crosshair->runAction(Sequence::create(DelayTime::create(0.35f), ScaleTo::create(0.05f, scale),
                                          DelayTime::create(0.1f), FadeTo::create(0.05f, 0), nullptr));
    scheduleFinish(3.3f);
}

// PORT: -[AnimationEngine animation_pummel]  @ 0x0016ff80
void AnimationEngine::animation_pummel()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.4f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.5f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.8f);
    const int s       = _usingIPad ? 2 : 1;
    const float scale = _targetDirection == 0 ? 2.0f : 1.6f;
    float x           = 0.0f;
    float y           = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        // Four blows landing at different spots around the target.
        switch (i)
        {
        case 0:
            x = y = (float)(s * -50);
            break;
        case 1:
            x = y = 0.0f;
            break;
        case 2:
            x = y = (float)(s * 50);
            break;
        case 3:
            y = (float)(s * 5 * 8);
            x = 0.0f - (float)(s * 30);
            break;
        }
        auto* fist = Sprite::create("Fist.png");
        fist->setPosition(Vec2(x, y));
        fist->setOpacity(0);
        fist->setRotation(30.0f);
        fist->setScale(scale);
        double delay = (double)i * 0.15;
        float start  = (float)(delay + 0.1);
        fist->runAction(Sequence::create(DelayTime::create(start), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                         FadeTo::create(0.35f, 0), nullptr));
        fist->runAction(Sequence::create(DelayTime::create(start), ScaleTo::create(0.08f, scale + -1.0f), nullptr));
        fist->runAction(Sequence::create(DelayTime::create(start), RotateBy::create(0.1f, -30.0f), nullptr));
        addChild(fist, 0);
        fist->setFlippedX(_targetDirection == 0);
        auto* impact = Sprite::create("Punch1.png");
        impact->setPosition(Vec2(x, y));
        impact->setOpacity(0);
        float later = (float)(delay + 0.15);
        impact->runAction(Sequence::create(DelayTime::create(later), DelayTime::create(0.1f),
                                           FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                           FadeTo::create(0.65f, 0), nullptr));
        impact->runAction(Sequence::create(DelayTime::create(later), DelayTime::create(0.1f),
                                           ScaleTo::create(0.1f, (float)((double)scale + 0.8)), nullptr));
        addChild(impact, 0);
        impact->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(4.0f);
}

// PORT: -[AnimationEngine animation_statusfreeze]  @ 0x00171560
void AnimationEngine::animation_statusfreeze()
{
    scheduleSoundWithFileWithDelay("Ice1.wav", 0.1f);
    auto* ice = Sprite::create("StatusFreeze.png");
    ice->setPosition(Vec2::ZERO);
    ice->setOpacity(0);
    ice->runAction(
        Sequence::create(FadeTo::create(0.05f, 200), DelayTime::create(0.5f), FadeTo::create(0.25f, 0), nullptr));
    // A quick shiver: four left-right shakes.
    const float shake = _usingIPad ? 24.0f : 12.0f;
    ice->runAction(Repeat::create(
        Sequence::create(MoveBy::create(0.04f, Vec2(shake, 0.0f)), MoveBy::create(0.04f, Vec2(-shake, 0.0f)), nullptr),
        4));
    ice->setScale(_targetDirection == 0 ? 1.7f : 1.4f);
    ice->setFlippedX(_targetDirection == 0);
    addChild(ice, 0);
    scheduleFinish(2.0f);
}

// PORT: -[AnimationEngine animation_statusconfused]  @ 0x001717e8
void AnimationEngine::animation_statusconfused()
{
    scheduleSoundWithFileWithDelay("Drop-Debuff2.wav", 0.1f);
    cacheFrames("anim_Confused.plist");
    auto* stars = Sprite::createWithSpriteFrameName("Confused_1.png");
    stars->setPosition(Vec2(0.0f, _usingIPad ? 90.0f : 45.0f));
    stars->setScale(0.0f);
    stars->setOpacity(0);
    stars->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Confused", 12, 0.03f)));
    stars->runAction(Sequence::create(ScaleTo::create(0.2f, 1.6f), nullptr));
    stars->runAction(
        Sequence::create(FadeTo::create(0.15f, 255), DelayTime::create(1.5f), FadeOut::create(0.35f), nullptr));
    addChild(stars, 1000);
    scheduleFinish(3.0f);
}

// PORT: -[AnimationEngine animation_statusparalyze]  @ 0x00171aa8
void AnimationEngine::animation_statusparalyze()
{
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    for (int i = 0; i < 3; ++i)
    {
        float round = (float)((double)i * 0.7);
        for (int j = 0; j < 18; ++j)
        {
            auto* spark = Sprite::create("StatusParalyze.png");
            float x     = (_usingIPad ? -120.0f : -60.0f) + (float)randomUniform(s * 120);
            float y     = (0.0f - (float)(s * 60)) + (float)randomUniform(_usingIPad ? 240 : 120);
            spark->setPosition(Vec2(x, y));
            spark->setOpacity(0);
            uint32_t size = randomUniform(10);
            spark->runAction(Sequence::create(DelayTime::create(round), DelayTime::create((float)((double)j * 0.02)),
                                              FadeTo::create(0.03f, 255), DelayTime::create(0.3f),
                                              FadeTo::create(0.35f, 0), nullptr));
            spark->setScale((float)((_targetDirection == 0 ? 1.0 : 0.6) + (double)size * 0.05));
            spark->setFlippedX(randomUniform(2) == 0);
            spark->setRotation((float)randomUniform(360));
            addChild(spark, 0);
        }
    }
    scheduleFinish(4.18f);
}

}  // namespace mm
