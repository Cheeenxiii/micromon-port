#include "game/Grass.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Grass initWithFile:]  @ 0x000d5998
bool Grass::initWithFile(const std::string& file0)
{
    TODO_PORT(); return {};
}

// PORT: -[Grass loadSpriteWithShadow:]  @ 0x000d5b20
void Grass::loadSpriteWithShadow(bool shadow0)
{
    TODO_PORT();
}

// PORT: -[Grass updateFromPlayerPosition:]  @ 0x000d5c8c
void Grass::updateFromPlayerPosition(const ax::Vec2& position0)
{
    TODO_PORT();
}

// PORT: -[Grass vibrate]  @ 0x000d5eb8
void Grass::vibrate()
{
    TODO_PORT();
}

// PORT: -[Grass still]  @ 0x000d6058
void Grass::still()
{
    TODO_PORT();
}

// PORT: -[Grass fix]  @ 0x000d61f8
void Grass::fix()
{
    TODO_PORT();
}

// PORT: -[Grass stopActions]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::stopActions()
{
  return;
}

// PORT: -[Grass resumeActions]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::resumeActions()
{
  return;
}

// PORT: -[Grass resetSkew]  @ 0x000d6374
void Grass::resetSkew()
{
    TODO_PORT();
}

// PORT: -[Grass stillAnimation:]  @ 0x000d6490
void Grass::stillAnimation(const std::string& animation0)
{
    TODO_PORT();
}

// PORT: -[Grass vibrateAnimation:]  @ 0x000d656c
void Grass::vibrateAnimation(const std::string& animation0)
{
    TODO_PORT();
}

// PORT: -[Grass resetAnimation]  @ 0x000d66a8
void Grass::resetAnimation()
{
    TODO_PORT();
}

// PORT: -[Grass sleep]  @ 0x000d692c
void Grass::sleep()
{
    TODO_PORT();
}

// PORT: -[Grass wake]  @ 0x000d6aec
void Grass::wake()
{
    TODO_PORT();
}

// PORT: -[Grass glow]  @ 0x000d6b38
void Grass::glow()
{
    TODO_PORT();
}

// PORT: -[Grass unglow]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::unglow()
{
  _glowing = 0;
  this->unschedule("spawnGlows");
  return;
}

// PORT: -[Grass spawnGlows]  @ 0x000d6c1c
void Grass::spawnGlows()
{
    TODO_PORT();
}

// PORT: -[Grass giveItems:]  @ 0x000d6e48
void Grass::giveItems(const ax::ValueVector& items0)
{
    TODO_PORT();
}

// PORT: -[Grass getRandomItem]  @ 0x000d6e88
ax::ValueVector Grass::getRandomItem()
{
    TODO_PORT(); return {};
}

// PORT: -[Grass setToSleep]  @ 0x000d6ef8
void Grass::setToSleep()
{
    TODO_PORT();
}

// PORT: -[Grass setToWake]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::setToWake()
{
  _sleeping = 0;
  this->unschedule("spawnSleep");
  return;
}

// PORT: -[Grass spawnSleep]  @ 0x000d6fdc
void Grass::spawnSleep()
{
    TODO_PORT();
}

// PORT: -[Grass killSleep:]  @ 0x000d721c
void Grass::killSleep(ax::Object* sleep0)
{
    TODO_PORT();
}

// PORT: -[Grass killGlow:]  @ 0x000d723c
void Grass::killGlow(ax::Object* glow0)
{
    TODO_PORT();
}

// PORT: -[Grass width]  @ 0x000d725c
int Grass::width()
{
    TODO_PORT(); return {};
}

// PORT: -[Grass height]  @ 0x000d72b4
int Grass::height()
{
    TODO_PORT(); return {};
}

// PORT: -[Grass hasItems]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool Grass::hasItems()
{
  auto IVar1 = mm::objc::count(_items);
  return IVar1 != 0;
}

// PORT: -[Grass setMonsterName:]  @ 0x000d7338
void Grass::setMonsterName(const std::string& name0)
{
    TODO_PORT();
}

// PORT: -[Grass touchedByPlayer]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Grass::touchedByPlayer()
{
  return;
}

// PORT: -[Grass getMonsterName]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string Grass::getMonsterName()
{
  return _monsterName;
}

}  // namespace mm
