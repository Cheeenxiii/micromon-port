#include "game/Game.h"

#include "core/Input.h"
#include "game/DialogManager.h"
#include "core/Audio.h"
#include "game/Event.h"
#include "game/FogScreen.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"
#include "ui/VirtualJoystick.h"

#include <cmath>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;
}  // namespace

using namespace ax;

// Game methods: Ambient (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
// File-level statics of Game.m (_gaviotas, _magmaSparks, _maxMagmaSparks).
int g_gaviotas       = 0;
int g_magmaSparks    = 0;
int g_maxMagmaSparks = 0;
}  // namespace

// PORT: -[Game checkForCostas]  @ 0x00097118
void Game::checkForCostas()
{
    // Empty in the original.
}

// PORT: -[Game fixOla:]  @ 0x00097120
void Game::fixOla(ax::Object* ola0)
{
    auto* ola = dynamic_cast<Node*>(ola0);
    if (!ola)
        return;
    ola->stopAllActions();
    const uint32_t a  = randomUniform(8);  // arc4random() & 7
    const uint32_t b  = randomUniform(10);
    const float delay = static_cast<float>(a * 0.2 + 0.75 + b * 0.12);
    ola->runAction(Sequence::create(DelayTime::create(delay), MoveBy::create(1.1f, Vec2(0.0f, 65.0f)), nullptr));
    ola->runAction(Sequence::create(DelayTime::create(delay), FadeIn::create(1.1f),
                                    CallFuncN::create([this](Node* n) { fixOla(n); }), nullptr));
}

// PORT: -[Game checkForCustoms]  @ 0x0009f39c
void Game::checkForCustoms()
{
    // The original compares mapName with "aera_seccion_2" / "aera_seccion_3" and discards the results.
}

// PORT: -[Game checkForWind]  @ 0x0009f7c8
void Game::checkForWind()
{
    auto* gd          = GameData::sharedData();
    const Value& wind = at(asMap(at(gd->mapPropertyData(), _mapName)), "Wind");
    if (wind.isNull())
        return;
    const std::string w = wind.asString();
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile(nsformat("%@.plist", w));
    Vector<SpriteFrame*> frames;
    if (w == "WindA")
        for (int i = 1; i <= 7; ++i)
            frames.pushBack(SpriteFrameCache::getInstance()->getSpriteFrameByName(nsformat("%@%d.png", w, i)));
    auto* sprite = spriteWithFrameName(nsformat("%@1.png", w));
    if (!sprite)
        return;
    sprite->setPosition(Vec2(240.0f, 160.0f));
    const float delay = static_cast<float>(randomUniform(7) * 0.13 + 1.1);
    Vector<FiniteTimeAction*> seq;
    seq.pushBack(FadeTo::create(0.01f, 255));
    // An empty animation (any wind other than WindA) is skipped: Animate asserts on it.
    if (!frames.empty())
        seq.pushBack(Animate::create(Animation::createWithSpriteFrames(frames, 0.1f)));
    seq.pushBack(FadeTo::create(0.01f, 0));
    seq.pushBack(DelayTime::create(delay));
    seq.pushBack(CallFuncN::create([this](Node* n) { relocateWind(n); }));
    sprite->runAction(RepeatForever::create(Sequence::create(seq)));
    addChild(sprite, 100);
}

// PORT: -[Game relocateWind:]  @ 0x0009fba0
void Game::relocateWind(ax::Object* wind0)
{
    if (auto* n = dynamic_cast<Node*>(wind0))
        n->setPosition(
            Vec2(240.0f, static_cast<float>(randomUniform(static_cast<uint32_t>(winSize().height * 0.5f)) + 50)));
}

