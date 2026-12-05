#include "game/PROBattleMonster.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
ax::ValueMap* statsOf(ax::ValueMap& monster)
{
    auto it = monster.find("Stats");
    return it != monster.end() && it->second.getType() == ax::Value::Type::MAP ? &it->second.asValueMap() : nullptr;
}

ax::ValueVector* effectsOf(ax::ValueMap& monster)
{
    auto it = monster.find("Effects");
    return it != monster.end() && it->second.getType() == ax::Value::Type::VECTOR ? &it->second.asValueVector()
                                                                                  : nullptr;
}
}  // namespace

// A translucent copy of the idle sprite that fades in and out for the mirage moves.
ax::Sprite* PROBattleMonster::spawnGhostSprite()
{
    std::string frame;
    if (!GameData::sharedData()->ultraLowQualityMode())
        frame = nsformat("%@_%@_Idle1.png", _coreName, _direction);
    else
        frame = nsformat("RawSprite_%@_%@.png", _direction, _coreName);
    auto* ghost = spriteWithFrameName(frame);
    if (_sprite)
        ghost->setPosition(_sprite->getPosition());
    addChild(ghost, 0);
    if (auto* idle = animationForName("Idle"))
        ghost->runAction(RepeatForever::create(idle));
    ghost->setOpacity(0);
    ghost->runAction(Sequence::create(FadeTo::create(0.4f, 150), DelayTime::create(1.6f), FadeTo::create(0.4f, 0),
                                      CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    return ghost;
}

// Per-monster nudge of the turn arrow and ring: "backX,backY,frontX,frontY".
ax::Vec2 PROBattleMonster::ringPositionModifier()
{
    const Value& modifier = at(_core_Data, "RingPositionModifier");
    if (modifier.getType() == Value::Type::NONE)
        return Vec2::ZERO;
    auto parts = split(modifier.asString(), ",");
    if (parts.size() < 4)
        return Vec2::ZERO;
    const bool back = isBack();
    return Vec2(static_cast<float>(objc::intValue(parts[back ? 0 : 2])),
                static_cast<float>(objc::intValue(parts[back ? 1 : 3])));
}

PROBattleMonster::~PROBattleMonster()
{
    // Nodes tagged with the extra tag 0x1c03 (user data) keep their sheets loaded.
    if (reinterpret_cast<intptr_t>(getUserData()) != 0x1c03)
        unloadCache();
}

// PORT: -[PROBattleMonster initWithData:andDirection:]  @ 0x000ea6a8
bool PROBattleMonster::initWithDataAndDirection(ax::ValueMap& data0, const std::string& direction1)
{
    if (!Node::init())
        return false;
    _direction = direction1;
    _usingIPad = GameData::sharedData()->ipad();
    setInitialMicromonSelectionScreen(false);
    setReversibleAnimation(true);
    loadDataWithInstanceData(data0);
    loadCache();
    loadSprite();
    playIdleAnimation();
    return true;
}

// PORT: -[PROBattleMonster initWithDataForInitialMicromonSelectionScreen:andDirection:]  @ 0x000ea7c8
bool PROBattleMonster::initWithDataForInitialMicromonSelectionScreenAndDirection(const ax::ValueMap& screen0,
                                                                                 const std::string& direction1)
{
    if (!Node::init())
        return false;
    _direction = direction1;
    _usingIPad = GameData::sharedData()->ipad();
    setInitialMicromonSelectionScreen(true);
    setReversibleAnimation(true);
    // The selection screen passes a freshly generated monster; keep it alive with this node.
    _ownedData = screen0;
    loadDataWithInstanceData(_ownedData);
    loadCache();
    loadSprite();
    playIdleAnimation();
    return true;
}

// PORT: -[PROBattleMonster loadDataWithInstanceData:]  @ 0x000ea8e8
void PROBattleMonster::loadDataWithInstanceData(ax::ValueMap& data0)
{
    _instance_Data  = &data0;
    _coreName       = objc::str(at(data0, "Name"));
    _core_Data      = asMap(at(GameData::sharedData()->mobimon(), _coreName));
    _idleInterval   = objc::floatValue(at(_core_Data, "IdleInterval"));
    _attackInterval = objc::floatValue(at(_core_Data, "AttackInterval"));
}

// PORT: -[PROBattleMonster loadCache]  @ 0x000ea9f0
void PROBattleMonster::loadCache()
{
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
        return;
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    // The selection screen uses the "X" variant of the sheets.
    const std::string prefix = _initialMicromonSelectionScreen ? "X" : "";
    for (int i = 1; i < 4; ++i)
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile(
            nsformat("%@%@_%@%d.plist", prefix, _coreName, _direction, i));
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[PROBattleMonster unloadCache]  @ 0x000eab80
void PROBattleMonster::unloadCache()
{
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
        return;
    if (gd->wasInSinglePlayerBattle() && OnlineBattleManager::sharedManager()->isMultiplayerBattle())
    {
        // The monster locked in for this side of an online battle keeps its sheets loaded.
        const std::string& locked =
            lowercase(_direction) == "front" ? gd->lockedFrontMonster() : gd->lockedBackMonster();
        if (lowercase(locked) == lowercase(_coreName))
            return;
    }
    const std::string prefix = _initialMicromonSelectionScreen ? "X" : "";
    for (int i = 1; i < 4; ++i)
    {
        // The frame cache entry is removed by the sheet name without the "X" prefix, the texture with it.
        SpriteFrameCache::getInstance()->removeSpriteFramesFromFile(
            nsformat("%@_%@%d.plist", _coreName, _direction, i));
        Director::getInstance()->getTextureCache()->removeTextureForKey(
            nsformat("%@%@_%@%d.png", prefix, _coreName, _direction, i));
    }
}

// PORT: -[PROBattleMonster loadSprite]  @ 0x000eadd4
void PROBattleMonster::loadSprite()
{
    const bool ultraLow = GameData::sharedData()->ultraLowQualityMode();
    if (!ultraLow)
    {
        const std::string prefix = _initialMicromonSelectionScreen ? "X" : "";
        _sprite                  = spriteWithFrameName(nsformat("%@%@_%@_Idle1.png", prefix, _coreName, _direction));
        _sprite->setPosition(battlePosition());
    }
    else
    {
        _sprite = Sprite::create(nsformat("RawSprite_%@_%@.png", _direction, _coreName));
        _sprite->setPosition(battlePosition());
        // Without animation frames the still sprite breathes by stretching and bobbing.
        _sprite->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.5f, 1.0f, 1.03f), ScaleTo::create(0.8f, 1.0f, 1.0f), nullptr)));
        const float bob = _usingIPad ? 4.0f : 2.0f;
        _sprite->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(0.5f, Vec2(0, bob)), MoveBy::create(0.8f, Vec2(0, -bob)), nullptr)));
    }
    addChild(_sprite, 0);
}

