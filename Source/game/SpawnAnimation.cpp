#include "game/SpawnAnimation.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SpawnAnimation init]  @ 0x001b57b4
bool SpawnAnimation::init()
{
    if (!ax::Layer::init())
        return false;
    _textures   = &GameData::sharedData()->getSpawnAnimationTextures();
    _frameIndex = 0;
    _finished   = true;
    _powerRay   = false;
    loadBody();
    schedule([this](float dt) { (void)dt; start(); }, 0.4f, "start");
    return true;
}

// PORT: -[SpawnAnimation initForPowerRay]  @ 0x001b5898
bool SpawnAnimation::initForPowerRay()
{
    if (!ax::Layer::init())
        return false;
    _textures   = &GameData::sharedData()->getSpawnAnimationTextures();
    _frameIndex = 0;
    _finished   = true;
    _powerRay   = true;
    loadBody();
    start();
    return true;
}

// PORT: -[SpawnAnimation loadTextures]  @ 0x001b5968
void SpawnAnimation::loadTextures()
{
    _textures->clear();
    for (int i = 1; i != 0x1c; ++i)
        _textures->pushBack(Sprite::create(nsformat("SpawnAnimation%d.png", i))->getTexture());
}

// PORT: -[SpawnAnimation loadBody]  @ 0x001b5a24
void SpawnAnimation::loadBody()
{
    _body = Sprite::createWithTexture(_textures->at(_frameIndex));
    _body->setPosition(Vec2(winSize().width * 0.5f, GameData::sharedData()->ipad() ? 200.0f : 100.0f));
    addChild(_body, 0);
    _body->setScale(1.55f);
}

// PORT: -[SpawnAnimation getBody]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Sprite* SpawnAnimation::getBody()
{
  return _body;
}

// PORT: -[SpawnAnimation start]  @ 0x001b5b78
void SpawnAnimation::start()
{
    _finished = false;
    unschedule("start");
    schedule([this](float dt) { (void)dt; step(); }, _powerRay ? 0.02f : 0.04f, "step");
}

// PORT: -[SpawnAnimation step]  @ 0x001b5bf0
void SpawnAnimation::step()
{
    ++_frameIndex;
    if (_frameIndex == 0xc)
        Audio::shared().playEffect("SpawningSound.wav");
    if (_frameIndex < 0x1b)
    {
        _body->setTexture(_textures->at(_frameIndex));
        return;
    }
    unschedule("step");
    _finished = true;
}

// PORT: -[SpawnAnimation isFinished]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool SpawnAnimation::isFinished()
{
  return _finished;
}

}  // namespace mm
