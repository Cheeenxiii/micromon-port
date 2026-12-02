#include "game/SafariTimer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SafariTimer init]  @ 0x001b1390
bool SafariTimer::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[SafariTimer loadTimer]  @ 0x001b14d0
void SafariTimer::loadTimer()
{
    TODO_PORT();
}

// PORT: -[SafariTimer updateTimer]  @ 0x001b17f4
void SafariTimer::updateTimer()
{
    TODO_PORT();
}

// PORT: -[SafariTimer pause]  @ 0x001b19c8
void SafariTimer::pause()
{
    TODO_PORT();
}

// PORT: -[SafariTimer resume]
// PORT-AUTO: tools/codegen/transpile.py (review)
void SafariTimer::resume()
{
  _working = 1;
  return;
}

}  // namespace mm
