#include "game/CapturePositioner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CapturePositioner init]  @ 0x001dc808
bool CapturePositioner::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[CapturePositioner loadMenu]  @ 0x001dcb34
void CapturePositioner::loadMenu()
{
    TODO_PORT();
}

// PORT: -[CapturePositioner rightButtonPressed]  @ 0x001dcd0c
void CapturePositioner::rightButtonPressed()
{
    TODO_PORT();
}

// PORT: -[CapturePositioner leftButtonPressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CapturePositioner::leftButtonPressed()
{
  auto iVar2 = _monsterIndex;
  auto iVar3 = iVar2 + -1;
  _monsterIndex = iVar3;
  if (iVar3 == 0 || iVar2 < 1) {
    auto IVar1 = mm::objc::count(_monsterNames);
    _monsterIndex = IVar1 - 1;
  }
  this->loadMonster();
  return;
}

// PORT: -[CapturePositioner loadMonster]  @ 0x001dcdb8
void CapturePositioner::loadMonster()
{
    TODO_PORT();
}

// PORT: -[CapturePositioner updateMainLabel]  @ 0x001dd060
void CapturePositioner::updateMainLabel()
{
    TODO_PORT();
}

// PORT: -[CapturePositioner ccTouchesBegan:withEvent:]  @ 0x001dd15c
void CapturePositioner::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[CapturePositioner ccTouchesMoved:withEvent:]  @ 0x001dd278
void CapturePositioner::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[CapturePositioner ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CapturePositioner::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
  _touching = 0;
  this->updateMainLabel();
  return;
}

// PORT: +[CapturePositioner scene]  @ 0x001dc7b8
ax::Scene* CapturePositioner::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
