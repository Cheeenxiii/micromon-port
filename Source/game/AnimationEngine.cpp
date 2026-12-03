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

void AnimationEngine::cacheFrames(const std::string& plist)
{
    for (auto& cached : _cachedFiles)
    {
        if (cached.asString() == plist)
            return;
    }
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile(plist);
    _cachedFiles.push_back(Value(plist));
}

void AnimationEngine::scheduleFinish(float interval)
{
    schedule([this](float) { finish(); }, interval, "finish");
}

// PORT: -[AnimationEngine initWithType:andTarget:]  @ 0x0015ed50
bool AnimationEngine::initWithTypeAndTarget(int type0, int target1)
{
    if (!Layer::init())
        return false;
    _targetDirection = target1;
    _cachedFiles.clear();
    _cachedSounds.clear();
    _scheduledSounds.clear();
    _scheduledSoundsToDelete.clear();
    _type      = type0;
    _usingIPad = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[AnimationEngine start]  @ 0x0015ee78
void AnimationEngine::start()
{
    unschedule("start");
    _timer = 0;
    schedule([this](float) { updateSounds(); }, 0.1f, "updateSounds");
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);

    // The skill id selects the animation; ids without an animation (0, 0x43, 0x44, 0x4a) only restore the pixel format.
    switch (_type)
    {
    case 1:
        animation_scratch();
        break;
    case 2:
        animation_bite();
        break;
    case 3:
        animation_splash();
        break;
    case 4:
        animation_flame();
        break;
    case 5:
        animation_waterdrill();
        break;
    case 6:
        animation_firecolumn();
        break;
    case 7:
        animation_retribution();
        break;
    case 8:
        animation_greed();
        break;
    case 9:
        animation_lullaby();
        break;
    case 10:
        animation_leech();
        break;
    case 0xb:
        animation_berserker();
        break;
    case 0xc:
        animation_safebet();
        break;
    case 0xd:
        animation_intimidate();
        break;
    case 0xe:
        animation_turtle();
        break;
    case 0xf:
        animation_heal();
        break;
    case 0x10:
        animation_powerray();
        break;
    case 0x11:
        animation_fighterflight();
        break;
    case 0x12:
        animation_tsunami();
        break;
    case 0x13:
        animation_smokescreen();
        break;
    case 0x14:
        animation_poisongas();
        break;
    case 0x15:
        animation_avalanche();
        break;
    case 0x16:
        animation_iceicle();
        break;
    case 0x17:
        animation_fissure();
        break;
    case 0x18:
        animation_rockwall();
        break;
    case 0x19:
        animation_tornado();
        break;
    case 0x1a:
        animation_windtunnel();
        break;
    case 0x1b:
        animation_snakeeyes();
        break;
    case 0x1c:
        animation_piercingdrill();
        break;
    case 0x1d:
        animation_heavyfeet();
        break;
    case 0x1e:
        animation_slash();
        break;
    case 0x1f:
        animation_volcano();
        break;
    case 0x20:
        animation_meteor();
        break;
    case 0x21:
        animation_battleroar();
        break;
    case 0x22:
        animation_sacrifice();
        break;
    case 0x23:
        animation_instantkill();
        break;
    case 0x24:
        animation_bullseye();
        break;
    case 0x25:
        animation_megaslash();
        break;
    case 0x26:
        animation_poisonsting();
        break;
    case 0x27:
        animation_focusattack();
        break;
    case 0x28:
        animation_excessiveforce();
        break;
    case 0x29:
        animation_stimpack();
        break;
    case 0x2a:
        animation_lifeguard();
        break;
    case 0x2b:
        animation_acceleration();
        break;
    case 0x2c:
        animation_distract();
        break;
    case 0x2d:
        animation_taunt();
        break;
    case 0x2e:
        animation_heavysleep();
        break;
    case 0x2f:
        animation_knockout();
        break;
    case 0x30:
        animation_screech();
        break;
    case 0x31:
        animation_rocksmash();
        break;
    case 0x32:
        animation_meditate();
        break;
    case 0x33:
        animation_sworddance();
        break;
    case 0x34:
        animation_laser();
        break;
    case 0x35:
        animation_waterslash();
        break;
    case 0x36:
        animation_clamp();
        break;
    case 0x37:
        animation_dirt();
        break;
    case 0x38:
        animation_blizzard();
        break;
    case 0x39:
        animation_airpellet();
        break;
    case 0x3a:
        animation_windcutter();
        break;
    case 0x3b:
        animation_headbutt();
        break;
    case 0x3c:
        animation_punch();
        break;
    case 0x3d:
        animation_tackle();
        break;
    case 0x3e:
        animation_slam();
        break;
    case 0x3f:
        animation_doublescratch();
        break;
    case 0x40:
        animation_headsmash();
        break;
    case 0x41:
        animation_drunkfist();
        break;
    case 0x42:
        animation_dumbattack();
        break;
    case 0x45:
        animation_blindinglight();
        break;
    case 0x46:
        animation_sharpshooter();
        break;
    case 0x47:
        animation_pummel();
        break;
    case 0x48:
        animation_incinerate();
        break;
    case 0x49:
        animation_firerage();
        break;
    case 0x4b:
        animation_doublesmash();
        break;
    case 0x4c:
        animation_statusfreeze();
        break;
    case 0x4d:
        animation_statusconfused();
        break;
    case 0x4e:
        animation_statusparalyze();
        break;
    default:
        break;
    }

    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[AnimationEngine updateSounds]  @ 0x0015f3b0
void AnimationEngine::updateSounds()
{
    _timer += 0.1f;
    bool anyDue = false;
    for (auto& entry : _scheduledSounds)
    {
        auto& sound = entry.asValueVector();
        if (at(sound, 1).asFloat() <= _timer)
        {
            Audio::shared().playEffect(at(sound, 0).asString());
            _scheduledSoundsToDelete.push_back(entry);
            anyDue = true;
        }
    }
    if (anyDue)
    {
        // removeObject: drops every equal entry, so a sound queued twice with the same delay goes in one pass.
        for (auto& due : _scheduledSoundsToDelete)
        {
            for (auto it = _scheduledSounds.begin(); it != _scheduledSounds.end();)
            {
                if (*it == due)
                    it = _scheduledSounds.erase(it);
                else
                    ++it;
            }
        }
        _scheduledSoundsToDelete.clear();
    }
}

// PORT: -[AnimationEngine finish]
void AnimationEngine::finish()
{
    this->unschedule("finish");
    this->cleanCache();
    this->removeFromParentAndCleanup(true);
}

// PORT: -[AnimationEngine frameByFrameAnimationWithName:andFrames:andDelay:at:]  @ 0x0015f650
ax::Sprite* AnimationEngine::frameByFrameAnimationWithNameAndFramesAndDelayAt(const std::string& name0,
                                                                              int frames1,
                                                                              float delay2,
                                                                              const ax::Vec2& at3)
{
    cacheFrames(nsformat("anim_%@.plist", name0));
    ax::Vector<SpriteFrame*> frames;
    for (int i = 1; i <= frames1; ++i)
        frames.pushBack(SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("%@_%d.png", name0, i)));
    auto* animation = Animation::createWithSpriteFrames(frames, delay2);
    animation->setRestoreOriginalFrame(false);
    auto* animate = Animate::create(animation);
    auto* sprite  = Sprite::createWithSpriteFrameName(nsformat("%@_1.png", name0));
    sprite->setPosition(at3);
    sprite->runAction(animate);
    return sprite;
}

// PORT: -[AnimationEngine animateActionWithName:andFrames:andDelay:]  @ 0x0015f864
ax::Animate* AnimationEngine::animateActionWithNameAndFramesAndDelay(const std::string& name0,
                                                                     int frames1,
                                                                     float delay2)
{
    cacheFrames(nsformat("anim_%@.plist", name0));
    ax::Vector<SpriteFrame*> frames;
    for (int i = 1; i <= frames1; ++i)
        frames.pushBack(SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("%@_%d.png", name0, i)));
    auto* animation = Animation::createWithSpriteFrames(frames, delay2);
    animation->setRestoreOriginalFrame(false);
    return Animate::create(animation);
}

