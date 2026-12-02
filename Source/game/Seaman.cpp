#include "game/Seaman.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Seaman init]  @ 0x001b4308
bool Seaman::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Seaman loadOcean]  @ 0x001b44f4
void Seaman::loadOcean()
{
    TODO_PORT();
}

// PORT: -[Seaman loadBoat]  @ 0x001b480c
void Seaman::loadBoat()
{
    TODO_PORT();
}

// PORT: -[Seaman loadWheel]  @ 0x001b49ec
void Seaman::loadWheel()
{
    TODO_PORT();
}

// PORT: -[Seaman spawnSmoke]  @ 0x001b4be4
void Seaman::spawnSmoke()
{
    TODO_PORT();
}

// PORT: -[Seaman spawnSplashes]  @ 0x001b4e50
void Seaman::spawnSplashes()
{
    TODO_PORT();
}

// PORT: -[Seaman killSmoke:]  @ 0x001b5690
void Seaman::killSmoke(ax::Object* smoke0)
{
    TODO_PORT();
}

// PORT: -[Seaman playSound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Seaman::playSound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("ShipSound.mp3"));
  auto iVar2 = _timesSoundPlayed;
  _timesSoundPlayed = iVar2 + 1;
  if (iVar2 < 1) {
    return;
  }
  this->unschedule("playSound");
  return;
}

}  // namespace mm
