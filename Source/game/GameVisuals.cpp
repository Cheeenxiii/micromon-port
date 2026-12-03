#include "game/Game.h"

#include "core/Audio.h"
#include "core/Input.h"
#include "game/Event.h"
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
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;
}  // namespace

#include "game/All.h"

using namespace ax;

// Game methods: Visuals (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
// Port: the original keeps several object arrays (waterGlows, foams, aeraClouds)
// in NSMutableArray ivars. Game.h types them as ValueVector, which cannot hold
// nodes, so they live here, attached to the Game node (released with it).
class VisualState : public ax::Object
{
public:
    ax::Vector<WaterGlow*> waterGlows;
    ax::Vector<Foam*> foams;
    bool foamsExist = false;  // self->foams is nil until the "FOAM" group is found
    ax::Vector<ax::Node*> aeraClouds;
};

VisualState& visualState(ax::Node* game)
{
    auto* st = dynamic_cast<VisualState*>(game->getUserObject());
    if (!st)
    {
        st = new VisualState();
        game->setUserObject(st);
        st->release();
    }
    return *st;
}

// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (6 = RGBA4444, 1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    switch (n)
    {
    case 1:
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
        break;
    case 6:
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
        break;
    case 7:
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
        break;
    default:
        break;
    }
}

// Shared body of -[Game perfectCamera] and -[Game perfectCameraForIpad]: the two
// methods are identical except for the tile size they multiply the map size by
// (32 on iPhone, 64 on iPad); the port passes OMap::tileSizeInPoints for both.
void applyPerfectCamera(OMap* mapNode, Player* player, const Vec2& cameraOffset, const Size& tile)
{
    const Size ws    = winSize();
    const int winW   = static_cast<int>(ws.width);
    const int winH   = static_cast<int>(ws.height);
    const float fw   = static_cast<float>(winW);
    const float fh   = static_cast<float>(winH);
    const Vec2 pp    = player ? player->getPosition() : Vec2::ZERO;
    const float px   = pp.x + cameraOffset.x;
    const float py   = pp.y + cameraOffset.y;
    auto* tmx        = mapNode->map();
    const Size ms    = tmx ? tmx->getMapSize() : Size::ZERO;
    const float mapW = ms.width * tile.width;
    const float mapH = ms.height * tile.height;
    float dx         = 0.0f;
    float dy         = 0.0f;

    // ---- horizontal ----
    if (mapW <= fw)
    {
        // Map narrower than the screen: centre it, keep y.
        mapNode->setPosition(Vec2((fw - mapW) * 0.5f, mapNode->getPosition().y));
    }
    else
    {
        const float half = static_cast<float>(winW / 2);
        const float mapX = mapNode->getPosition().x;
        if (px + mapX > half)
        {
            // Player right of centre: scroll left, stop when the right edge reaches the screen edge.
            const float over = (px + mapX) - half;
            const float rest = (mapX + mapW) - over;
            dx               = fw <= rest ? -over : fw - rest - over;
        }
        if (px + mapNode->getPosition().x < half)
        {
            // Player left of centre: scroll right, stop when the left edge reaches 0.
            dx = half - (px + mapNode->getPosition().x);
            if (0.0f <= dx + mapNode->getPosition().x)
            {
                // QUIRK kept: when the map x is already >= 0 the original leaves dx as is.
                const float mx = mapNode->getPosition().x;
                if (!(0.0f <= mx))
                    dx = static_cast<float>(std::abs(static_cast<int>(mx)));
            }
        }
    }

    // ---- vertical ----
    if (mapH <= fh)
    {
        mapNode->setPosition(Vec2(mapNode->getPosition().x, (fh - mapH) * 0.5f));
    }
    else
    {
        const float half = static_cast<float>(winH / 2);
        const float mapY = mapNode->getPosition().y;
        if (py + mapY > half)
        {
            const float over = (py + mapY) - half;
            const float rest = (mapY + mapH) - over;
            dy               = fh <= rest ? -over : fh - rest - over;
        }
        if (py + mapNode->getPosition().y < half)
        {
            dy = half - (py + mapNode->getPosition().y);
            if (0.0f <= dy + mapNode->getPosition().y)
            {
                const float my = mapNode->getPosition().y;
                if (!(0.0f <= my))
                    dy = static_cast<float>(std::abs(static_cast<int>(my)));
            }
        }
    }

    const Vec2 mp = mapNode->getPosition();
    mapNode->setPosition(Vec2(dx + mp.x, dy + mp.y));
}
}  // namespace

