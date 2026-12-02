#include "game/PopupManager.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PopupManager init]  @ 0x001b697c
bool PopupManager::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[PopupManager addWithText:]  @ 0x001b6a08
void PopupManager::addWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PopupManager showNextPopup]  @ 0x001b6a5c
void PopupManager::showNextPopup()
{
    TODO_PORT();
}

// PORT: -[PopupManager ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PopupManager::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
  auto IVar1 = this->active();
  if ((IVar1 & 0xff) == 0) {
    return;
  }
  this->showNextPopup();
  return;
}

}  // namespace mm