// PORT: -[AnimationEngine scheduleSoundWithFile:withDelay:]  @ 0x0015f9f8
void AnimationEngine::scheduleSoundWithFileWithDelay(const std::string& file0, float delay1)
{
    bool cached = false;
    for (auto& sound : _cachedSounds)
    {
        if (sound.asString() == file0)
            cached = true;
    }
    if (!cached)
    {
        Audio::shared().preloadEffect(file0);
        _cachedSounds.push_back(Value(file0));
    }
    _scheduledSounds.push_back(Value(ValueVector{Value(file0), Value(delay1)}));
}

// PORT: -[AnimationEngine generalHitAt:flipX:flipY:andScale:]  @ 0x0015faec
void AnimationEngine::generalHitAtFlipXFlipYAndScale(const ax::Vec2& at0, bool x1, bool y2, float scale3)
{
    auto* hit = Sprite::createWithSpriteFrameName("HitEffect1.png");
    hit->setPosition(at0);
    hit->setFlippedX(x1);
    hit->setFlippedY(y2);
    hit->setScale(scale3);
    addChild(hit);
    auto* animation = Animation::createWithSpriteFrames(GameData::sharedData()->getHitAnimationFrames(), 0.04f);
    animation->setRestoreOriginalFrame(false);
    hit->runAction(Sequence::create(Animate::create(animation), FadeOut::create(0.01f), nullptr));
}

// PORT: -[AnimationEngine animation_bite]  @ 0x0015ff98
void AnimationEngine::animation_bite()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    auto* up   = Sprite::create("BiteUp.png");
    auto* down = Sprite::create("BiteDown.png");
    up->setPosition(Vec2(0.0f, _usingIPad ? 80.0f : 40.0f));
    down->setPosition(Vec2(0.0f, _usingIPad ? -80.0f : -40.0f));
    addChild(up, 0);
    addChild(down, 0);
    up->runAction(Sequence::create(
        FadeIn::create(0.03f), MoveBy::create(0.09f, Vec2(0.0f, _usingIPad ? 70.0f : 35.0f)), DelayTime::create(0.08f),
        MoveBy::create(0.08f, Vec2(0.0f, _usingIPad ? -140.0f : -70.0f)), FadeOut::create(0.3f), nullptr));
    down->runAction(
        Sequence::create(FadeIn::create(0.03f), MoveBy::create(0.09f, Vec2(0.0f, _usingIPad ? -70.0f : -35.0f)),
                         DelayTime::create(0.08f), MoveBy::create(0.08f, Vec2(0.0f, _usingIPad ? 140.0f : 70.0f)),
                         FadeOut::create(0.3f), nullptr));
    float scale = _targetDirection == 0 ? 1.3f : 1.0f;
    down->setScale(scale);
    up->setScale(scale);
    scheduleFinish(0.78f);
}

// PORT: -[AnimationEngine animation_flame]  @ 0x001605d8
void AnimationEngine::animation_flame()
{
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire2.wav", 0.4f);
    cacheFrames("anim_Flame.plist");
    const int s    = _usingIPad ? 2 : 1;
    const int base = _targetDirection == 0 ? s * -20 : s * -40;
    const int step = _usingIPad ? 20 : 10;
    int radius     = step;
    for (int ring = 0; ring < 4; ++ring)
    {
        float delay = (float)((double)ring * 0.08);
        for (int i = 0; i < 2; ++i)
        {
            auto* flame = Sprite::createWithSpriteFrameName("Flame_1.png");
            flame->setAnchorPoint(kBottomCenter);
            float x = (float)(0 - radius) + (float)randomUniform(radius * 2);
            float y = (float)(base - radius) + (float)randomUniform(radius * 2);
            flame->setPosition(Vec2(x, y));
            flame->setScale(0.0f);
            flame->setOpacity(0);
            flame->runAction(Sequence::create(DelayTime::create(delay),
                                              animateActionWithNameAndFramesAndDelay("Flame", 12, 0.05f), nullptr));
            flame->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(0.2f, 2.9f), nullptr));
            flame->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 150),
                                              DelayTime::create(0.05f), FadeOut::create(0.35f), nullptr));
            float rise = (float)((_usingIPad ? 2 : 1) * (int)randomUniform(50) + (_usingIPad ? 40 : 20));
            flame->runAction(Sequence::create(DelayTime::create(delay), DelayTime::create(0.4f),
                                              MoveBy::create(0.35f, Vec2(0.0f, rise)), nullptr));
            addChild(flame, 1000);
        }
        radius += step;
    }
    scheduleFinish(3.0f);
}

// PORT: -[AnimationEngine animation_firecolumn]  @ 0x001610c8
void AnimationEngine::animation_firecolumn()
{
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire2.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Fire3.wav", 0.5f);
    cacheFrames("anim_FireColumn.plist");
    const int s = _usingIPad ? 2 : 1;
    float x;
    int y;
    if (_targetDirection == 0)
    {
        x = 0.0f;
        y = s * -50;
    }
    else
    {
        y = s * -60;
        x = (float)(s * 10);
    }
    auto* column = Sprite::createWithSpriteFrameName("FireColumn_1.png");
    column->setAnchorPoint(kBottomCenter);
    column->setPosition(Vec2(x, (float)y));
    column->setScaleX(_targetDirection == 0 ? 2.3f : 2.0f);
    column->setScaleY(0.01f);
    column->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("FireColumn", 12, 0.02f)));
    column->runAction(FadeIn::create(0.2f));
    column->runAction(ScaleTo::create(0.15f, column->getScaleX(), _targetDirection == 0 ? 2.8f : 2.6f));
    column->runAction(Sequence::create(DelayTime::create(1.0f), FadeOut::create(0.2f), nullptr));
    column->setFlippedX(_targetDirection == 0);
    scheduleFinish(1.5f);
    addChild(column, 0);
}

// PORT: -[AnimationEngine animation_greed]  @ 0x00161758
void AnimationEngine::animation_greed()
{
    scheduleSoundWithFileWithDelay("Ice2.wav", 0.1f);
    const int s     = _usingIPad ? 2 : 1;
    const int width = _usingIPad ? 64 : 32;
    for (int i = 0; i < 6; ++i)
    {
        auto* coin = Sprite::create("GreedCoin.png");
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
        coin->setPosition(Vec2(x, y));
        coin->setScale((float)((double)randomUniform(10) * 0.03 + 0.25));
        coin->setRotation((float)randomUniform(360));
        coin->runAction(
            RepeatForever::create(RotateBy::create((float)((double)randomUniform(10) * 0.05 + 0.6), 360.0f)));
        // Coins thrown to the right of the target jump right, the others jump left.
        float jumpX = coin->getPosition().x < 0.0f ? (float)(s * -75) : (float)(s * 75);
        coin->runAction(JumpBy::create(1.0f, Vec2(jumpX, (float)(s * -50)), _usingIPad ? 110.0f : 55.0f, 2));
        coin->runAction(Sequence::create(DelayTime::create(0.7f), FadeOut::create(0.3f), nullptr));
        addChild(coin, 0);
    }
    scheduleFinish(5.8f);
}

// PORT: -[AnimationEngine animation_lullaby]  @ 0x00161b78
void AnimationEngine::animation_lullaby()
{
    scheduleSoundWithFileWithDelay("Ice4b.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Ice4.wav", 0.4f);
    auto* notes = Node::create();
    notes->setPosition(Vec2(_usingIPad ? 80.0f : 40.0f, 0.0f));
    addChild(notes, 0);
    notes->setScale(_targetDirection == 0 ? 0.65f : 0.45f);
    bool second = false;
    for (int i = 0; i < 5; ++i)
    {
        auto* note = Sprite::create(nsformat("MusicNote%d.png", second ? 2 : 1));
        note->setPosition(Vec2((float)(i * 60 * (_usingIPad ? 2 : 1)), 0.0f));
        notes->addChild(note, 0);
        note->setOpacity(0);
        float delay = (float)((double)i * 0.1);
        note->runAction(Sequence::create(DelayTime::create(delay), FadeIn::create(0.1f), nullptr));
        note->runAction(Sequence::createWithTwoActions(DelayTime::create(delay),
                                                       CallFuncN::create([this](Node* n) { helper_lullaby(n); })));
        note->runAction(Sequence::create(DelayTime::create(delay), DelayTime::create(0.1f), DelayTime::create(0.85f),
                                         FadeOut::create(0.15f), nullptr));
        second = !second;
    }
    notes->runAction(MoveBy::create(5.2f, Vec2(_usingIPad ? -1000.0f : -500.0f, 0.0f)));
    scheduleFinish(3.6f);
}