// PORT: -[Game spawnSmokeAt:]  @ 0x0006b7f8
void Game::spawnSmokeAt(const ax::Vec2& at0)
{
    Audio::shared().playEffect("Wind2.wav");
    auto* sprite = Sprite::create("SmokeSprite.png");
    sprite->setPosition(at0);
    _interactiveLayer->addChild(sprite, 1000);
    sprite->setScale(0.05f);
    sprite->runAction(ScaleTo::create(1.0f, 1.8f));
    sprite->setOpacity(255);
    sprite->runAction(Sequence::create(FadeOut::create(1.0f), CallFuncN::create([this](Node* n) { killSprite(n); }),
                                       nullptr));
}

// PORT: -[Game spawnGreenParticlesAt:]  @ 0x0006c368
void Game::spawnGreenParticlesAt(const ax::Vec2& at0)
{
    for (int i = 0; i < 20; ++i)
    {
        auto* p        = Sprite::create("GreenParticle.png");
        const int m    = _usingIPad ? 2 : 1;
        const float dx = _usingIPad ? 50.0f : 25.0f;  // DAT_0006c694 / UNK_0006c690
        const uint32_t rx = randomUniform(m * 50);
        const uint32_t ry = randomUniform(_usingIPad ? 110 : 55);
        p->setPosition(Vec2((at0.x - dx) + static_cast<float>(rx), (at0.y - static_cast<float>(m * 15)) + static_cast<float>(ry)));
        _interactiveLayer->addChild(p, 0);
        p->setOpacity(static_cast<uint8_t>(randomUniform(56) + 200));  // (r % 56) - 56 as a GLubyte
        const int base = _usingIPad ? 120 : 60;
        p->runAction(MoveBy::create(1.5f, Vec2(0, static_cast<float>(randomUniform(base) + base))));
        p->runAction(Sequence::create(FadeOut::create(static_cast<float>(randomUniform(10) * 0.05 + 0.9)),
                                      CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
        p->setScale(static_cast<float>(randomUniform(6) * 0.1 + 0.5));
    }
}

// PORT: -[Game spawnTopGreenParticlesAt:]  @ 0x0006c698
void Game::spawnTopGreenParticlesAt(const ax::Vec2& at0)
{
    // Same as spawnGreenParticlesAt: but added at z 0x32.
    for (int i = 0; i < 20; ++i)
    {
        auto* p        = Sprite::create("GreenParticle.png");
        const int m    = _usingIPad ? 2 : 1;
        const float dx = _usingIPad ? 50.0f : 25.0f;  // DAT_0006c9bc / UNK_0006c9b8
        const uint32_t rx = randomUniform(m * 50);
        const uint32_t ry = randomUniform(_usingIPad ? 110 : 55);
        p->setPosition(Vec2((at0.x - dx) + static_cast<float>(rx), (at0.y - static_cast<float>(m * 15)) + static_cast<float>(ry)));
        _interactiveLayer->addChild(p, 0x32);
        p->setOpacity(static_cast<uint8_t>(randomUniform(56) + 200));
        const int base = _usingIPad ? 120 : 60;
        p->runAction(MoveBy::create(1.5f, Vec2(0, static_cast<float>(randomUniform(base) + base))));
        p->runAction(Sequence::create(FadeOut::create(static_cast<float>(randomUniform(10) * 0.05 + 0.9)),
                                      CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
        p->setScale(static_cast<float>(randomUniform(6) * 0.1 + 0.5));
    }
}

// PORT: -[Game loadWaterGlows]  @ 0x00071230
void Game::loadWaterGlows()
{
    auto& st = visualState(this);
    st.waterGlows.clear();
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("WaterGlows.plist");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _waterGlowBatchNode = SpriteBatchNode::create("WaterGlows.png", 200);
    if (auto* group = _map->map()->getObjectGroup("WATERGLOWS"))
    {
        const float s = _usingIPad ? 2.0f : 1.0f;
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            auto* glow       = mm::create<WaterGlow>();
            const float x    = at(data, "x").asFloat();
            const float y    = at(data, "y").asFloat();
            glow->setPosition(Vec2((x * 0.015625f * 32.0f + 16.0f) * s, (y * 0.015625f * 32.0f + 16.0f) * s));
            addChild(glow);
            st.waterGlows.pushBack(glow);
            glow->loadInitialGlows();
        }
    }
    _interactiveLayer->addChild(_waterGlowBatchNode, -2);
}

// PORT: -[Game createParticles]  @ 0x0008a808
void Game::createParticles()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _particles.clear();
    auto* tmx      = _map->map();
    const float s  = _usingIPad ? 2.0f : 1.0f;
    const int m16  = (_usingIPad ? 2 : 1) << 4;

    // Builds a ParticleObject from an object of the PARTICLES / PARTICLESBOTTOM group.
    auto build = [&](const ValueMap& data) -> ParticleObject*
    {
        int tag = 0;
        if (data.count("_tag"))
            tag = at(data, "_tag").asInt();
        auto* p = mm::create<ParticleObject>([&](ParticleObject* o) { return o->initWithFile(at(data, "_file").asString()); });
        p->setTag(tag);
        const float x = at(data, "x").asFloat();
        const float y = at(data, "y").asFloat();
        p->setPosition(Vec2(static_cast<float>((static_cast<double>(x) * 0.015625 * s)) * 32.0f + static_cast<float>(m16),
                            static_cast<float>((static_cast<double>(y) * 0.015625 * s)) * 32.0f + static_cast<float>(m16)));
        return p;
    };
    // The "_dependsOn" test: no key, or an event whose "_actions" matches it (case-insensitive).
    auto allowed = [&](const ValueMap& data) -> bool
    {
        if (!data.count("_dependsOn"))
            return true;
        const std::string dep = lowercase(at(data, "_dependsOn").asString());
        for (auto* ev : _eventNodes)
        {
            if (lowercase(at(ev->eventData(), "_actions").asString()) == dep)
                return true;
        }
        return false;
    };

    if (auto* group = tmx->getObjectGroup("PARTICLES"))
    {
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            if (!allowed(data))
                continue;
            auto* p = build(data);
            tmx->addChild(p, 999);
            _particles.pushBack(p);
        }
    }
    if (auto* group = tmx->getObjectGroup("PARTICLESBOTTOM"))
    {
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            if (!allowed(data))
                continue;
            auto* p = build(data);
            _interactiveLayer->addChild(p, -2);
            if (data.count("_visible"))
                p->setVisible(isYes(at(data, "_visible")));
            _particles.pushBack(p);
        }
    }
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[Game updateParticles]  @ 0x0008b118
void Game::updateParticles()
{
    if (_dayTransitionActive || _questSceneActive || _shopSceneActive)
        return;
    for (auto* node : _particles)
    {
        auto* p        = static_cast<ParticleObject*>(node);
        const Vec2 mp  = _map->getPosition();
        const Vec2 pp  = p->getPosition();
        const Size ws  = winSize();
        const bool far = (mp.x + pp.x < (_usingIPad ? -120.0f : -60.0f)) ||
                         (ws.width + (_usingIPad ? 240.0f : 120.0f) < mp.x + pp.x) ||
                         (mp.y + pp.y < (_usingIPad ? -160.0f : -80.0f)) ||
                         (ws.height + (_usingIPad ? 320.0f : 160.0f) < mp.y + pp.y);
        if (far)
            p->disable();
        else
            p->enable();
    }
}

// PORT: -[Game perfectCamera]  @ 0x0008b4dc
void Game::perfectCamera()
{
    if (_movingToMap || _cameraLocked || _dayTransitionActive || _questSceneActive || _shopSceneActive ||
        _screenShaking)
        return;
    if (_player && _player->getActionByTag(2000))
        return;
    if (GameData::sharedData()->ipad())
    {
        perfectCameraForIpad();
        return;
    }
    applyPerfectCamera(_map, _player, _cameraOffset, OMap::tileSizeInPoints(_map->map()));
}

// PORT: -[Game perfectCameraForIpad]  @ 0x0008c0ac
void Game::perfectCameraForIpad()
{
    // Same as perfectCamera without the early-outs; the original multiplies the map
    // size by 64 (tiles of the iPad maps), the port uses the tile size in points.
    applyPerfectCamera(_map, _player, _cameraOffset, OMap::tileSizeInPoints(_map->map()));
}

// PORT: -[Game updateCamera]  @ 0x000977ec
void Game::updateCamera()
{
    if (_dayTransitionActive || _questSceneActive)
        return;
    const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    if (_savedPlayerPosition.x == pp.x && _savedPlayerPosition.y == pp.y)
        return;
    setViewpointCenter(pp);
    _savedPlayerPosition = _player ? _player->getPosition() : Vec2::ZERO;
}

// PORT: -[Game spawnCanisterParticleForIndex:]  @ 0x0009b5f0
void Game::spawnCanisterParticleForIndex(int index0)
{
    if (_particleSprite)
    {
        _particleSprite->removeFromParentAndCleanup(true);
        _particleSprite = nullptr;
    }
    _particleSprite = Node::create();
    const Vec2 mp   = _map->getPosition();
    const Vec2 pp   = _player ? _player->getPosition() : Vec2::ZERO;
    _particleSprite->setPosition(Vec2(mp.x + pp.x + 0.0f, mp.y + pp.y + (_usingIPad ? 36.0f : 18.0f)));
    addChild(_particleSprite, 100);
    auto* sprite = Sprite::create(nsformat("CanisterParticle%d.png", index0));
    sprite->setOpacity(0);
    sprite->runAction(FadeIn::create(0.3f));
    const float jumpY      = _usingIPad ? 80.0f : 40.0f;
    const float jumpHeight = _usingIPad ? 100.0f : 50.0f;  // DAT_0009ba70 / DAT_0009ba6c
    sprite->runAction(Sequence::create(JumpBy::create(0.3f, Vec2(0, jumpY), jumpHeight, 1), DelayTime::create(0.03f),
                                       EaseOut::create(MoveBy::create(0.2f, Vec2(33.0f, 0)), 2.0f),
                                       CallFunc::create([this] { killParticleSprite(); }), nullptr));
    sprite->runAction(Sequence::create(DelayTime::create(0.33f), ScaleTo::create(0.4f, 0.35f), nullptr));
    sprite->runAction(Sequence::create(DelayTime::create(0.43f), FadeOut::create(0.3f), nullptr));
    Audio::shared().playEffect("ScreenTap.wav");
    _particleSprite->addChild(sprite, 0);
}

// PORT: -[Game killParticleSprite]  @ 0x0009ba74
void Game::killParticleSprite()
{
    if (!_particleSprite)
        return;
    _particleSprite->removeFromParentAndCleanup(true);
    _particleSprite = nullptr;
}

// PORT: -[Game checkForSkyLighting]  @ 0x0009e46c
void Game::checkForSkyLighting()
{
    const auto& props = asMap(at(GameData::sharedData()->mapPropertyData(), _mapName));
    const Value& file = at(props, "SkyLighting");
    if (file.isNull())
        return;
    auto* sprite = Sprite::create(file.asString());
    sprite->setPosition(Vec2(240.0f, 160.0f));
    addChild(sprite, 1000000);
    sprite->setBlendFunc(BlendFunc{backend::BlendFactor::SRC_ALPHA, backend::BlendFactor::ONE});  // {GL_SRC_ALPHA, GL_ONE}
    sprite->runAction(RepeatForever::create(Sequence::create(FadeTo::create(2.1f, 110), DelayTime::create(0.4f),
                                                             FadeTo::create(1.4f, 255), DelayTime::create(0.55f),
                                                             nullptr)));
}

// PORT: -[Game checkForFoam]  @ 0x0009e678
void Game::checkForFoam()
{
    auto& st      = visualState(this);
    auto* tmx     = _map->map();
    auto* gd      = GameData::sharedData();
    const float s = _usingIPad ? 2.0f : 1.0f;
    const float o = _usingIPad ? 32.0f : 16.0f;  // DAT_0009edfc / DAT_0009edf8
    auto place = [&](Foam* foam, const ValueMap& data)
    {
        const float x = at(data, "x").asFloat();
        const float y = at(data, "y").asFloat();
        foam->setPosition(Vec2(static_cast<float>(static_cast<double>(x) * 0.015625 * s) * 32.0f + o,
                               static_cast<float>(static_cast<double>(y) * 0.015625 * s) * 32.0f + o));
    };

    if (auto* group = tmx->getObjectGroup("FOAM"))
    {
        st.foams.clear();
        st.foamsExist = true;
        if (gd->lowQualityMode())
            setAlphaFormat(6);
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Espumas.plist");
        if (gd->lowQualityMode())
            setAlphaFormat(7);
        _foamBatch = SpriteBatchNode::create("Espumas.png");
        _foamBatch->setPosition(Vec2::ZERO);
        _interactiveLayer->addChild(_foamBatch, -5);
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            auto* foam = mm::create<Foam>([&](Foam* f) { return f->initWithName(at(data, "_file").asString()); });
            place(foam, data);
            addChild(foam, -5);
            st.foams.pushBack(foam);
        }
        if (!isScheduled("updateFoam"))
            schedule([this](float) { updateFoam(); }, 0.5f, "updateFoam");
    }
    if (auto* group = tmx->getObjectGroup("FOAMTOP"))
    {
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Espumas.plist");
        _foamBatchTOP = SpriteBatchNode::create("Espumas.png");
        _foamBatchTOP->setPosition(Vec2::ZERO);
        tmx->addChild(_foamBatchTOP, 0x3e9);
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            auto* foam = mm::create<Foam>([&](Foam* f) { return f->initWithName(at(data, "_file").asString()); });
            place(foam, data);
            foam->setTop(true);
            addChild(foam, 0);
            // QUIRK kept: self->foams is nil when there is no "FOAM" group, so these are not tracked.
            if (st.foamsExist)
                st.foams.pushBack(foam);
        }
        if (!isScheduled("updateFoam"))
            schedule([this](float) { updateFoam(); }, 0.5f, "updateFoam");
    }
}