// PORT: -[PROBattleMonster playAnimationWithName:]  @ 0x000eb124
void PROBattleMonster::playAnimationWithName(const std::string& name0)
{
    // The original compares against the literal "_name" rather than the argument, so this never blocks.
    if (_diedOnce || _currentAnimation == "_name")
        return;
    setCurrentAnimation(name0);
    _sprite->stopActionByTag(500);
    auto* gd = GameData::sharedData();
    if (name0 == "Idle")
    {
        if (!gd->ultraLowQualityMode())
        {
            // PORT: the original never stops the previous idle loop, so after each attack one more loop runs on the
            // sprite. cocos2d 1.x set the frame on every tick and the newest loop won; Axmol's Animate sets it only
            // when its next frame starts, so the loops took turns and the monster jittered. Tagging the loop lets the
            // stopActionByTag above remove the old one, which gives the original's picture.
            auto* idle = RepeatForever::create(animationForName(name0));
            idle->setTag(500);
            _sprite->runAction(idle);
        }
        return;
    }
    if (name0 != "Attack" && name0 != "Hit")
        return;

    const float k           = _usingIPad ? 2.0f : 1.0f;
    FiniteTimeAction* first = nullptr;
    if (!gd->ultraLowQualityMode())
    {
        first = animationForName(name0);
    }
    else if (name0 != "Attack")
    {
        first = DelayTime::create(0.4f);
    }
    else
    {
        // Without frames an attack is a quick lunge toward the opponent and back.
        const float lunge = lowercase(_direction) == "back" ? 30.0f * k : -30.0f * k;
        first =
            Sequence::create(MoveBy::create(0.08f, Vec2(lunge, 0)), MoveBy::create(0.08f, Vec2(-lunge, 0)), nullptr);
    }
    _sprite->runAction(Sequence::create(first, CallFunc::create([this] { playIdleAnimation(); }), nullptr));

    if (name0 != "Hit")
        return;
    Audio::shared().playEffect("Damage.wav");
    _sprite->runAction(
        Repeat::create(Sequence::create(MoveBy::create(0.02f, Vec2(7, 0)), MoveBy::create(0.04f, Vec2(-14, 0)),
                                        MoveBy::create(0.02f, Vec2(7, 0)), nullptr),
                       5));
    if (!gd->ultraLowQualityMode())
    {
        doHitEffectAnimation();
        return;
    }
    // Without frames a hit is shown by flickering the sprite.
    _sprite->runAction(Repeat::create(Sequence::create(FadeTo::create(0.001f, 0), DelayTime::create(0.04f),
                                                       FadeTo::create(0.001f, 255), DelayTime::create(0.04f), nullptr),
                                      8));
}

// PORT: -[PROBattleMonster playIdleAnimation]  @ 0x000eb828
void PROBattleMonster::playIdleAnimation()
{
    unschedule("playIdleAnimation");
    playAnimationWithName("Idle");
}

// PORT: -[PROBattleMonster playAttackAnimation]  @ 0x000eb86c
void PROBattleMonster::playAttackAnimation()
{
    unschedule("playAttackAnimation");
    playAnimationWithName("Attack");
}