// PORT: -[Game checkForIcebergs]  @ 0x000a0420
void Game::checkForIcebergs()
{
    auto* group = _map->map()->getObjectGroup("ICEBERGS");
    if (!group)
        return;
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Icebergs.plist");
    _icebergBatch = SpriteBatchNode::create("Icebergs.png");
    _icebergBatch->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_icebergBatch, -5);
    const float d = _usingIPad ? 8.0f : 4.0f;
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        auto* frame   = SpriteFrameCache::getInstance()->getSpriteFrameByName(at(o, "_file").asString());
        if (!frame)
            continue;
        auto* berg = Sprite::createWithTexture(_icebergBatch->getTexture(), frame->getRect());
        // Same placement as the water glows: 64 px tile pixels to points plus half a tile, doubled on iPad
        // only. Axmol gives object coordinates in points.
        const float x = at(o, "x").asFloat() * AX_CONTENT_SCALE_FACTOR();
        const float y = at(o, "y").asFloat() * AX_CONTENT_SCALE_FACTOR();
        const float s = _usingIPad ? 2.0f : 1.0f;
        berg->setPosition(Vec2((x * 0.015625f * 32.0f + 16.0f) * s, (y * 0.015625f * 32.0f + 16.0f) * s));
        _icebergBatch->addChild(berg, 0);
        const double r1 = randomUniform(5), r2 = randomUniform(5), r3 = randomUniform(5);
        berg->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(1.5f, Vec2(0.0f, -d)), MoveBy::create(1.1f, Vec2(0.0f, d)),
                             DelayTime::create(static_cast<float>(r1 * 0.03 + 0.2 + r2 * 0.03 + r3 * 0.05)), nullptr)));
    }
}

// PORT: -[Game checkForSeagulls]  @ 0x000a0918
void Game::checkForSeagulls()
{
    auto* gd = GameData::sharedData();
    if (at(asMap(at(gd->mapPropertyData(), _mapName)), "Seagulls").asString() != "YES")
        return;
    g_gaviotas = 0;
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Seagulls.plist");
    _seagullBatch = SpriteBatchNode::create("Seagulls.png");
    _seagullBatch->setPosition(Vec2::ZERO);
    _map->map()->addChild(_seagullBatch, 1000000);
    schedule([this](float) { spawnSeagull(); }, static_cast<float>(randomUniform(8) * 0.2 + 1.1), "spawnSeagull");
}

// PORT: -[Game spawnSeagull]  @ 0x000a0b18
void Game::spawnSeagull()
{
    if (g_gaviotas >= 4 || _movingToMap)
        return;
    ++g_gaviotas;
    const uint32_t side = randomUniform(2);
    const Vec2 pp       = _player ? _player->getPosition() : Vec2::ZERO;
    const uint32_t raw  = randomUniform(_usingIPad ? 0x208 : 0x104);
    unschedule("spawnSeagull");
    const double a = randomUniform(8), b = randomUniform(10);
    schedule([this](float) { spawnSeagull(); }, static_cast<float>(a * 0.2 + 4.0 + b * 0.25), "spawnSeagull");
    const float k    = _usingIPad ? 2.0f : 1.0f;
    const float y    = pp.y - 160.0f * k + 35.0f * k + static_cast<float>(raw);
    auto* gull       = spriteWithFrameName("Gaviota1.png");
    const float half = winSize().width * 0.5f;
    const float m    = _usingIPad ? 80.0f : 40.0f;
    if (side == 1)
    {
        gull->setPosition(Vec2(pp.x + half + m, y));
        gull->runAction(Sequence::create(MoveBy::create(5.0f, Vec2(_usingIPad ? -2000.0f : -1000.0f, 0.0f)),
                                         CallFuncN::create([this](Node* n) { killSeagull(n); }), nullptr));
        gull->setFlippedX(true);
    }
    else if (side == 0)
    {
        gull->setPosition(Vec2(pp.x - half - m, y));
        gull->runAction(Sequence::create(MoveBy::create(5.0f, Vec2(_usingIPad ? 2000.0f : 1000.0f, 0.0f)),
                                         CallFuncN::create([this](Node* n) { killSeagull(n); }), nullptr));
    }
    _seagullBatch->addChild(gull, 0);
}