// PORT: -[Game updateFoam]  @ 0x0009ee00
void Game::updateFoam()
{
    auto& st = visualState(this);
    for (auto* foam : st.foams)
    {
        if (isPointInsideScreen(foam->getPosition()))
            foam->appear();
        else
            foam->disappear();
    }
}

// PORT: -[Game checkForClouds]  @ 0x0009f128
void Game::checkForClouds()
{
    _cloudEngine = nullptr;
    auto* tmx    = _map->map();
    if (auto* group = tmx->getObjectGroup("CLOUDS"))
    {
        const Size ms   = tmx->getMapSize();
        const Size tile = OMap::tileSizeInPoints(tmx);
        const Size size(ms.width * tile.width * 0.5f, ms.height * tile.height * 0.5f);
        _cloudEngine = mm::create<CloudEngine>([&](CloudEngine* c) { return c->initWithMapSizeWithObjectGroup(size, group); });
        _cloudEngine->setPosition(Vec2::ZERO);
        tmx->addChild(_cloudEngine, 0x3eb);
    }
}

// PORT: -[Game updateCloudsFromPlayerPosition]  @ 0x0009f330
void Game::updateCloudsFromPlayerPosition()
{
    if (_movingToMap)
        return;
    if (_cloudEngine)
        _cloudEngine->updateFromPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
}

