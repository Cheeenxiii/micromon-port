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
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[SpawnAnimation initForPowerRay]  @ 0x001b5898
bool SpawnAnimation::initForPowerRay()
{
    TODO_PORT(); return {};
}

// PORT: -[SpawnAnimation loadTextures]  @ 0x001b5968
void SpawnAnimation::loadTextures()
{
    TODO_PORT();
}

// PORT: -[SpawnAnimation loadBody]  @ 0x001b5a24
void SpawnAnimation::loadBody()
{
    TODO_PORT();
}

// PORT: -[SpawnAnimation getBody]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* SpawnAnimation::getBody()
{
  return _body;
}

// PORT: -[SpawnAnimation start]  @ 0x001b5b78
void SpawnAnimation::start()
{
    TODO_PORT();
}

// PORT: -[SpawnAnimation step]  @ 0x001b5bf0
void SpawnAnimation::step()
{
    TODO_PORT();
}

// PORT: -[SpawnAnimation isFinished]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool SpawnAnimation::isFinished()
{
  return _finished;
}

}  // namespace mm
