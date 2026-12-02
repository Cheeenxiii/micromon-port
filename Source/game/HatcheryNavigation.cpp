#include "game/HatcheryNavigation.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryNavigation init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool HatcheryNavigation::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadMainMenu();
  }
  return true;
}

// PORT: -[HatcheryNavigation loadMainMenu]  @ 0x0013fa18
void HatcheryNavigation::loadMainMenu()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation loadMyDenMenu]  @ 0x0013fb38
void HatcheryNavigation::loadMyDenMenu()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation loadHatchingMenu]  @ 0x0013fc9c
void HatcheryNavigation::loadHatchingMenu()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation loadBuyingMenu]  @ 0x0013fce8
void HatcheryNavigation::loadBuyingMenu()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation loadBackMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
void HatcheryNavigation::loadBackMenu()
{
  return;
}

// PORT: -[HatcheryNavigation restoreButtons]  @ 0x0013fd38
void HatcheryNavigation::restoreButtons()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation clearMenu]  @ 0x0013ff14
void HatcheryNavigation::clearMenu()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation buttonWithTag:]  @ 0x0013ff94
ax::Object* HatcheryNavigation::buttonWithTag(int tag0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[HatcheryNavigation buttonPressed:]  @ 0x00140050
void HatcheryNavigation::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation hatcheryScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* HatcheryNavigation::hatcheryScene()
{
  auto IVar1 = this->getParent();
  return IVar1;
}

// PORT: -[HatcheryNavigation baseButtonNameForTag:]  @ 0x00140f34
std::string HatcheryNavigation::baseButtonNameForTag(int tag0)
{
    TODO_PORT(); return {};
}

// PORT: -[HatcheryNavigation resetMenuButtons]  @ 0x00140fd4
void HatcheryNavigation::resetMenuButtons()
{
    TODO_PORT();
}

// PORT: -[HatcheryNavigation resetSubMenuButtons]  @ 0x0014114c
void HatcheryNavigation::resetSubMenuButtons()
{
    TODO_PORT();
}

}  // namespace mm