// PORT: -[Game checkForMagmaSparks]  @ 0x000a151c
void Game::checkForMagmaSparks()
{
    auto* gd = GameData::sharedData();
    if (at(asMap(at(gd->mapPropertyData(), _mapName)), "MagmaSparks").isNull())
        return;
    g_magmaSparks = 0;
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("MagmaSparks.plist");
    _magmaSparksBatch = SpriteBatchNode::create("MagmaSparks.png");
    _magmaSparksBatch->setPosition(Vec2::ZERO);
    addChild(_magmaSparksBatch, 100);
    g_maxMagmaSparks = at(asMap(at(gd->mapPropertyData(), _mapName)), "MagmaSparks").asInt();
    for (int i = 0; i < g_maxMagmaSparks; ++i)
        spawnMagmaSparkAtRandom(true);
}

// PORT: -[Game spawnMagmaSparkAtRandom:]  @ 0x000a16c0
void Game::spawnMagmaSparkAtRandom(bool random0)
{
    if (_movingToMap || g_magmaSparks >= g_maxMagmaSparks)
        return;
    ++g_magmaSparks;
    auto* spark = spriteWithFrameName(nsformat("MagmaSpark%d.png", static_cast<int>(randomUniform(3)) + 1));
    float x, y;
    if (random0)
    {
        const Size ws = winSize();
        x = -30.0f - ws.width * 0.5f + static_cast<float>(randomUniform(static_cast<uint32_t>(ws.width) + 60));
        y = static_cast<float>(randomUniform(0xfa));
    }
    else
    {
        y = -10.0f;
        x = static_cast<float>(static_cast<int>(randomUniform(0x230)) - 0x15e);
    }
    spark->setPosition(Vec2(x, y));
    _magmaSparksBatch->addChild(spark, 0);
    double dur;
    if (random0)
        dur = randomUniform(10) * 0.3 + 0.65;
    else
    {
        const double a = randomUniform(5), b = randomUniform(5), c = randomUniform(5), d = randomUniform(10);
        dur = a * 0.05 + 2.0 + b * 0.07 + c * 0.04 + d * 0.1;
    }
    const float t = static_cast<float>(dur);
    spark->runAction(MoveBy::create(t, Vec2(520.0f, 610.0f)));
    spark->runAction(
        Sequence::create(FadeOut::create(t), CallFuncN::create([this](Node* n) { killMagmaSpark(n); }), nullptr));
    spark->setScale(0.9f);
}

// PORT: -[Game killMagmaSpark:]  @ 0x000a1ad0
void Game::killMagmaSpark(ax::Object* spark0)
{
    if (auto* n = dynamic_cast<Node*>(spark0))
        _magmaSparksBatch->removeChild(n, true);
    --g_magmaSparks;
    spawnMagmaSparkAtRandom(false);
}

// PORT: -[Game killSeagull:]  @ 0x000a1b20
void Game::killSeagull(ax::Object* seagull0)
{
    --g_gaviotas;
    if (auto* n = dynamic_cast<Node*>(seagull0))
        _seagullBatch->removeChild(n, true);
}

// PORT: -[Game accelerometer:didAccelerate:]  @ 0x000a5b24
void Game::accelerometerDidAccelerate(ax::Object* accelerometer0, ax::Object* accelerate1)
{
    // Empty in the original.
}

// PORT: -[Game changeWindDirection]  @ 0x000a5b30
void Game::changeWindDirection()
{
    // Empty in the original.
}

// PORT: -[Game reduceSandstorm]  @ 0x000ac1d4
void Game::reduceSandstorm()
{
    if (_fogScreen)
        _fogScreen->reduceFog();
}

// PORT: -[Game startEmergencyRedLight]  @ 0x000ac1fc
void Game::startEmergencyRedLight()
{
    schedule([this](float) { doRedFlash(); }, 2.5f, "doRedFlash");
}

// PORT: -[Game stopEmergencyRedLight]  @ 0x000ac220
void Game::stopEmergencyRedLight()
{
    unschedule("doRedFlash");
}

}  // namespace mm
