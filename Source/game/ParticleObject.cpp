#include "game/ParticleObject.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ParticleObject initWithFile:]  @ 0x000b9428
bool ParticleObject::initWithFile(const std::string& file0)
{
    if (!ax::Layer::init())
        return false;
    _file   = file0;
    _active = false;
    return true;
}

// PORT: -[ParticleObject enable]  @ 0x000b9478
void ParticleObject::enable()
{
    if (_active)
        return;
    _active  = true;
    _emitter = ax::ParticleSystemQuad::create(_file);
    if (!_emitter)
        return;  // the original would crash on a missing plist
    _emitter->setPositionType(ax::ParticleSystem::PositionType::RELATIVE);  // kCCPositionTypeRelative (1)
    _emitter->setPosition(Vec2::ZERO);
    addChild(_emitter, 0);
}

// PORT: -[ParticleObject disable]  @ 0x000b9520
void ParticleObject::disable()
{
    if (!_active)
        return;
    _active = false;
    if (_emitter)
        removeChild(_emitter, true);
}

// PORT: -[ParticleObject createEmitter]  @ 0x000b9558
void ParticleObject::createEmitter()
{
    _emitter = ax::ParticleSystemQuad::create(_file);
    if (!_emitter)
        return;
    _emitter->setPosition(Vec2::ZERO);
    addChild(_emitter, 0);
}

}  // namespace mm