// PORT: -[Game updateSkyParticles]  @ 0x0009f3e4
void Game::updateSkyParticles()
{
    if (_movingToMap)
        return;
    // NOTE: in the original skyEmitter is never assigned (checkForSkyEmitter does not store it),
    // so this is a no-op there.
    if (_skyEmitter)
    {
        const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
        _skyEmitter->setPosition(Vec2(pp.x, pp.y + 160.0f));
    }
}

// PORT: -[Game spawnAeraCloudAt:]  @ 0x0009f48c
void Game::spawnAeraCloudAt(const ax::Vec2& at0)
{
    // Empty in the original.
}

// PORT: -[Game updateAeraClouds]  @ 0x0009f490
void Game::updateAeraClouds()
{
    if (_movingToMap)
        return;
    auto& st        = visualState(this);
    auto* tmx       = _map->map();
    for (auto* cloud : st.aeraClouds)
    {
        const Vec2 cp = cloud->getPosition();
        cloud->setPosition(Vec2(static_cast<float>(static_cast<double>(cp.x) + 0.3), cp.y));
        const Vec2 np = cloud->getPosition();
        const Size cs = cloud->getContentSize();
        const float right = np.x + cs.width * 0.5f;
        const Size ms     = tmx->getMapSize();
        const Size tile   = OMap::tileSizeInPoints(tmx);
        if (ms.width * tile.width < right)
            cloud->setPosition(Vec2(-220.0f, 55.0f));
        // (the original also computes ccpDistance(player, cloud) and discards it)
    }
}

