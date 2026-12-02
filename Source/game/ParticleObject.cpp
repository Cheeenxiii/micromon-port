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
    TODO_PORT(); return {};
}

// PORT: -[ParticleObject enable]  @ 0x000b9478
void ParticleObject::enable()
{
    TODO_PORT();
}

// PORT: -[ParticleObject disable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ParticleObject::disable()
{
  if (_active == '\0') {
    return;
  }
  _active = 0;
  this->removeChild(_emitter, 1);
  return;
}

// PORT: -[ParticleObject createEmitter]  @ 0x000b9558
void ParticleObject::createEmitter()
{
    TODO_PORT();
}

}  // namespace mm