// PORT: -[AnimationEngine helper_lullaby:]  @ 0x00161f48
void AnimationEngine::helper_lullaby(ax::Node* lullaby0)
{
    lullaby0->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.3f, Vec2(0.0f, _usingIPad ? 100.0f : 50.0f)),
                         MoveBy::create(0.6f, Vec2(0.0f, _usingIPad ? -200.0f : -100.0f)),
                         MoveBy::create(0.3f, Vec2(0.0f, _usingIPad ? 100.0f : 50.0f)), nullptr)));
}

// PORT: -[AnimationEngine animation_leech]  @ 0x00162068
void AnimationEngine::animation_leech()
{
    scheduleSoundWithFileWithDelay("LaserBeam.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.4f);
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * -60 : s * -70;
    auto* leech = Sprite::create("LeechSprite.png");
    leech->setAnchorPoint(kBottomCenter);
    leech->setPosition(Vec2(0.0f, (float)y));
    leech->setScale(_targetDirection == 0 ? 1.0f : 0.8f);
    addChild(leech, 0);
    leech->setFlippedX(_targetDirection == 0);
    leech->runAction(Sequence::create(RotateBy::create(0.2f, 12.0f), RotateBy::create(0.8f, -24.0f),
                                      RotateBy::create(0.2f, 12.0f), nullptr));
    float scale  = _targetDirection == 0 ? 1.0f : 0.8f;
    float squash = (float)((double)scale + -0.15);
    leech->runAction(Sequence::create(ScaleTo::create(0.2f, scale, squash), ScaleTo::create(0.2f, scale, scale),
                                      ScaleTo::create(0.2f, scale, squash), ScaleTo::create(0.2f, scale, scale),
                                      ScaleTo::create(0.2f, scale, squash), ScaleTo::create(0.2f, scale, scale),
                                      nullptr));
    leech->setOpacity(0);
    leech->runAction(Sequence::create(FadeIn::create(0.1f), DelayTime::create(1.0f), FadeOut::create(0.15f), nullptr));
    leech->runAction(JumpBy::create(0.25f, Vec2::ZERO, _usingIPad ? 80.0f : 40.0f, 1));
    scheduleFinish(3.15f);
}

// PORT: -[AnimationEngine animation_berserker]  @ 0x00162498
void AnimationEngine::animation_berserker()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.4f);
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        cacheFrames("RedHealAnimation.plist");
        auto* aura = Sprite::createWithSpriteFrameName("RedHealAnimation_1.png");
        aura->setPosition(Vec2::ZERO);
        aura->setScale(_targetDirection == 0 ? 2.9f : 2.3f);
        aura->runAction(animateActionWithNameAndFramesAndDelay("RedHealAnimation", 30, 0.03f));
        aura->setFlippedX(_targetDirection == 1);
        aura->runAction(Sequence::create(DelayTime::create(0.9f), FadeTo::create(0.03f, 0), nullptr));
        addChild(aura, 0);
    }
    else
    {
        cacheFrames("anim_Berserker.plist");
        const int s = _usingIPad ? 2 : 1;
        float x;
        int y;
        if (_targetDirection == 0)
        {
            x = (float)(s * 20);
            y = s * -100;
        }
        else
        {
            x = 0.0f;
            y = s * -85;
        }
        auto* aura = Sprite::createWithSpriteFrameName("Berserker_1.png");
        aura->setOpacity(170);
        aura->setAnchorPoint(kBottomCenter);
        aura->setPosition(Vec2(x, (float)y));
        aura->setScale(_targetDirection == 0 ? 2.9f : 2.3f);
        float scale = aura->getScale();
        aura->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.12f, scale + 0.7f), ScaleTo::create(0.12f, scale), nullptr)));
        aura->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Berserker", 6, 0.03f)));
        aura->setFlippedX(_targetDirection == 0);
        aura->runAction(Sequence::create(DelayTime::create(0.8f), FadeTo::create(0.8f, 0), nullptr));
        scheduleFinish(3.6f);
        addChild(aura, 0);
        if (_targetDirection == 1)
            aura->setRotation(aura->getRotation() + 5.0f);
    }
    // The shorter interval replaces the one set above, as scheduling an already scheduled selector only updates it.
    scheduleFinish(1.9f);
}

// PORT: -[AnimationEngine animation_intimidate]  @ 0x00162f38
void AnimationEngine::animation_intimidate()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 0.6f);
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * 60 : s * 25;
    auto* eyes  = Sprite::create("IntimidateEyes.png");
    eyes->setPosition(Vec2(0.0f, (float)y));
    eyes->setFlippedX(_targetDirection == 0);
    addChild(eyes);
    float scale = _targetDirection == 0 ? 1.5f : 1.3f;
    eyes->setScaleX(scale);
    eyes->setScaleY(0.1f);
    eyes->runAction(Sequence::create(ScaleTo::create(0.08f, scale, scale), DelayTime::create(0.08f),
                                     CallFuncN::create([this](Node* n) { helper_intimidate(n); }), nullptr));
    scheduleFinish(1.96f);
}

// PORT: -[AnimationEngine helper_intimidate:]  @ 0x00163190
void AnimationEngine::helper_intimidate(ax::Node* intimidate0)
{
    int direction = _targetDirection;
    intimidate0->runAction(
        Repeat::create(Sequence::create(RotateTo::create(0.02f, 5.0f), RotateTo::create(0.04f, -10.0f),
                                        RotateTo::create(0.02f, 0.0f), nullptr),
                       7));
    intimidate0->runAction(Sequence::create(DelayTime::create(0.56f),
                                            ScaleTo::create(0.12f, direction == 0 ? 1.5f : 1.3f, 0.01f),
                                            FadeOut::create(0.05f), nullptr));
}

// PORT: -[AnimationEngine animation_heal]  @ 0x001635c8
void AnimationEngine::animation_heal()
{
    if (GameData::sharedData()->ultraLowQualityMode())
        cacheFrames("HealAnimation.plist");
    scheduleSoundWithFileWithDelay("Recover2.wav", 0.1f);
    auto* heal = Sprite::createWithSpriteFrameName("HealAnimation_1.png");
    heal->setPosition(Vec2::ZERO);
    heal->setScale(_targetDirection == 0 ? 2.9f : 2.3f);
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        auto* animation = Animation::createWithSpriteFrames(GameData::sharedData()->getHealAnimationFrames(), 0.03f);
        animation->setRestoreOriginalFrame(false);
        heal->runAction(Animate::create(animation));
    }
    else
    {
        heal->runAction(animateActionWithNameAndFramesAndDelay("HealAnimation", 30, 0.03f));
    }
    heal->setColor(Color3B(0x50, 0xf0, 0x46));
    heal->setFlippedX(_targetDirection == 1);
    heal->runAction(Sequence::create(DelayTime::create(0.9f), FadeTo::create(0.03f, 0), nullptr));
    addChild(heal, 0);
    scheduleFinish(1.9f);
}

// PORT: -[AnimationEngine animation_fighterflight]  @ 0x00163d70
void AnimationEngine::animation_fighterflight()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.2f);
    scheduleSoundWithFileWithDelay("Ice4b.wav", 0.5f);
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * 25 : s * -5;
    auto* wing  = Sprite::create("FighterFlight.png");
    wing->setPosition(Vec2(0.0f, (float)y));
    wing->setFlippedX(_targetDirection == 0);
    addChild(wing);
    int direction = _targetDirection;
    wing->setOpacity(0);
    wing->setScale(0.01f);
    wing->runAction(FadeTo::create(0.15f, 200));
    wing->runAction(Sequence::create(ScaleTo::create(0.15f, direction == 0 ? 1.5f : 1.2f), DelayTime::create(1.0f),
                                     FadeTo::create(0.35f, 0), nullptr));
    scheduleFinish(2.5f);
}