// PORT: -[Game killAeraCloud:]  @ 0x0009f738
void Game::killAeraCloud(ax::Object* cloud0)
{
    _map->map()->removeChild(static_cast<Node*>(cloud0), true);
    if (_mapName == "aera_seccion_2")
        spawnAeraCloudAt(Vec2(-220.0f, 55.0f));
}

// PORT: -[Game updateTilesFromPlayerPosition]  @ 0x0009fc24
void Game::updateTilesFromPlayerPosition()
{
    if (_usingJoystick)
        _map->updateTilesFromPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
}

// PORT: -[Game checkForLavaGlow]  @ 0x000a0fa0
void Game::checkForLavaGlow()
{
    auto* group = _map->map()->getObjectGroup("LAVAGLOW");
    if (!group)
        return;
    for (const auto& obj : group->getObjects())
    {
        const auto& data = obj.asValueMap();
        auto* batch      = SpriteBatchNode::create(at(data, "_file").asString());
        const Size px    = batch->getTexture() ? batch->getTexture()->getContentSizeInPixels() : Size::ZERO;
        const int texW   = static_cast<int>(px.width);
        const int texH   = static_cast<int>(px.height);
        // QUIRK kept: the original reads the object's x/y but never uses them; the batch sits at (0,0).
        batch->setPosition(Vec2::ZERO);
        const int tileH = texH / 3;
        const int tileW = texW / 6;
        // 6 columns x 3 rows sprite sheet.
        for (int col = 0; col < 6; ++col)
        {
            for (int row = 0; row < 3; ++row)
            {
                auto* spr = Sprite::createWithTexture(
                    batch->getTexture(), Rect(static_cast<float>(col * tileW), static_cast<float>(row * tileH),
                                              static_cast<float>(tileW), static_cast<float>(tileH)));
                spr->setPosition(Vec2(static_cast<float>(col * tileW - texW / 2), static_cast<float>(row * tileH - texH / 2)));
                batch->addChild(spr, 0);
                spr->runAction(RepeatForever::create(Sequence::create(FadeTo::create(1.6f, 100), DelayTime::create(0.35f),
                                                                      FadeTo::create(1.6f, 255), DelayTime::create(0.35f),
                                                                      nullptr)));
                // NOTE: the lifted code runs this MoveTo on the Game's player (not the sprite),
                // towards batch position + sprite position. Kept as lifted; no shipped map has a LAVAGLOW group.
                if (_player)
                    _player->runAction(MoveTo::create(3.0f, batch->getPosition() + spr->getPosition()));
            }
        }
        _interactiveLayer->addChild(batch, -2);
    }
}

