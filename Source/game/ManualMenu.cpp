#include "game/ManualMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ManualMenu initWithType:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool ManualMenu::initWithType(int type0)
{
  if (!ax::Layer::init())
    return false;
  {
    _type = type0;
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadMenu();
  }
  return true;
}

// PORT: -[ManualMenu loadMenu]  @ 0x001defac
void ManualMenu::loadMenu()
{
    TODO_PORT();
}

// PORT: -[ManualMenu buttonPressed:]  @ 0x001df508
void ManualMenu::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[ManualMenu getType]
// PORT-AUTO: tools/codegen/transpile.py (review)
int ManualMenu::getType()
{
  return _type;
}

}  // namespace mm