// PORT: -[PROBattleMonster playDeathAnimation]  @ 0x000eb8b0
void PROBattleMonster::playDeathAnimation()
{
    if (_diedOnce)
        return;
    Audio::shared().playEffect("FaintSound.wav");
    _diedOnce = true;
    _sprite->runAction(MoveBy::create(0.15f, Vec2(0, _usingIPad ? -140.0f : -70.0f)));
    _sprite->runAction(FadeOut::create(0.15f));
}

// PORT: -[PROBattleMonster spawnShadow]  @ 0x000eb9b0
void PROBattleMonster::spawnShadow()
{
    std::string frame;
    if (!GameData::sharedData()->ultraLowQualityMode())
        frame = nsformat("%@_%@_Idle1.png", _coreName, _direction);
    else
        frame = nsformat("RawSprite_%@_%@.png", _direction, _coreName);
    auto* shadow = spriteWithFrameName(frame);
    if (_sprite)
        shadow->setPosition(_sprite->getPosition());
    addChild(shadow, 0);
    shadow->runAction(
        Sequence::create(FadeTo::create(0.4f, 0), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
}

// PORT: -[PROBattleMonster stopSpawningShadows]  @ 0x000ebb7c
void PROBattleMonster::stopSpawningShadows()
{
    unschedule("spawnShadow");
}

// PORT: -[PROBattleMonster playReviveAnimation]  @ 0x000ebb98
void PROBattleMonster::playReviveAnimation()
{
    _diedOnce = false;
    _sprite->runAction(MoveBy::create(0.1f, Vec2(0, _usingIPad ? 140.0f : 70.0f)));
    _sprite->runAction(FadeIn::create(0.1f));
}

// PORT: -[PROBattleMonster animationForName:]  @ 0x000ebc58
ax::Animate* PROBattleMonster::animationForName(const std::string& name0)
{
    if (GameData::sharedData()->ultraLowQualityMode())
        return nullptr;
    auto frames = animationFramesForName(name0);
    // Only the idle loop has its own interval; the attack interval is tested against "idle" as well in the
    // original, so it never applies and every other animation runs at 0.04.
    float delay     = lowercase(name0) == "idle" ? _idleInterval : 0.04f;
    auto* animation = Animation::createWithSpriteFrames(frames, delay);
    animation->setRestoreOriginalFrame(false);
    auto* animate = Animate::create(animation);
    animate->setTag(500);
    return animate;
}

// PORT: -[PROBattleMonster animationFramesForName:]  @ 0x000ebd8c
ax::Vector<ax::SpriteFrame*> PROBattleMonster::animationFramesForName(const std::string& name0)
{
    ax::Vector<ax::SpriteFrame*> frames;
    if (GameData::sharedData()->ultraLowQualityMode() || !reversibleAnimation())
        return frames;
    const std::string prefix = _initialMicromonSelectionScreen ? "X" : "";
    const bool hit           = name0 == "Hit";
    const int count          = name0 == "Attack" ? 8 : 10;
    auto* cache              = SpriteFrameCache::getInstance();
    auto frameAt             = [&](int i) {
        return cache->getSpriteFrameByName(
            nsformat("%@%@_%@_%@%d.png", prefix, _coreName, _direction, name0, hit ? 1 : i));
    };
    // Played forward, then back again without repeating the last frame.
    for (int i = 1; i <= count; ++i)
        frames.pushBack(frameAt(i));
    for (int i = count - 1; i > 0; --i)
        frames.pushBack(frameAt(i));
    return frames;
}

// PORT: -[PROBattleMonster prepareForReplacement]  @ 0x000ebfe8
void PROBattleMonster::prepareForReplacement()
{
    unloadCache();
}

// PORT: -[PROBattleMonster battlePosition]  @ 0x000ebff8
ax::Vec2 PROBattleMonster::battlePosition()
{
    // "backX,backY,frontX,frontY"; the iPad layout doubles everything.
    auto parts  = split(objc::str(at(_core_Data, "BattlePosition")), ",");
    const int k = _usingIPad ? 2 : 1;
    int xi, yi;
    if (_direction == "Front")
    {
        xi = 2;
        yi = 3;
    }
    else if (_direction == "Back")
    {
        xi = 0;
        yi = 1;
    }
    else
        return Vec2::ZERO;
    if (static_cast<int>(parts.size()) <= yi)
        return Vec2::ZERO;
    return Vec2(static_cast<float>(objc::intValue(parts[xi]) * k), static_cast<float>(objc::intValue(parts[yi]) * k));
}

// PORT: -[PROBattleMonster spawnAnimationWithDelay:]  @ 0x000ec1d8
void PROBattleMonster::spawnAnimationWithDelay(float delay)
{
    spawnAnimationWithDelayAndWholeDelay(delay, 0.0f);
}

// PORT: -[PROBattleMonster spawnAnimationWithDelay:andWholeDelay:]  @ 0x000ec1f0
void PROBattleMonster::spawnAnimationWithDelayAndWholeDelay(float delay0, float delay1)
{
    if (delay1 <= 0.0f)
        doSpawnAnimation();
    else
        schedule([this](float) { doSpawnAnimation(); }, delay1, "doSpawnAnimation");
    _sprite->setOpacity(0);
    // The faster ultra low quality path has no frame animation to wait for.
    const bool ultraLow = GameData::sharedData()->ultraLowQualityMode();
    float wait;
    if (delay0 < 0.2f)
        wait = ultraLow ? 0.55f : 1.05f;
    else
        wait = std::max(0.0f, delay0 - 0.3f);
    _sprite->runAction(Sequence::create(DelayTime::create(wait), FadeIn::create(0.2f), nullptr));
}

// PORT: -[PROBattleMonster doSpawnAnimation]  @ 0x000ec3e0
void PROBattleMonster::doSpawnAnimation()
{
    unschedule("doSpawnAnimation");
    if (GameData::sharedData()->ultraLowQualityMode())
        return;
    auto* spawn = mm::create<SpawnAnimation>();
    spawn->setPosition(Vec2::ZERO);
    addChild(spawn, 1000);
    auto* gd = GameData::sharedData();
    if (lowercase(_direction) != "back")
    {
        spawn->getBody()->setColor(Color3B(255, 75, 105));
        if (gd->iphone5())
            spawn->setPosition(Vec2(75, 120));
        else if (gd->ipad())
            spawn->setPosition(Vec2(150, 60));
        else
            spawn->setPosition(Vec2(135, 120));
        spawn->setScale(0.85f);
        return;
    }
    if (gd->iphone5())
        spawn->setPosition(Vec2(-170, 30));
    else if (gd->ipad())
        spawn->setPosition(Vec2(-260, 60));
    else
        spawn->setPosition(Vec2(-110, 30));
    spawn->setScale(1.0f);
}

// PORT: -[PROBattleMonster doRedSpawnAnimation]  @ 0x000ec628
void PROBattleMonster::doRedSpawnAnimation()
{
    unschedule("doRedSpawnAnimation");
    if (GameData::sharedData()->ultraLowQualityMode())
        return;
    auto* spawn = mm::create<SpawnAnimation>();
    spawn->setPosition(Vec2::ZERO);
    addChild(spawn, 1000);
    spawn->getBody()->setColor(Color3B(255, 75, 105));
    auto* gd      = GameData::sharedData();
    const float k = _usingIPad ? 2.0f : 1.0f;
    if (lowercase(_direction) != "back")
    {
        if (gd->iphone5())
            spawn->setPosition(Vec2(75, 120));
        else if (gd->ipad())
            spawn->setPosition(Vec2(150, 240));
        else
            spawn->setPosition(Vec2(135 * k, 120 * k));
        spawn->setScale(0.85f);
        return;
    }
    if (gd->iphone5())
        spawn->setPosition(Vec2(-170, 30));
    else if (gd->ipad())
        spawn->setPosition(Vec2(-260, 60));
    else
        spawn->setPosition(Vec2(-110 * k, 30 * k));
    spawn->setScale(1.0f);
}

// PORT: -[PROBattleMonster doSlamHitAnimation]  @ 0x000ec8c8
void PROBattleMonster::doSlamHitAnimation()
{
    unschedule("doSlamHitAnimation");
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* jump    = JumpBy::create(0.3f, Vec2::ZERO, 50.0f * k, 1);
    auto* shake   = Repeat::create(Sequence::create(MoveBy::create(0.02f, Vec2(20.0f * k, 0)),
                                                    MoveBy::create(0.02f, Vec2(-20.0f * k, 0)), nullptr),
                                 _usingIPad ? 4 : 8);
    runAction(Sequence::create(jump, shake, CallFunc::create([this] { reposition(); }), nullptr));
}

// PORT: -[PROBattleMonster recallAnimationWithDelay:]  @ 0x000eca70
void PROBattleMonster::recallAnimationWithDelay(float delay)
{
    schedule([this](float) { doRecallAnimation(); }, delay, "doRecallAnimation");
}

// PORT: -[PROBattleMonster doRecallAnimation]  @ 0x000eca90
void PROBattleMonster::doRecallAnimation()
{
    unschedule("doRecallAnimation");
    toggleTurnRing(false);
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
    {
        _sprite->runAction(Sequence::create(DelayTime::create(0.2f), FadeTo::create(0.3f, 0), nullptr));
        return;
    }
    _sprite->runAction(Sequence::create(DelayTime::create(0.5f), FadeTo::create(0.05f, 0), nullptr));
    auto* teleport = spriteWithFrameName("TeleportAnimation1.png");
    addChild(teleport, 10000);
    auto* animation = Animation::createWithSpriteFrames(gd->getRecallAnimationFrames(), 0.045f);
    animation->setRestoreOriginalFrame(false);
    teleport->runAction(
        Sequence::create(Animate::create(animation), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    Audio::shared().playEffect("SpawningSound.wav");
    const float k = _usingIPad ? 2.0f : 1.0f;
    if (lowercase(_direction) == "back")
    {
        if (gd->iphone5())
            teleport->setPosition(Vec2(130, 160));
        else if (gd->ipad())
            teleport->setPosition(Vec2(260, 320));
        else
            teleport->setPosition(Vec2(130 * k, 160 * k));
        teleport->setScale(1.0f);
        return;
    }
    teleport->setColor(Color3B(255, 75, 105));
    if (gd->iphone5())
        teleport->setPosition(Vec2(365, 240));
    else if (gd->ipad())
        teleport->setPosition(Vec2(730, 480));
    else
        teleport->setPosition(Vec2(365 * k, 240 * k));
    teleport->setScale(0.9f);
}

// PORT: -[PROBattleMonster doRecallAnimationForEvolution]  @ 0x000ecf54
void PROBattleMonster::doRecallAnimationForEvolution()
{
    unschedule("doRecallAnimationForEvolution");
    toggleTurnRing(false);
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
        return;
    auto* teleport  = spriteWithFrameName("TeleportAnimation1.png");
    auto* animation = Animation::createWithSpriteFrames(gd->getRecallAnimationFrames(), 0.04f);
    animation->setRestoreOriginalFrame(false);
    teleport->runAction(
        Sequence::create(Animate::create(animation), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    // The monster appears as the flash peaks.
    _sprite->setOpacity(0);
    _sprite->runAction(Sequence::create(DelayTime::create(0.35f), FadeTo::create(0.01f, 255), nullptr));
    Audio::shared().playEffect("SpawningSound.wav");
    teleport->setScale(1.3f);
    const Size size = _sprite->getContentSize();
    teleport->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f + (_usingIPad ? 100.0f : 50.0f)));
    _sprite->addChild(teleport, 100);
}

// PORT: -[PROBattleMonster doHitEffectAnimation]  @ 0x000ed268
void PROBattleMonster::doHitEffectAnimation()
{
    unschedule("doHitEffectAnimation");
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
        return;
    auto* effect = spriteWithFrameName("HitEffect1.png");
    addChild(effect, 10000);
    auto* animation = Animation::createWithSpriteFrames(gd->getHitAnimationFrames(), 0.045f);
    animation->setRestoreOriginalFrame(false);
    effect->runAction(Sequence::create(Repeat::create(Animate::create(animation), gd->numberOfHitEffects()),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    if (lowercase(_direction) != "back")
    {
        effect->setPosition(!gd->iphone5() && gd->ipad() ? Vec2(730, 420) : Vec2(365, 210));
        effect->setScale(1.0f);
        return;
    }
    if (gd->iphone5())
        effect->setPosition(Vec2(115, 115));
    else if (gd->ipad())
        effect->setPosition(Vec2(230, 230));
    else
        effect->setPosition(Vec2(130, 115));
    effect->setScale(1.3f);
}

// PORT: -[PROBattleMonster doHealEffectAnimation]  @ 0x000ed570
void PROBattleMonster::doHealEffectAnimation()
{
    unschedule("doHealEffectAnimation");
    Audio::shared().playEffect("Recover2.wav");
    auto* gd     = GameData::sharedData();
    auto* effect = spriteWithFrameName("HealAnimation_1.png");
    addChild(effect, 10000);
    auto* animation = Animation::createWithSpriteFrames(gd->getHealAnimationFrames(), 0.02f);
    animation->setRestoreOriginalFrame(false);
    effect->runAction(
        Sequence::create(Animate::create(animation), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    effect->setColor(Color3B(255, 200, 220));
    if (lowercase(_direction) != "back")
    {
        effect->setPosition(!gd->iphone5() && gd->ipad() ? Vec2(730, 420) : Vec2(365, 210));
        effect->setScale(1.7f);
        return;
    }
    if (gd->iphone5())
        effect->setPosition(Vec2(145, 110));
    else if (gd->ipad())
        effect->setPosition(Vec2(290, 220));
    else
        effect->setPosition(Vec2(160, 110));
    effect->setScale(2.4f);
}

// PORT: -[PROBattleMonster doBlueRecallAnimation]  @ 0x000ed86c
void PROBattleMonster::doBlueRecallAnimation()
{
    unschedule("doRecallAnimation");
    unschedule("doBlueRecallAnimation");
    toggleTurnRing(false);
    auto* gd = GameData::sharedData();
    if (gd->ultraLowQualityMode())
    {
        _sprite->runAction(Sequence::create(DelayTime::create(0.2f), FadeTo::create(0.05f, 0), nullptr));
        return;
    }
    auto* teleport = spriteWithFrameName("TeleportAnimation1.png");
    addChild(teleport, 10000);
    auto* animation = Animation::createWithSpriteFrames(gd->getRecallAnimationFrames(), 0.045f);
    animation->setRestoreOriginalFrame(false);
    teleport->runAction(
        Sequence::create(Animate::create(animation), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    _sprite->runAction(Sequence::create(DelayTime::create(0.5f), FadeTo::create(0.05f, 0), nullptr));
    Audio::shared().playEffect("SpawningSound.wav");
    if (lowercase(_direction) == "back")
    {
        if (gd->iphone5())
            teleport->setPosition(Vec2(145, 160));
        else if (gd->ipad())
            teleport->setPosition(Vec2(290, 320));
        else
            teleport->setPosition(Vec2(160, 160));
        teleport->setScale(1.0f);
        return;
    }
    teleport->setPosition(!gd->iphone5() && gd->ipad() ? Vec2(730, 480) : Vec2(365, 240));
    teleport->setScale(0.9f);
}

// PORT: -[PROBattleMonster getInstanceData]  @ 0x000edccc
ax::ValueMap& PROBattleMonster::getInstanceData()
{
    return *_instance_Data;
}

// PORT: -[PROBattleMonster overwriteInstanceData:]  @ 0x000edcdc
void PROBattleMonster::overwriteInstanceData(const ax::ValueMap& data0)
{
    for (const auto& kv : data0)
        (*_instance_Data)[kv.first] = kv.second;
}

// PORT: -[PROBattleMonster getCoreData]  @ 0x000edcfc
ax::ValueMap& PROBattleMonster::getCoreData()
{
    return _core_Data;
}

// PORT: -[PROBattleMonster getActiveSkills]  @ 0x000edd0c
ax::ValueVector PROBattleMonster::getActiveSkills()
{
    const Value& skills = at(*_instance_Data, "Skills");
    return skills.getType() == Value::Type::VECTOR ? skills.asValueVector() : ValueVector();
}

// PORT: -[PROBattleMonster getPassiveSkill]  @ 0x000edd34
std::string PROBattleMonster::getPassiveSkill()
{
    return objc::str(at(*_instance_Data, "PassiveSkill"));
}

// PORT: -[PROBattleMonster healHPBy:]  @ 0x000edd5c
void PROBattleMonster::healHPBy(int by0)
{
    if (auto* stats = statsOf(*_instance_Data))
        (*stats)["HP"] = Value(std::min(objc::intValue(at(*stats, "HP")) + by0, objc::intValue(at(*stats, "MAXHP"))));
}

// PORT: -[PROBattleMonster healStaminaBy:]  @ 0x000ede44
void PROBattleMonster::healStaminaBy(int by0)
{
    if (auto* stats = statsOf(*_instance_Data))
        (*stats)["EP"] = Value(std::min(objc::intValue(at(*stats, "EP")) + by0, objc::intValue(at(*stats, "MAXEP"))));
}

// PORT: -[PROBattleMonster reduceHPBy:]  @ 0x000edf2c
void PROBattleMonster::reduceHPBy(int by0)
{
    if (auto* stats = statsOf(*_instance_Data))
        (*stats)["HP"] = Value(std::max(objc::intValue(at(*stats, "HP")) - by0, 0));
}

// PORT: -[PROBattleMonster reduceStaminaBy:]  @ 0x000edfdc
void PROBattleMonster::reduceStaminaBy(int by0)
{
    if (auto* stats = statsOf(*_instance_Data))
        (*stats)["EP"] = Value(std::max(objc::intValue(at(*stats, "EP")) - by0, 0));
}

// PORT: -[PROBattleMonster removeStatusEffectNamed:]  @ 0x000ee094
void PROBattleMonster::removeStatusEffectNamed(const std::string& named0)
{
    if (auto* effects = effectsOf(*_instance_Data))
        effects->erase(std::remove_if(effects->begin(), effects->end(),
                                      [&](const Value& e) { return objc::str(at(asMap(e), "Name")) == named0; }),
                       effects->end());
}

// PORT: -[PROBattleMonster receiveStatusEffect:withDuration:]  @ 0x000ee2a4
void PROBattleMonster::receiveStatusEffectWithDuration(const std::string& effect, int duration)
{
    receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(effect, duration, true);
}

// PORT: -[PROBattleMonster receiveStatusEffect:withDuration:andIgnoreIfMultiplayer:]  @ 0x000ee2c8
void PROBattleMonster::receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(const std::string& effect0,
                                                                             int duration1,
                                                                             bool multiplayer2)
{
    if (multiplayer2)
    {
        auto* online = OnlineBattleManager::sharedManager();
        if (online->isMultiplayerBattle())
        {
            // Only the host applies effects; it tells the guest which side was hit.
            if (!online->scene() || !online->scene()->isMultiplayerHost())
                return;
            ValueMap message;
            message["Type"]     = Value("InflictStatusEffect");
            message["Target"]   = Value(lowercase(_direction) == "back" ? "Front" : "Back");
            message["Effect"]   = Value(effect0);
            message["Duration"] = Value(duration1);
            online->sendMessage(message);
        }
    }
    auto* effects = effectsOf(*_instance_Data);
    if (!effects)
        return;
    // One status at a time: everything except terrain changes and regeneration is dropped when a new
    // effect arrives, unless the monster already has that effect.
    std::vector<size_t> doomed;
    bool present = false;
    for (size_t i = 0; i < effects->size(); ++i)
    {
        ValueMap& e            = (*effects)[i].asValueMap();
        const std::string name = objc::str(at(e, "Name"));
        if (name == effect0)
        {
            if (objc::intValue(at(e, "Duration")) == 1)
                e["Duration"] = Value(duration1 + 1);
            present = true;
            break;
        }
        if (name != "TerrainUp" && name != "TerrainDown" && name != "RegenCode")
            doomed.push_back(i);
    }
    for (auto it = doomed.rbegin(); it != doomed.rend(); ++it)
        effects->erase(effects->begin() + static_cast<std::ptrdiff_t>(*it));
    if (!present)
    {
        ValueMap entry;
        entry["Name"]     = Value(effect0);
        entry["Duration"] = Value(duration1 + 1);
        effects->push_back(Value(entry));
    }
}

// PORT: -[PROBattleMonster hasStatusEffect:]  @ 0x000ee834
bool PROBattleMonster::hasStatusEffect(const std::string& effect0)
{
    auto* effects = effectsOf(*_instance_Data);
    if (!effects)
        return false;
    for (const Value& e : *effects)
        if (objc::str(at(asMap(e), "Name")) == effect0)
            return true;
    return false;
}

// PORT: -[PROBattleMonster hasStatusEffect:withMoreDurationThan:]  @ 0x000ee93c
bool PROBattleMonster::hasStatusEffectWithMoreDurationThan(const std::string& effect0, int than1)
{
    auto* effects = effectsOf(*_instance_Data);
    if (!effects)
        return false;
    for (const Value& e : *effects)
        if (objc::str(at(asMap(e), "Name")) == effect0 && than1 < objc::intValue(at(asMap(e), "Duration")))
            return true;
    return false;
}

// PORT: -[PROBattleMonster hasStatusEffect:withLessDurationThan:]  @ 0x000eea70
bool PROBattleMonster::hasStatusEffectWithLessDurationThan(const std::string& effect0, int than1)
{
    auto* effects = effectsOf(*_instance_Data);
    if (!effects)
        return false;
    for (const Value& e : *effects)
        if (objc::str(at(asMap(e), "Name")) == effect0 && objc::intValue(at(asMap(e), "Duration")) < than1)
            return true;
    return false;
}

// PORT: -[PROBattleMonster reduceStatusEffects]  @ 0x000eeba4
void PROBattleMonster::reduceStatusEffects()
{
    unschedule("reduceStatusEffects");
    auto* effects = effectsOf(*_instance_Data);
    if (!effects)
        return;
    // Every effect loses a turn; the ones that reach zero are removed.
    std::vector<size_t> expired;
    for (size_t i = 0; i < effects->size(); ++i)
    {
        ValueMap& e        = (*effects)[i].asValueMap();
        const int duration = objc::intValue(at(e, "Duration"));
        e["Duration"]      = Value(duration - 1);
        if (duration < 2)
            expired.push_back(i);
    }
    for (auto it = expired.rbegin(); it != expired.rend(); ++it)
        effects->erase(effects->begin() + static_cast<std::ptrdiff_t>(*it));
}

// PORT: -[PROBattleMonster clearStatusEffects]  @ 0x000eee9c
void PROBattleMonster::clearStatusEffects()
{
    if (auto* effects = effectsOf(*_instance_Data))
        effects->clear();
}

// PORT: -[PROBattleMonster participatedAgainstEnemyMicromonWithID:]  @ 0x000eeedc
void PROBattleMonster::participatedAgainstEnemyMicromonWithID(int id0)
{
    auto* stats = statsOf(*_instance_Data);
    if (!stats)
        return;
    auto it = stats->find("PARTICIPATED");
    if (it == stats->end() || it->second.getType() != Value::Type::VECTOR)
        return;
    ValueVector& list = it->second.asValueVector();
    if (!objc::containsObject(list, Value(id0)))
        list.push_back(Value(id0));
}

// PORT: -[PROBattleMonster killSprite:]  @ 0x000eef8c
void PROBattleMonster::killSprite(ax::Node* sprite0)
{
    if (sprite0)
        sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleMonster mirageAnimation]  @ 0x000eefa0
void PROBattleMonster::mirageAnimation()
{
    _sprite->runAction(
        Sequence::create(FadeTo::create(0.4f, 150), DelayTime::create(1.6f), FadeTo::create(0.4f, 255), nullptr));
    _sprite->runAction(Sequence::create(DelayTime::create(0.4f), MoveBy::create(0.2f, Vec2(-60, 0)),
                                        DelayTime::create(1.2f), MoveBy::create(0.2f, Vec2(60, 0)), nullptr));
    auto* ghost = spawnGhostSprite();
    ghost->runAction(Sequence::create(DelayTime::create(0.4f), MoveBy::create(0.2f, Vec2(60, 0)),
                                      DelayTime::create(1.2f), MoveBy::create(0.2f, Vec2(-60, 0)), nullptr));
}

// PORT: -[PROBattleMonster multiMirageAnimation]  @ 0x000ef3f4
void PROBattleMonster::multiMirageAnimation()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    _sprite->runAction(
        Sequence::create(FadeTo::create(0.4f, 150), DelayTime::create(1.6f), FadeTo::create(0.4f, 255), nullptr));
    _sprite->runAction(Sequence::create(DelayTime::create(0.4f), MoveBy::create(0.2f, Vec2(-60 * k, 0)),
                                        DelayTime::create(1.2f), MoveBy::create(0.2f, Vec2(60 * k, 0)), nullptr));
    // Three images: the real sprite slides left, one ghost slides right and the other stays in the middle.
    auto* right = spawnGhostSprite();
    right->runAction(Sequence::create(DelayTime::create(0.4f), MoveBy::create(0.2f, Vec2(60 * k, 0)),
                                      DelayTime::create(1.2f), MoveBy::create(0.2f, Vec2(-60 * k, 0)), nullptr));
    spawnGhostSprite();
}

// PORT: -[PROBattleMonster earthquakeAnimation]  @ 0x000efa70
void PROBattleMonster::earthquakeAnimation()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* shake   = Repeat::create(Sequence::create(MoveBy::create(0.02f, Vec2(20.0f * k, 0)),
                                                    MoveBy::create(0.02f, Vec2(-20.0f * k, 0)), nullptr),
                                 _usingIPad ? 10 : 22);
    _sprite->runAction(Sequence::create(shake, CallFunc::create([this] { reposition(); }), nullptr));
}

// PORT: -[PROBattleMonster burnAnimation]  @ 0x000efbb4
void PROBattleMonster::burnAnimation()
{
    _sprite->runAction(Sequence::create(TintTo::create(0.3f, 255, 100, 100), DelayTime::create(0.15f),
                                        TintTo::create(0.15f, 255, 255, 255), TintTo::create(0.25f, 255, 40, 40),
                                        DelayTime::create(0.2f), TintTo::create(0.35f, 255, 255, 255), nullptr));
}

// PORT: -[PROBattleMonster systemName]  @ 0x000efcd8
std::string PROBattleMonster::systemName()
{
    return objc::str(at(*_instance_Data, "Name"));
}

// PORT: -[PROBattleMonster toggleTurnRing:]  @ 0x000efd00
void PROBattleMonster::toggleTurnRing(bool ring0)
{
    auto removeRings = [this] {
        for (int i = 0; i < 10 && getChildByTag(0x19); ++i)
            removeChildByTag(0x19, true);
    };
    if (!ring0)
    {
        unschedule("spawnTurnRing");
        removeRings();
        return;
    }
    removeRings();
    schedule([this](float) { spawnTurnRing(); }, 0.8f, "spawnTurnRing");
    auto* arrow = Sprite::create("TurnArrow.png");
    Vec2 pos    = Vec2::ZERO;
    if (_sprite)
        pos = _sprite->getPosition() + Vec2(0, _sprite->getTextureRect().size.height * 0.5f + 25.0f);
    pos += ringPositionModifier();
    arrow->setPosition(pos);
    arrow->setTag(0x19);
    addChild(arrow, 100);
    arrow->setVisible(false);
    const float scale = lowercase(_direction) == "front" ? 0.6f : 0.8f;
    arrow->setScale(scale);
    arrow->runAction(RepeatForever::create(
        Sequence::create(ScaleTo::create(0.7f, -scale, scale), ScaleTo::create(0.7f, scale, scale), nullptr)));
}

// PORT: -[PROBattleMonster spawnTurnRing]  @ 0x000f012c
void PROBattleMonster::spawnTurnRing()
{
    auto* ring = Sprite::create(isBack() ? "TurnRingBack.png" : "TurnRingFront.png");
    Vec2 pos   = Vec2::ZERO;
    if (_sprite)
        pos = _sprite->getPosition() - Vec2(0, _sprite->getTextureRect().size.height * 0.5f) + Vec2(0, 15.0f);
    pos += ringPositionModifier();
    ring->setPosition(pos);
    ring->setTag(0x19);
    addChild(ring, -1);
    ring->runAction(
        Sequence::create(FadeOut::create(1.2f), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    ring->setScale(0.45f);
    ring->runAction(ScaleTo::create(1.2f, 1.45f));
}

// PORT: -[PROBattleMonster isBack]  @ 0x000f0470
bool PROBattleMonster::isBack()
{
    return lowercase(_direction) == "back";
}

// PORT: -[PROBattleMonster isFront]  @ 0x000f04b8
bool PROBattleMonster::isFront()
{
    return !isBack();
}

// PORT: -[PROBattleMonster reposition]  @ 0x000f04d4
void PROBattleMonster::reposition()
{
    if (_sprite)
        _sprite->setPosition(battlePosition());
}

// PORT: -[PROBattleMonster getDirection]  @ 0x000f0524
std::string PROBattleMonster::getDirection()
{
    return _direction;
}

}  // namespace mm