// PORT: -[AnimationEngine animation_avalanche]  @ 0x00164bb0
void AnimationEngine::animation_avalanche()
{
    scheduleSoundWithFileWithDelay("QuakeStereo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.8f);
    scheduleSoundWithFileWithDelay("Mineral1.wav", 0.5f);
    scheduleSoundWithFileWithDelay("Mineral2.wav", 1.0f);
    const int width        = _usingIPad ? 100 : 50;
    const double baseScale = _targetDirection == 0 ? 0.6 : 0.4;
    for (int i = 0; i < 10; ++i)
    {
        auto* rock = Sprite::create(nsformat("AvalancheSprite%d.png", (int)(randomUniform(2) + 1)));
        rock->setPosition(Vec2((float)(0 - width) + (float)randomUniform(width * 2), _usingIPad ? 200.0f : 100.0f));
        rock->setOpacity(0);
        rock->setScale((float)(baseScale + (double)randomUniform(10) * 0.07));
        // Rocks on the right of the target tumble clockwise, the others counter-clockwise.
        float angle = rock->getPosition().x >= 0.0f ? 360.0f : -360.0f;
        rock->runAction(RepeatForever::create(RotateBy::create(1.6f, angle)));
        float delay = (float)((double)i * 0.08);
        rock->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.4f, 255), DelayTime::create(0.5f),
                                         FadeTo::create(0.35f, 0), nullptr));
        bool left   = rock->getPosition().x < 0.0f;
        auto* wait  = DelayTime::create(delay);
        auto* fall  = MoveBy::create(0.35f, Vec2(0.0f, _usingIPad ? -240.0f : -120.0f));
        Vec2 at     = rock->getPosition();
        float drift = _usingIPad ? 140.0f : 70.0f;
        float extra = (float)randomUniform(_usingIPad ? 50 : 25);
        float drop  = _usingIPad ? 300.0f : 150.0f;
        float lift  = _usingIPad ? 120.0f : 60.0f;
        ActionInterval* jump;
        if (left)
            jump = JumpBy::create(0.9f, Vec2(at.x - drift - extra, at.y - drop), lift, 1);
        else
            jump = JumpTo::create(0.9f, Vec2(at.x + drift + extra, at.y - drop), lift, 1);
        rock->runAction(Sequence::create(wait, fall, jump, nullptr));
        addChild(rock, 0);
    }
    scheduleFinish(3.5f);
}

// PORT: -[AnimationEngine animation_iceicle]  @ 0x00165250
void AnimationEngine::animation_iceicle()
{
    scheduleSoundWithFileWithDelay("Water3.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Ice3.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Ice1.wav", 0.4f);
    scheduleSoundWithFileWithDelay("Water1.wav", 0.7f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.7f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 1.2f);
    scheduleSoundWithFileWithDelay("Explosion1.wav", 1.7f);
    for (int i = 0; i < 12; ++i)
    {
        auto* icicle = Sprite::create(nsformat("Iceicle%d.png", (int)(randomUniform(3) + 1)));
        icicle->setAnchorPoint(kBottomCenter);
        const int s = _usingIPad ? 2 : 1;
        icicle->setPosition(Vec2((float)randomUniform(s * 180) + (float)(s * 30), (float)(s * 80)));
        icicle->setOpacity(0);
        icicle->setScale(1.45f);
        float delay = (float)((double)i * 0.14);
        icicle->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.2f, 170), nullptr));
        icicle->runAction(
            Sequence::create(DelayTime::create(delay), MoveBy::create(0.2f, Vec2((float)(s * -100), (float)(s * -140))),
                             CallFuncN::create([this](Node* n) { helper_iceicle(static_cast<Sprite*>(n)); }), nullptr));
        addChild(icicle, 0);
        icicle->setTag(i);
    }
    scheduleFinish(8.0f);
}

// PORT: -[AnimationEngine helper_iceicle:]  @ 0x00165658
void AnimationEngine::helper_iceicle(ax::Sprite* iceicle0)
{
    // The icicle shrinks by 30 points once it has landed.
    if (!iceicle0)
        return;
    Rect rect    = iceicle0->getTextureRect();
    float width  = rect.size.width;
    float height = rect.size.height + -30.0f;
    iceicle0->setTextureRect(Rect(0.0f, 0.0f, width, height));
    iceicle0->runAction(Sequence::create(DelayTime::create(0.4f), FadeTo::create(0.7f, 0), nullptr));
}

// PORT: -[AnimationEngine animation_fissure]  @ 0x00165760
void AnimationEngine::animation_fissure()
{
    scheduleSoundWithFileWithDelay("QuakeStereo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Mineral1.wav", 0.3f);
    if (getParent())
        getParent()->reorderChild(this, -1);
    cacheFrames("anim_Fissure.plist");
    const int s = _usingIPad ? 2 : 1;
    int x, y;
    if (_targetDirection == 0)
    {
        y = s * -25;
        x = s * 20;
    }
    else
    {
        x = s * -15;
        y = s * -45;
    }
    auto* fissure = Sprite::createWithSpriteFrameName("Fissure_1.png");
    fissure->setPosition(Vec2((float)x, (float)y));
    fissure->setScale(_targetDirection == 0 ? 1.8f : 1.3f);
    fissure->runAction(animateActionWithNameAndFramesAndDelay("Fissure", 3, 0.04f));
    fissure->setFlippedX(_targetDirection == 0);
    fissure->runAction(
        Sequence::create(DelayTime::create(0.12f), DelayTime::create(0.5f), FadeTo::create(0.2f, 0), nullptr));
    fissure->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.02f, Vec2(_usingIPad ? 20.0f : 10.0f, 0.0f)),
                         MoveBy::create(0.04f, Vec2(_usingIPad ? -40.0f : -20.0f, 0.0f)),
                         MoveBy::create(0.02f, Vec2(_usingIPad ? 20.0f : 10.0f, 0.0f)), nullptr)));
    addChild(fissure, 0);
    scheduleFinish(1.82f);
}

// PORT: -[AnimationEngine helper_snakeeyes:]  @ 0x00166728
void AnimationEngine::helper_snakeeyes(ax::Node* snakeeyes0)
{
    int direction = _targetDirection;
    snakeeyes0->runAction(
        Repeat::create(Sequence::create(RotateTo::create(0.02f, 5.0f), RotateTo::create(0.04f, -10.0f),
                                        RotateTo::create(0.02f, 0.0f), nullptr),
                       7));
    snakeeyes0->runAction(Sequence::create(DelayTime::create(0.56f),
                                           ScaleTo::create(0.12f, direction == 0 ? 1.5f : 1.3f, 0.01f),
                                           FadeOut::create(0.05f), nullptr));
}

// PORT: -[AnimationEngine animation_heavyfeet]  @ 0x00166e78
void AnimationEngine::animation_heavyfeet()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.2f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    auto* feet = Sprite::create("HeavyFeet.png");
    feet->setOpacity(0);
    feet->setScale(_targetDirection == 0 ? 1.2f : 0.8f);
    feet->setFlippedX(_targetDirection == 0);
    feet->setPosition(Vec2(0.0f, _usingIPad ? 80.0f : 40.0f));
    feet->runAction(FadeTo::create(0.3f, 255));
    feet->runAction(Sequence::create(MoveBy::create(0.15f, Vec2(0.0f, _usingIPad ? 100.0f : 50.0f)),
                                     DelayTime::create(0.1f),
                                     MoveBy::create(0.15f, Vec2(0.0f, _usingIPad ? -240.0f : -120.0f)),
                                     DelayTime::create(0.5f), FadeTo::create(0.5f, 0), nullptr));
    addChild(feet, 0);
    scheduleFinish(2.4f);
}

// PORT: -[AnimationEngine animation_battleroar]  @ 0x00167d00
void AnimationEngine::animation_battleroar()
{
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    int x, y;
    if (_targetDirection == 0)
    {
        x = s * 110;
        y = s * 40;
    }
    else
    {
        y = s * 20;
        x = s * -80;
    }
    auto* roar = Sprite::create("BattleRoar.png");
    roar->setPosition(Vec2((float)x, (float)y));
    roar->setFlippedX(_targetDirection == 0);
    addChild(roar);
    float scale = _targetDirection == 0 ? 1.8f : 1.5f;
    roar->setScaleX(scale);
    roar->setScaleY(0.1f);
    roar->runAction(Sequence::create(ScaleTo::create(0.08f, scale, scale), DelayTime::create(0.08f),
                                     CallFuncN::create([this](Node* n) { helper_battleroar(n); }), nullptr));
    scheduleFinish(1.96f);
}