// PORT: -[Game checkForSkyEmitter]  @ 0x000a2e50
void Game::checkForSkyEmitter()
{
    const auto& props = asMap(at(GameData::sharedData()->mapPropertyData(), _mapName));
    const Value& file = at(props, "SkyEmitter");
    if (file.isNull())
        return;
    // NOTE: the original does not store the emitter in skyEmitter.
    auto* emitter = ParticleSystemQuad::create(file.asString());
    emitter->setPosition(Vec2(0.0f, 160.0f));
    addChild(emitter, 10);
}

// PORT: -[Game loadWalkSmokeEmitter]  @ 0x000a465c
void Game::loadWalkSmokeEmitter()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("WalkSmoke.plist");
    _walkSmokeBatchNode = SpriteBatchNode::create("WalkSmoke.png");
    _walkSmokeBatchNode->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(_walkSmokeBatchNode, -1);
    _canWalkSmoke = true;
}

// PORT: -[Game allowWalkSmoke]  @ 0x000a4728
void Game::allowWalkSmoke()
{
    _canWalkSmoke = true;
    unschedule("allowWalkSmoke");
}

// PORT: -[Game spawnWalkSmoke]  @ 0x000a4758
void Game::spawnWalkSmoke()
{
    if (!_canWalkSmoke)
        return;
    _canWalkSmoke = false;
    schedule([this](float) { allowWalkSmoke(); }, 0.065f, "allowWalkSmoke");
    for (int i = 0; i < 2; ++i)
    {
        auto* sprite  = Sprite::createWithSpriteFrameName("WalkSmoke.png");
        const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
        sprite->setPosition(Vec2(pp.x, pp.y + -23.0f));
        const std::string dir = _player && _player->sprite() ? lowercase(_player->sprite()->direction()) : std::string();
        if (dir == "left" || dir == "right")
        {
            const Vec2 sp = sprite->getPosition();
            // left: -8 + 16, right: -8 + 0
            sprite->setPosition(Vec2((sp.x + -8.0f) + (dir == "left" ? 16.0f : 0.0f), sp.y));
        }
        sprite->setScale(0.45f);
        sprite->setOpacity(0);
        const uint32_t r1 = randomUniform(10);
        const uint32_t r2 = randomUniform(8) + 1;  // (arc4random() & 7) + 1
        sprite->runAction(Sequence::create(
            DelayTime::create(0.07f),
            ScaleBy::create(static_cast<float>(r1 * 0.06 + 0.45), static_cast<float>(r2 * 1.2)), nullptr));
        const uint32_t r3 = randomUniform(7);
        sprite->runAction(Sequence::create(DelayTime::create(0.07f), FadeTo::create(0.0001f, 0xA0),
                                           FadeTo::create(static_cast<float>(r3 * 0.045 + 0.12), 0),
                                           CallFuncN::create([this](Node* n) { killSmokeSprite(n); }), nullptr));
        _walkSmokeBatchNode->addChild(sprite, 0);
    }
}

