#include "game/Game.h"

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
// PORT: -[Game spawnSmokeAt:]  @ 0x0006b7f8
void Game::spawnSmokeAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game spawnGreenParticlesAt:]  @ 0x0006c368
void Game::spawnGreenParticlesAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game spawnTopGreenParticlesAt:]  @ 0x0006c698
void Game::spawnTopGreenParticlesAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game loadWaterGlows]  @ 0x00071230
void Game::loadWaterGlows()
{
    TODO_PORT();
}

// PORT: -[Game createParticles]  @ 0x0008a808
void Game::createParticles()
{
    TODO_PORT();
}

// PORT: -[Game updateParticles]  @ 0x0008b118
void Game::updateParticles()
{
    TODO_PORT();
}

// PORT: -[Game perfectCamera]  @ 0x0008b4dc
void Game::perfectCamera()
{
    TODO_PORT();  // not translated yet: fall back to the provisional camera
    updateCamera();
}

// PORT: -[Game perfectCameraForIpad]  @ 0x0008c0ac
void Game::perfectCameraForIpad()
{
    TODO_PORT();
}

// PORT: -[Game updateCamera]  @ 0x000977ec
void Game::updateCamera()
{
    // TODO_PORT: provisional camera (centre on the player, clamped to the map).
    if (!_player || !_map)
        return;
    const Size vis   = Director::getInstance()->getVisibleSize();
    const Vec2 org   = Director::getInstance()->getVisibleOrigin();
    const Size mapSz = _map->sizeInPoints();
    Vec2 p           = _player->getPosition();
    float x          = vis.width * 0.5f - p.x;
    float y          = vis.height * 0.5f - p.y;
    x = mapSz.width <= vis.width ? (vis.width - mapSz.width) * 0.5f : std::clamp(x, vis.width - mapSz.width, 0.0f);
    y = mapSz.height <= vis.height ? (vis.height - mapSz.height) * 0.5f
                                    : std::clamp(y, vis.height - mapSz.height, 0.0f);
    _map->setPosition(org + Vec2(std::round(x), std::round(y)));
}

// PORT: -[Game spawnCanisterParticleForIndex:]  @ 0x0009b5f0
void Game::spawnCanisterParticleForIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[Game killParticleSprite]  @ 0x0009ba74
void Game::killParticleSprite()
{
    TODO_PORT();
}

// PORT: -[Game checkForSkyLighting]  @ 0x0009e46c
void Game::checkForSkyLighting()
{
    TODO_PORT();
}

// PORT: -[Game checkForFoam]  @ 0x0009e678
void Game::checkForFoam()
{
    TODO_PORT();
}

// PORT: -[Game updateFoam]  @ 0x0009ee00
void Game::updateFoam()
{
    TODO_PORT();
}

// PORT: -[Game checkForClouds]  @ 0x0009f128
void Game::checkForClouds()
{
    TODO_PORT();
}

// PORT: -[Game updateCloudsFromPlayerPosition]  @ 0x0009f330
void Game::updateCloudsFromPlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game updateSkyParticles]  @ 0x0009f3e4
void Game::updateSkyParticles()
{
    TODO_PORT();
}

// PORT: -[Game spawnAeraCloudAt:]  @ 0x0009f48c
void Game::spawnAeraCloudAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game updateAeraClouds]  @ 0x0009f490
void Game::updateAeraClouds()
{
    TODO_PORT();
}

// PORT: -[Game killAeraCloud:]  @ 0x0009f738
void Game::killAeraCloud(ax::Object* cloud0)
{
    TODO_PORT();
}

// PORT: -[Game updateTilesFromPlayerPosition]  @ 0x0009fc24
void Game::updateTilesFromPlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game checkForLavaGlow]  @ 0x000a0fa0
void Game::checkForLavaGlow()
{
    TODO_PORT();
}

// PORT: -[Game checkForSkyEmitter]  @ 0x000a2e50
void Game::checkForSkyEmitter()
{
    TODO_PORT();
}

// PORT: -[Game loadWalkSmokeEmitter]  @ 0x000a465c
void Game::loadWalkSmokeEmitter()
{
    TODO_PORT();
}

// PORT: -[Game allowWalkSmoke]  @ 0x000a4728
void Game::allowWalkSmoke()
{
    TODO_PORT();
}

// PORT: -[Game spawnWalkSmoke]  @ 0x000a4758
void Game::spawnWalkSmoke()
{
    TODO_PORT();
}

// PORT: -[Game killSmokeSprite:]  @ 0x000a4c38
void Game::killSmokeSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[Game loadEagleMap]  @ 0x000a83e4
void Game::loadEagleMap()
{
    TODO_PORT();
}

// PORT: -[Game updateDarknessDisplay]  @ 0x000aa058
void Game::updateDarknessDisplay()
{
    TODO_PORT();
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
    TODO_PORT();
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
    TODO_PORT();
}

// PORT: -[Game doFlash:]  @ 0x000ac3f4
void Game::doFlash(const ax::Color3B& flash0)
{
    TODO_PORT();
}

}  // namespace mm