// PORT: -[AnimationEngine helper_battleroar:]  @ 0x00167f3c
void AnimationEngine::helper_battleroar(ax::Node* battleroar0)
{
    int direction = _targetDirection;
    battleroar0->runAction(
        Repeat::create(Sequence::create(RotateTo::create(0.02f, 5.0f), RotateTo::create(0.04f, -10.0f),
                                        RotateTo::create(0.02f, 0.0f), nullptr),
                       7));
    battleroar0->runAction(Sequence::create(DelayTime::create(0.56f),
                                            ScaleTo::create(0.12f, direction == 0 ? 1.5f : 1.3f, 0.01f),
                                            FadeOut::create(0.05f), nullptr));
}

// PORT: -[AnimationEngine animation_instantkill]  @ 0x00168580
void AnimationEngine::animation_instantkill()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Drop-Debuff2.wav", 0.4f);
    const int s = _usingIPad ? 2 : 1;
    float x, y;
    if (_targetDirection == 0)
    {
        y = (float)(s * 65);
        x = (float)(s * -10);
    }
    else
    {
        x = 0.0f;
        y = (float)(s * 30);
    }
    auto* skull = Sprite::create("InstantKill1.png");
    skull->setPosition(Vec2(x, y));
    float scale = _targetDirection == 0 ? 1.4f : 1.2f;
    skull->setScale(scale);
    addChild(skull, 1);
    auto* hand = Sprite::create("InstantKill2.png");
    hand->setAnchorPoint(Vec2(0.9f, 0.5f));
    hand->setPosition(Vec2(skull->getPosition().x + (_usingIPad ? 80.0f : 40.0f),
                           skull->getPosition().y - (_usingIPad ? 114.0f : 57.0f)));
    hand->setScale(scale + 0.2f);
    addChild(hand, 0);
    hand->setOpacity(0);
    skull->setOpacity(0);
    skull->runAction(
        Sequence::create(FadeTo::create(0.25f, 255), DelayTime::create(1.2f), FadeTo::create(0.25f, 0), nullptr));
    hand->runAction(
        Sequence::create(FadeTo::create(0.25f, 255), DelayTime::create(1.2f), FadeTo::create(0.25f, 0), nullptr));
    hand->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.16f, Vec2(0.0f, -20.0f)),
                         MoveBy::create(0.16f, Vec2(0.0f, _usingIPad ? 40.0f : 20.0f)), nullptr)));
    skull->runAction(JumpBy::create(0.25f, Vec2::ZERO, _usingIPad ? 80.0f : 40.0f, 1));
    hand->runAction(JumpBy::create(0.25f, Vec2::ZERO, _usingIPad ? 80.0f : 40.0f, 1));
    scheduleFinish(2.7f);
}

// PORT: -[AnimationEngine animation_bullseye]  @ 0x00168a88
void AnimationEngine::animation_bullseye()
{
    scheduleSoundWithFileWithDelay("Slash2.wav", 0.1f);
    auto* target = Sprite::create("BullsEye.png");
    target->setPosition(Vec2::ZERO);
    addChild(target);
    float scale = _targetDirection == 0 ? 1.4f : 1.2f;
    target->setScale(scale + 0.8f);
    target->setOpacity(0);
    target->runAction(
        Sequence::create(FadeTo::create(0.1f, 255), DelayTime::create(0.8f), FadeTo::create(0.2f, 0), nullptr));
    target->runAction(ScaleTo::create(0.1f, scale));
    scheduleFinish(2.1f);
}

// PORT: -[AnimationEngine animation_focusattack]  @ 0x00169750
void AnimationEngine::animation_focusattack()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    cacheFrames("anim_FocusAttack.plist");
    const int s = _usingIPad ? 2 : 1;
    float x;
    int y;
    if (_targetDirection == 0)
    {
        x = (float)(s * 20);
        y = s * -70;
    }
    else
    {
        x = 0.0f;
        y = s * -85;
    }
    auto* focus = Sprite::createWithSpriteFrameName("FocusAttack_1.png");
    focus->setOpacity(255);
    focus->setAnchorPoint(kBottomCenter);
    focus->setPosition(Vec2(x, (float)y));
    focus->setScale(1.7f);
    float scale = focus->getScale();
    focus->runAction(RepeatForever::create(
        Sequence::create(ScaleTo::create(0.12f, scale + 0.7f), ScaleTo::create(0.12f, scale), nullptr)));
    focus->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("FocusAttack", 6, 0.02f)));
    focus->setFlippedX(_targetDirection == 0);
    focus->runAction(Sequence::create(DelayTime::create(0.8f), FadeTo::create(0.8f, 0), nullptr));
    scheduleFinish(3.6f);
    addChild(focus, 0);
    if (_targetDirection == 1)
        focus->setRotation(focus->getRotation() + 5.0f);
}

// PORT: -[AnimationEngine animation_excessiveforce]  @ 0x00169b28
void AnimationEngine::animation_excessiveforce()
{
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
        scheduleSoundWithFileWithDelay("Recover4.wav", 0.4f);
        cacheFrames("YellowHealAnimation.plist");
        auto* aura = Sprite::createWithSpriteFrameName("YellowHealAnimation_1.png");
        aura->setPosition(Vec2::ZERO);
        aura->setScale(_targetDirection == 0 ? 2.9f : 2.3f);
        aura->runAction(animateActionWithNameAndFramesAndDelay("YellowHealAnimation", 30, 0.03f));
        aura->setFlippedX(_targetDirection == 1);
        aura->runAction(Sequence::create(DelayTime::create(0.9f), FadeTo::create(0.03f, 0), nullptr));
        addChild(aura, 0);
    }
    else
    {
        scheduleSoundWithFileWithDelay("Recover4.wav", 0.1f);
        scheduleSoundWithFileWithDelay("Explosion1.wav", 0.2f);
        cacheFrames("anim_ExcessiveForce.plist");
        const int s = _usingIPad ? 2 : 1;
        int y       = _targetDirection == 0 ? -70 : -75;
        auto* force = Sprite::createWithSpriteFrameName("ExcessiveForce_1.png");
        force->setOpacity(255);
        force->setAnchorPoint(kBottomCenter);
        force->setPosition(Vec2(0.0f, (float)(s * y)));
        force->setScale(_targetDirection == 0 ? 2.4f : 1.7f);
        float scale = force->getScale();
        force->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.12f, scale + 0.7f), ScaleTo::create(0.12f, scale), nullptr)));
        force->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("ExcessiveForce", 5, 0.02f)));
        force->setFlippedX(_targetDirection == 0);
        force->runAction(Sequence::create(DelayTime::create(0.8f), FadeTo::create(0.8f, 0), nullptr));
        scheduleFinish(3.6f);
        addChild(force, 0);
        if (_targetDirection == 1)
            force->setRotation(force->getRotation() + 5.0f);
    }
    scheduleFinish(1.9f);
}

// PORT: -[AnimationEngine animation_lifeguard]  @ 0x0016a5d0
void AnimationEngine::animation_lifeguard()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Recover2.wav", 0.3f);
    cacheFrames("anim_LifeGuard.plist");
    auto* guard = Sprite::createWithSpriteFrameName("LifeGuard_1.png");
    guard->setPosition(Vec2::ZERO);
    guard->setScale(_targetDirection == 0 ? 2.4f : 2.0f);
    guard->runAction(Sequence::create(DelayTime::create(1.3f), FadeOut::create(0.2f), nullptr));
    guard->runAction(animateActionWithNameAndFramesAndDelay("LifeGuard", 9, 0.07f));
    addChild(guard, 0);
    guard->setFlippedX(_targetDirection == 0);
    scheduleFinish(2.5f);
}