// PORT: -[Game killSmokeSprite:]  @ 0x000a4c38
void Game::killSmokeSprite(ax::Object* sprite0)
{
    _walkSmokeBatchNode->removeChild(static_cast<Node*>(sprite0), true);
}

// PORT: -[Game loadEagleMap]  @ 0x000a83e4
void Game::loadEagleMap()
{
    _eagleMap = mm::create<EagleViewController>();
    // TODO_PORT: -[EagleViewController loadMapWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]
    // takes (rectCollisions, mapSize.width (int), mapSize.height (int), mapName, events, entradas); the port's
    // generated signature (string rectangles, ValueVector events, Object* entradas) cannot take Game's data yet.
    TODO_PORT();
    addChild(_eagleMap, 0x7530);
    if (_eagleMap->map())
        _eagleMap->map()->updateWithPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
    if (GameData::sharedData()->ipad())
        _eagleMap->setPosition(Vec2(_eagleMap->getPosition().x, 400.0f));
}

// PORT: -[Game updateDarknessDisplay]  @ 0x000aa058
void Game::updateDarknessDisplay()
{
    const Vec2 mp = _map->getPosition();
    const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    if (_darkness)
        _darkness->updateDisplayWithPlayerPositionOnScreen(Vec2(mp.x + pp.x, mp.y + pp.y));
}

// PORT: -[Game shakeScreenWithDuration:andIntensity:]  @ 0x000ab19c
void Game::shakeScreenWithDurationAndIntensity(float duration0, float intensity1)
{
    _screenShaking = true;
    perfectCamera();
    auto* tmx = _map->map();
    tmx->stopAllActions();
    auto* seq = Sequence::create(MoveBy::create(0.03f, Vec2(intensity1, 0)),
                                 MoveBy::create(0.06f, Vec2(-(intensity1 + intensity1), 0)),
                                 MoveBy::create(0.03f, Vec2(intensity1, 0)), nullptr);
    tmx->runAction(RepeatForever::create(seq));
    schedule([this](float) { stopShake(); }, duration0, "stopShake");
}

// PORT: -[Game stopShake]  @ 0x000ab300
void Game::stopShake()
{
    unschedule("stopShake");
    _map->map()->stopAllActions();
    _map->map()->setPosition(Vec2::ZERO);
    _screenShaking = false;
    perfectCamera();
}

