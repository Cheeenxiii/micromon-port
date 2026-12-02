#include "game/CanisterTracker.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CanisterTracker init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool CanisterTracker::init()
{
  if (!ax::Layer::init())
    return false;
  {
    _canisterValue = 0;
    this->loadCanisterBars();
    this->loadCanisterLoading();
    this->loadOverlay();
    this->refresh();
  }
  return true;
}

// PORT: -[CanisterTracker loadBackground]  @ 0x0003ee5c
void CanisterTracker::loadBackground()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker loadCanisterBars]  @ 0x0003eec8
void CanisterTracker::loadCanisterBars()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker loadCanisterBasicBar]  @ 0x0003ef48
void CanisterTracker::loadCanisterBasicBar()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker loadCanisterLoading]  @ 0x0003f000
void CanisterTracker::loadCanisterLoading()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker loadOverlay]  @ 0x0003f084
void CanisterTracker::loadOverlay()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker fillBasicBar]  @ 0x0003f0f0
void CanisterTracker::fillBasicBar()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker emptyBasicBar]  @ 0x0003f1a0
void CanisterTracker::emptyBasicBar()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker refresh]  @ 0x0003f1f0
void CanisterTracker::refresh()
{
    TODO_PORT();
}

// PORT: -[CanisterTracker doEcho]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CanisterTracker::doEcho()
{
  this->unschedule("doEcho");
  this->echoFromSprite(_background);
  this->echoFromSprite(_canisterBars);
  this->echoFromSprite(_overlay);
  return;
}

// PORT: -[CanisterTracker echoFromSprite:]  @ 0x0003f38c
void CanisterTracker::echoFromSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[CanisterTracker killNode:]  @ 0x0003f504
void CanisterTracker::killNode(ax::Object* node0)
{
    TODO_PORT();
}

}  // namespace mm