// PORT: -[AnimationEngine animation_acceleration]  @ 0x0016a848
void AnimationEngine::animation_acceleration()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.2f);
    // The original leaves the height unset when the target is on the other side, so the sprite stays at the origin.
    float y = 0.0f;
    if (_targetDirection == 0)
        y = _usingIPad ? 60.0f : 30.0f;
    auto* sprite = Sprite::create("AccelerationSprite.png");
    sprite->setPosition(Vec2(0.0f, y));
    int direction = _targetDirection;
    sprite->setOpacity(0);
    sprite->setScale(0.01f);
    sprite->runAction(ScaleTo::create(0.1f, direction == 0 ? 1.4f : 1.2f));
    sprite->runAction(
        Sequence::create(FadeTo::create(0.1f, 220), DelayTime::create(0.3f), FadeTo::create(0.35f, 0), nullptr));
    sprite->runAction(Sequence::create(DelayTime::create(0.45f),
                                       MoveBy::create(0.35f, Vec2(direction == 0 ? 250.0f : -250.0f, 0.0f)), nullptr));
    addChild(sprite, 0);
    sprite->setFlippedX(direction == 0);
    scheduleFinish(1.75f);
}

// PORT: -[AnimationEngine animation_distract]  @ 0x0016ab18
void AnimationEngine::animation_distract()
{
    scheduleSoundWithFileWithDelay("Run.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.3f);
    const int s     = _usingIPad ? 2 : 1;
    const bool away = _targetDirection == 0;
    float scale     = away ? 1.4f : 1.2f;
    int baseX       = away ? s * 100 : s * -80;
    int stepX       = away ? s * -40 : s * 35;
    int rotateStep  = away ? -35 : 35;
    int rotation    = away ? 75 : -75;
    int stepY       = _usingIPad ? 90 : 45;
    int offsetX     = 0;
    int offsetY     = 0;
    for (int i = 0; i < 3; ++i)
    {
        auto* sprite = Sprite::create("DistractSprite.png");
        sprite->setPosition(Vec2((float)baseX + (float)offsetX, (float)offsetY));
        sprite->setOpacity(0);
        sprite->setScale(0.01f);
        sprite->setRotation((float)rotation);
        float delay = (float)((double)i * 0.08);
        sprite->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(0.1f, scale), nullptr));
        sprite->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.1f, 220),
                                           DelayTime::create(0.45f), FadeTo::create(0.35f, 0), nullptr));
        addChild(sprite, 0);
        offsetX += stepX;
        rotation += rotateStep;
        offsetY += stepY;
    }
    scheduleFinish(1.9f);
}

// PORT: -[AnimationEngine animation_heavysleep]  @ 0x0016b1d8
void AnimationEngine::animation_heavysleep()
{
    scheduleSoundWithFileWithDelay("Run.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.6f);
    scheduleSoundWithFileWithDelay("Drop-Debuff.wav", 1.0f);
    // The height is only set for one side in the original; the other side keeps the sprite at the origin.
    float y = 0.0f;
    if (_targetDirection == 0)
        y = _usingIPad ? 40.0f : 20.0f;
    float scale = _targetDirection == 0 ? 1.2f : 0.8f;
    const int s = _usingIPad ? 2 : 1;
    for (int i = 0; i < 3; ++i)
    {
        auto* zzz = Sprite::create("HeavySleepSprite.png");
        zzz->setPosition(Vec2(0.0f, y));
        zzz->setOpacity(0);
        zzz->setScale(0.01f);
        float delay = (float)((double)i * 0.6);
        zzz->runAction(Sequence::create(DelayTime::create(delay), ScaleTo::create(0.8f, scale), nullptr));
        zzz->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.2f, 255), DelayTime::create(0.5f),
                                        FadeTo::create(0.4f, 0), nullptr));
        zzz->runAction(Sequence::create(
            DelayTime::create(delay),
            JumpBy::create(1.1f, Vec2((float)(s * 100), (float)(s * 30)), _usingIPad ? 120.0f : 60.0f, 1), nullptr));
        addChild(zzz, 0);
    }
    scheduleFinish(4.5f);
}

// PORT: -[AnimationEngine animation_knockout]  @ 0x0016b568
void AnimationEngine::animation_knockout()
{
    scheduleSoundWithFileWithDelay("Explosion1.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    float y, x;
    if (_targetDirection == 0)
    {
        x = (float)(s * 100);
        y = x;
    }
    else
    {
        y = (float)(s * -65);
        x = (float)(s * -120);
    }
    auto* fist = Sprite::create("Knockout1.png");
    fist->setPosition(Vec2(x, y));
    float scale = _targetDirection == 0 ? 1.3f : 1.0f;
    fist->setScale(scale);
    fist->setOpacity(0);
    fist->runAction(
        Sequence::create(FadeTo::create(0.15f, 255), DelayTime::create(0.45f), FadeTo::create(0.3f, 0), nullptr));
    int push = (_targetDirection == 0 ? s * -15 : s * 15) << 2;
    fist->runAction(MoveBy::create(0.1f, Vec2((float)push, (float)push)));
    addChild(fist, 0);
    auto* impact = Sprite::create("Knockout2.png");
    int offsetX  = _targetDirection == 0 ? s * -120 : s * 120;
    int offsetY  = _targetDirection == 0 ? s * -80 : s * 80;
    impact->setPosition(Vec2(x + (float)offsetX, y + (float)offsetY));
    impact->setOpacity(0);
    impact->runAction(Sequence::create(DelayTime::create(0.15f), FadeTo::create(0.1f, 255), DelayTime::create(0.35f),
                                       FadeTo::create(0.3f, 0), nullptr));
    impact->setScale(scale);
    addChild(impact, 0);
    bool flip = _targetDirection == 1;
    impact->setFlippedX(flip);
    fist->setFlippedX(flip);
    impact->setFlippedY(flip);
    fist->setFlippedY(flip);
    scheduleFinish(2.6f);
}

// PORT: -[AnimationEngine animation_laser]  @ 0x0016c8e0
void AnimationEngine::animation_laser()
{
    scheduleSoundWithFileWithDelay("LaserBeam.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.4f);
    cacheFrames("anim_Laser.plist");
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * 40 : s * 20;
    auto* laser = Sprite::createWithSpriteFrameName("Laser_1.png");
    laser->setPosition(Vec2(0.0f, (float)y));
    laser->setOpacity(0);
    laser->setScale(_targetDirection == 0 ? 3.0f : 2.4f);
    laser->runAction(Sequence::create(FadeTo::create(0.1f, 210), DelayTime::create(0.36f), DelayTime::create(0.05f),
                                      FadeTo::create(0.1f, 0), nullptr));
    laser->runAction(animateActionWithNameAndFramesAndDelay("Laser", 13, 0.04f));
    addChild(laser, 0);
    laser->setFlippedX(_targetDirection == 0);
    scheduleFinish(5.0f);
}

// PORT: -[AnimationEngine animation_clamp]  @ 0x0016ce50
void AnimationEngine::animation_clamp()
{
    scheduleSoundWithFileWithDelay("Wind4.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Run.wav", 0.2f);
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.4f);
    cacheFrames("anim_Clamp.plist");
    auto* clamp = Sprite::createWithSpriteFrameName("Clamp_1.png");
    clamp->setPosition(Vec2::ZERO);
    clamp->setScale(_targetDirection == 0 ? 1.5f : 1.3f);
    clamp->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Clamp", 3, 0.06f)));
    clamp->runAction(Sequence::create(DelayTime::create(0.7f), FadeOut::create(0.4f), nullptr));
    clamp->runAction(JumpBy::create(1.0f, Vec2::ZERO, _usingIPad ? 140.0f : 70.0f, 2));
    addChild(clamp, 0);
    clamp->setFlippedX(_targetDirection == 0);
    scheduleFinish(2.12f);
}

// PORT: -[AnimationEngine animation_dirt]  @ 0x0016d138
void AnimationEngine::animation_dirt()
{
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.2f);
    for (int i = 0; i < 2; ++i)
    {
        // The two puffs use Dirt2.png, then Dirt1.png.
        auto* dirt = Sprite::create(nsformat("Dirt%d.png", 2 - i));
        dirt->setPosition(Vec2::ZERO);
        dirt->setOpacity(0);
        dirt->setScale(0.01f);
        float delay   = (float)((double)i * 0.3);
        int direction = _targetDirection;
        dirt->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.15f, 210), DelayTime::create(0.25f),
                                         FadeOut::create(0.35f), nullptr));
        dirt->runAction(
            Sequence::create(DelayTime::create(delay), ScaleTo::create(0.75f, direction == 0 ? 3.5f : 2.9f), nullptr));
        addChild(dirt, 0);
        dirt->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(2.35f);
}

