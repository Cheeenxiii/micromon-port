#include "game/Reboot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Reboot init]  @ 0x00018ff4
bool Reboot::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Reboot ccTouchesEnded:withEvent:]  @ 0x0001952c
void Reboot::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Reboot doStuff]  @ 0x000195c0
void Reboot::doStuff()
{
    TODO_PORT();
}

// PORT: -[Reboot finish]  @ 0x000196d0
void Reboot::finish()
{
    TODO_PORT();
}

// PORT: -[Reboot allowTap]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Reboot::allowTap()
{
  this->unschedule("allowTap");
  _tapAllowed = 1;
  return;
}

// PORT: -[Reboot sound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Reboot::sound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("AlarmSound.wav"));
  return;
}

// PORT: -[Reboot change]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Reboot::change()
{
  auto IVar2 = _one;
  auto IVar1 = (IVar2)->isVisible();
  (IVar2)->setVisible((uint)((IVar1 & 0xff) == 0));
  IVar2 = _zero;
  IVar1 = (IVar2)->isVisible();
  (IVar2)->setVisible((uint)((IVar1 & 0xff) == 0));
  return;
}

// PORT: +[Reboot scene]  @ 0x00018fa4
ax::Scene* Reboot::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