// PORT: -[Game checkForAutoFootprintsAndSmoke]  @ 0x000ab3a4
void Game::checkForAutoFootprintsAndSmoke()
{
    if (!_player || !_player->getActionByTag(1000))
        return;
    if (_footprints.empty())
        return;
    // Only every 4th step inside a footprint area leaves a footprint.
    bool spawn = false;
    if (insideFootprintAera(_player->getPosition()))
    {
        const int steps = _footprintsSteps;
        _footprintsSteps = steps + 1;
        spawn            = steps >= 3;
    }
    if (spawn)
    {
        _footprintsSteps = 0;
        Vec2 p           = _player->getPosition();
        const bool ipad  = _usingIPad;
        if (!GameData::sharedData()->usingVehicle())
        {
            const std::string& dir = _player->sprite()->direction();
            if (dir == "Right" || dir == "Left")
            {
                p.y -= ipad ? 44.0f : 22.0f;  // DAT_000ab74c / DAT_000ab748
                const float off = ipad ? 10.0f : 5.0f;  // DAT_000ab754 / DAT_000ab750
                if (_player->rightFeet())
                {
                    _player->setRightFeet(false);
                    p.y += off;
                }
                else
                {
                    _player->setRightFeet(true);
                    p.y -= off;
                }
            }
            else if (dir == "Up" || dir == "Down")
            {
                const float off = ipad ? 10.0f : 5.0f;
                if (_player->rightFeet())
                {
                    _player->setRightFeet(false);
                    p.x += off;
                }
                else
                {
                    _player->setRightFeet(true);
                    p.x -= off;
                }
            }
        }
        else
        {
            p.y -= ipad ? 60.0f : 30.0f;  // DAT_000ab744 / DAT_000ab740
        }
        spawnFootprintAtWithDirection(p, _player->sprite()->direction());
    }
    if (lowercase(_player->sprite()->getAnimationName()) == "run")
        spawnWalkSmoke();
}

// PORT: -[Game startInfiniteShake]  @ 0x000abfd4
void Game::startInfiniteShake()
{
    _infiniteShakeActive = true;
    _map->map()->stopAllActions();
    updateCamera();
    // iPhone values (iPad doubled them).
    auto* seq = Sequence::create(MoveBy::create(0.04f, Vec2(-4.0f, 0)), MoveBy::create(0.08f, Vec2(8.0f, 0)),
                                 MoveBy::create(0.04f, Vec2(-4.0f, 0)), nullptr);
    _map->map()->runAction(RepeatForever::create(seq));
}

// PORT: -[Game stopInfiniteShake]  @ 0x000ac140
void Game::stopInfiniteShake()
{
    _infiniteShakeActive = false;
    _map->map()->stopAllActions();
    if (!_fallingRocks)
        return;
    _fallingRocks->pause();
    _fallingRocks->removeFromParentAndCleanup(true);
    _fallingRocks = nullptr;  // owned by its parent in the port (see EventActions StartInfiniteShake)
}

// PORT: -[Game doRedFlash]  @ 0x000ac23c
void Game::doRedFlash()
{
    auto* sprite = Sprite::create("WhitePixel.png");
    sprite->setAnchorPoint(Vec2::ZERO);
    sprite->setPosition(Vec2::ZERO);
    sprite->setScaleX(1136.0f);
    sprite->setScaleY(640.0f);
    sprite->setOpacity(0);
    addChild(sprite, 50000);
    sprite->runAction(Sequence::create(FadeTo::create(0.7f, 0xAA), FadeTo::create(0.7f, 0),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    sprite->setColor(Color3B(0xff, 0, 0));
    Audio::shared().playEffect("AlarmSound.wav");
}

// PORT: -[Game doFlash:]  @ 0x000ac3f4
void Game::doFlash(const ax::Color3B& flash0)
{
    auto* sprite = Sprite::create("WhitePixel.png");
    sprite->setAnchorPoint(Vec2::ZERO);
    sprite->setPosition(Vec2::ZERO);
    sprite->setScaleX(1136.0f);
    sprite->setScaleY(640.0f);
    sprite->setOpacity(0);
    sprite->setColor(flash0);
    addChild(sprite, 50000);
    sprite->runAction(Sequence::create(FadeTo::create(0.05f, 255), DelayTime::create(0.2f), FadeTo::create(1.0f, 0),
                                       CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
}

}  // namespace mm