// PORT: -[AnimationEngine animation_blizzard]  @ 0x0016d410
void AnimationEngine::animation_blizzard()
{
    scheduleSoundWithFileWithDelay("Ice3.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.5f);
    cacheFrames("anim_Blizzard.plist");
    for (int i = 0; i < 2; ++i)
    {
        auto* blizzard = Sprite::createWithSpriteFrameName("Blizzard_1.png");
        blizzard->setPosition(Vec2::ZERO);
        blizzard->setScale(_targetDirection == 0 ? 7.0f : 6.5f);
        blizzard->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Blizzard", 12, 0.04f)));
        blizzard->runAction(
            Sequence::create(FadeTo::create(0.2f, 255), DelayTime::create(1.2f), FadeTo::create(0.5f, 0), nullptr));
        addChild(blizzard, 0);
        blizzard->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(2.9f);
}

// PORT: -[AnimationEngine animation_airpellet]  @ 0x0016d6e8
void AnimationEngine::animation_airpellet()
{
    scheduleSoundWithFileWithDelay("Wind1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Wind2.wav", 0.3f);
    const int s = _usingIPad ? 2 : 1;
    int x, y;
    if (_targetDirection == 0)
    {
        y = s * 110;
        x = s * 130;
    }
    else
    {
        x = s * -140;
        y = s * -80;
    }
    auto* pellet = Sprite::create("AirPellet.png");
    pellet->setPosition(Vec2((float)x, (float)y));
    pellet->setOpacity(0);
    pellet->setScale(_targetDirection == 0 ? 1.2f : 1.0f);
    pellet->runAction(Sequence::create(FadeIn::create(0.1f), DelayTime::create(0.1f), FadeOut::create(0.1f), nullptr));
    int moveX, moveY;
    if (_targetDirection == 0)
    {
        moveX = -200;
        moveY = s * -100;
    }
    else
    {
        moveX = 200;
        moveY = s * 100;
    }
    pellet->runAction(MoveBy::create(0.2f, Vec2((float)(moveX * s), (float)moveY)));
    addChild(pellet, 0);
    bool flip = _targetDirection == 1;
    pellet->setFlippedY(flip);
    pellet->setFlippedX(flip);
    double shift = 0.0;
    if (_targetDirection == 0)
        shift = _usingIPad ? 180.0 : 90.0;
    pellet->setPosition(Vec2((float)((double)pellet->getPosition().x + shift), pellet->getPosition().y));
    scheduleFinish(6.0f);
}

// PORT: -[AnimationEngine animation_headbutt]  @ 0x0016de98
void AnimationEngine::animation_headbutt()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    int x, y;
    if (_targetDirection == 0)
    {
        y = s * 50;
        x = s * 15;
    }
    else
    {
        x = s * -15;
        y = s * 40;
    }
    auto* head = Sprite::create("HeadButt.png");
    head->setPosition(Vec2((float)(x << 1), (float)y));
    head->setOpacity(0);
    int direction = _targetDirection;
    head->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    head->runAction(
        Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.1f, direction == 0 ? 1.4f : 1.2f), nullptr));
    addChild(head, 0);
    head->setFlippedX(_targetDirection == 0);
    scheduleFinish(1.6f);
}

// PORT: -[AnimationEngine animation_doublescratch]  @ 0x0016eb40
void AnimationEngine::animation_doublescratch()
{
    scheduleSoundWithFileWithDelay("scratch_demo.mp3", 0.1f);
    const int s = _usingIPad ? 2 : 1;
    // Two claws (left and right), each leaving three marks one after the other.
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int side = 0; side < 2; ++side)
        {
            float x         = (float)(side * 130) + -65.0f;
            float baseDelay = (float)((double)pass * 0.6 + (double)side * 0.2);
            for (int mark = 0; mark < 3; ++mark)
            {
                auto* scratch = Sprite::create("Scratch1.png");
                if (side == 0)
                    scratch->setFlippedX(true);
                scratch->setAnchorPoint(Vec2((float)side, 1.0f));
                float y = scratch->getContentSize().height + 0.0f;
                scratch->setPosition(Vec2(x, y - (float)(25 * s) - (float)(mark * 30 * s)));
                scratch->setScale(0.0f);
                scratch->runAction(Sequence::create(
                    DelayTime::create(baseDelay), ScaleTo::create(0.17f, _targetDirection == 0 ? 1.3f : 1.0f),
                    DelayTime::create((float)((double)mark * 0.2 + 0.1)), FadeOut::create(0.4f), nullptr));
                addChild(scratch, 0);
            }
        }
    }
    scheduleFinish(2.67f);
}

// PORT: -[AnimationEngine animation_headsmash]  @ 0x0016ee8c
void AnimationEngine::animation_headsmash()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.2f);
    const int s = _usingIPad ? 2 : 1;
    int x, y;
    if (_targetDirection == 0)
    {
        y = s * 50;
        x = s * 15;
    }
    else
    {
        x = s * -15;
        y = s * 40;
    }
    auto* head = Sprite::create("HeadButt.png");
    head->setPosition(Vec2((float)(x << 1), (float)y));
    head->setOpacity(0);
    int direction = _targetDirection;
    head->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    head->runAction(
        Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.1f, direction == 0 ? 1.4f : 1.2f), nullptr));
    addChild(head, 0);
    head->setFlippedX(_targetDirection == 0);
    scheduleFinish(1.6f);
}

// PORT: -[AnimationEngine animation_drunkfist]  @ 0x0016f130
void AnimationEngine::animation_drunkfist()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    auto* fist = Sprite::create("Fist.png");
    fist->setPosition(Vec2::ZERO);
    fist->setOpacity(0);
    fist->setRotation(30.0f);
    float scale = _targetDirection == 0 ? 2.4f : 2.0f;
    fist->setScale(scale);
    fist->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                     FadeTo::create(0.35f, 0), nullptr));
    fist->runAction(Sequence::create(DelayTime::create(0.1f), ScaleTo::create(0.08f, scale + -1.0f), nullptr));
    fist->runAction(Sequence::create(DelayTime::create(0.1f), RotateBy::create(0.1f, -30.0f), nullptr));
    addChild(fist, 0);
    fist->setFlippedX(_targetDirection == 0);
    auto* punch = Sprite::create("Punch1.png");
    punch->setPosition(Vec2::ZERO);
    punch->setOpacity(0);
    punch->runAction(Sequence::create(DelayTime::create(0.3f), DelayTime::create(0.1f), FadeTo::create(0.05f, 255),
                                      DelayTime::create(0.1f), FadeTo::create(0.65f, 0), nullptr));
    punch->runAction(Sequence::create(DelayTime::create(0.3f), DelayTime::create(0.1f),
                                      ScaleTo::create(0.1f, scale + 0.8f), nullptr));
    addChild(punch, 0);
    punch->setFlippedX(_targetDirection == 0);
    scheduleFinish(3.0f);
}

// PORT: -[AnimationEngine animation_dumbattack]  @ 0x0016f5b8
void AnimationEngine::animation_dumbattack()
{
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.1f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.3f);
    scheduleSoundWithFileWithDelay("bite_demo.wav", 0.5f);
    const int s = _usingIPad ? 2 : 1;
    for (int i = 0; i < 3; ++i)
    {
        auto* punch = Sprite::create(nsformat("Punch%d.png", (int)(randomUniform(3) + 1)));
        if (i == 2)
            punch->setPosition(Vec2(0.0f - (float)(s * 50), (float)(s * 60)));
        else if (i == 1)
            punch->setPosition(Vec2(_usingIPad ? 100.0f : 50.0f, 0.0f));
        else
            punch->setPosition(Vec2(0.0f - (float)(s * 50), 0.0f - (float)(s * 60)));
        punch->setOpacity(0);
        int direction = _targetDirection;
        float delay   = (float)((double)i * 0.18 + 0.1);
        punch->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(0.05f, 255), DelayTime::create(0.1f),
                                          FadeTo::create(0.35f, 0), nullptr));
        punch->runAction(
            Sequence::create(DelayTime::create(delay), ScaleTo::create(0.1f, direction == 0 ? 2.2f : 1.8f), nullptr));
        addChild(punch, 0);
        punch->setFlippedX(_targetDirection == 0);
    }
    scheduleFinish(2.14f);
}

// PORT: -[AnimationEngine animation_blindinglight]  @ 0x0016f998
void AnimationEngine::animation_blindinglight()
{
    scheduleSoundWithFileWithDelay("Ice4b.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Ice4b.wav", 0.3f);
    auto* flash = Sprite::create("WhitePixel.png");
    flash->setPosition(Vec2::ZERO);
    flash->setScale(1500.0f);
    addChild(flash, 0);
    flash->runAction(FadeOut::create(1.0f));
    scheduleFinish(2.0f);
}

// PORT: -[AnimationEngine animation_incinerate]  @ 0x00170568
void AnimationEngine::animation_incinerate()
{
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.5f);
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.8f);
    scheduleSoundWithFileWithDelay("Fire2.wav", 1.0f);
    cacheFrames("anim_FireColumn.plist");
    const int s = _usingIPad ? 2 : 1;
    int y, baseX;
    if (_targetDirection == 0)
    {
        y     = s * -50;
        baseX = s * -60;
    }
    else
    {
        baseX = s * -50;
        y     = s * -60;
    }
    for (int i = 0; i < 3; ++i)
    {
        auto* column = Sprite::createWithSpriteFrameName("FireColumn_1.png");
        column->setAnchorPoint(kBottomCenter);
        column->setPosition(Vec2((float)baseX + (float)(i * 60 * s), (float)y));
        column->setScaleX(_targetDirection == 0 ? 2.3f : 2.0f);
        column->setScaleY(0.01f);
        column->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("FireColumn", 12, 0.02f)));
        float delay = (float)((double)i * 0.15);
        column->runAction(Sequence::create(DelayTime::create(delay), FadeIn::create(0.2f), nullptr));
        column->runAction(Sequence::create(
            DelayTime::create(delay), ScaleTo::create(0.15f, column->getScaleX(), _targetDirection == 0 ? 2.8f : 2.6f),
            nullptr));
        column->runAction(
            Sequence::create(DelayTime::create(delay), DelayTime::create(1.0f), FadeOut::create(0.2f), nullptr));
        column->setFlippedX(_targetDirection == 0);
        addChild(column, 0);
    }
    scheduleFinish(2.0f);
}

// PORT: -[AnimationEngine animation_firerage]  @ 0x00170a48
void AnimationEngine::animation_firerage()
{
    scheduleSoundWithFileWithDelay("Fire1.wav", 0.1f);
    scheduleSoundWithFileWithDelay("Fire2.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Recover4.wav", 0.4f);
    cacheFrames("anim_Flame.plist");
    const int s = _usingIPad ? 2 : 1;
    int y       = _targetDirection == 0 ? s * -35 : s * -40;
    auto* flame = Sprite::createWithSpriteFrameName("Flame_1.png");
    flame->setAnchorPoint(kBottomCenter);
    flame->setPosition(Vec2(0.0f, (float)y));
    flame->setScale(0.0f);
    flame->setOpacity(0);
    flame->runAction(RepeatForever::create(animateActionWithNameAndFramesAndDelay("Flame", 12, 0.05f)));
    flame->runAction(ScaleTo::create(0.2f, 5.2f));
    flame->runAction(
        Sequence::create(FadeTo::create(0.15f, 150), DelayTime::create(1.5f), FadeOut::create(0.35f), nullptr));
    addChild(flame, 1000);
    auto* eyes = Sprite::create("IntimidateEyes.png");
    eyes->setPosition(Vec2(0.0f, (float)y + (_usingIPad ? 140.0f : 70.0f)));
    eyes->setFlippedX(_targetDirection == 0);
    addChild(eyes, 1001);
    float scale = _targetDirection == 0 ? 1.5f : 1.3f;
    eyes->setScaleX(scale);
    eyes->setScaleY(0.1f);
    eyes->runAction(Sequence::create(ScaleTo::create(0.08f, scale, scale), DelayTime::create(1.55f),
                                     FadeTo::create(0.15f, 0), nullptr));
    scheduleFinish(3.0f);
}

// PORT: -[AnimationEngine animation_doublesmash]  @ 0x00170ef0
void AnimationEngine::animation_doublesmash()
{
    scheduleSoundWithFileWithDelay("Mineral2.wav", 0.3f);
    scheduleSoundWithFileWithDelay("Mineral2.wav", 0.65f);
    for (int blow = 0; blow < 2; ++blow)
    {
        const int s = _usingIPad ? 2 : 1;
        float x, y;
        if (blow == 0)
        {
            x = (float)(s * -60);
            y = (float)(s * -40);
        }
        else
        {
            x = (float)(s * 25);
            y = x;
        }
        int direction = _targetDirection;
        auto* rock    = Sprite::create("AvalancheSprite1.png");
        rock->setPosition(Vec2(x, y));
        rock->setScale(direction == 0 ? 2.5f : 2.1f);
        rock->setOpacity(0);
        double delay = (double)blow * 0.3;
        rock->runAction(Sequence::create(DelayTime::create((float)delay), RotateBy::create(0.35f, 360.0f), nullptr));
        rock->runAction(Sequence::create(DelayTime::create((float)delay), ScaleTo::create(0.28f, 0.1f), nullptr));
        rock->runAction(
            Sequence::create(DelayTime::create((float)delay), FadeIn::create(0.01f), FadeOut::create(0.5f), nullptr));
        addChild(rock, 10);
        float fadeDelay = (float)(delay + 0.8);
        float jumpDelay = (float)(delay + 0.28);
        float spinTime  = (float)(delay + 0.88);
        for (int piece = 0; piece < 12; ++piece)
        {
            float targetX = x - (_usingIPad ? 320.0f : 160.0f) + (float)((_usingIPad ? 2 : 1) * randomUniform(320));
            uint32_t drop = randomUniform(25);
            float targetY;
            if (blow == 0)
                targetY = y - (float)((_usingIPad ? 2 : 1) * (drop + 20));
            else
                targetY = y - (float)((_usingIPad ? 2 : 1) * (drop + 65));
            auto* chunk = Sprite::create("AvalancheSprite1.png");
            chunk->setPosition(Vec2(x, y));
            chunk->setScale(0.25f);
            chunk->setOpacity(0);
            chunk->runAction(RotateBy::create(spinTime, randomUniform(2) == 0 ? -360.0f : 360.0f));
            uint32_t flight = randomUniform(10);
            uint32_t height = randomUniform(70);
            chunk->runAction(
                Sequence::create(DelayTime::create(jumpDelay),
                                 JumpTo::create((float)((double)flight * 0.03 + 0.42), Vec2(targetX, targetY),
                                                (float)((_usingIPad ? 2 : 1) * (height + 40)), 1),
                                 nullptr));
            chunk->runAction(Sequence::create(DelayTime::create(jumpDelay), FadeIn::create(0.01f), nullptr));
            chunk->runAction(Sequence::create(DelayTime::create(fadeDelay), FadeOut::create(1.5f), nullptr));
            addChild(chunk, 10);
        }
    }
    scheduleFinish(6.5f);
}

// PORT: -[AnimationEngine cleanCache]  @ 0x00171e78
void AnimationEngine::cleanCache()
{
    for (auto& cached : _cachedFiles)
    {
        const std::string& file = cached.asString();
        SpriteFrameCache::getInstance()->removeSpriteFramesFromFile(file);
        // The heal sheets' textures are dropped from the texture cache together with their frames.
        if (lowercase(file) == "healanimation.plist")
            Director::getInstance()->getTextureCache()->removeTextureForKey("HealAnimation.png");
        else if (lowercase(file) == "redhealanimation.plist")
            Director::getInstance()->getTextureCache()->removeTextureForKey("RedHealAnimation.png");
        else if (lowercase(file) == "yellowhealanimation.plist")
            Director::getInstance()->getTextureCache()->removeTextureForKey("YellowHealAnimation.png");
    }
    _cachedFiles.clear();
}
}  // namespace mm
