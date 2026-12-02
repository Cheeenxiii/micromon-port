#include "game/PROBattleIntro.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleIntro initWithType:]  @ 0x001dd410
bool PROBattleIntro::initWithType(int type0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleIntro start]  @ 0x001dd48c
void PROBattleIntro::start()
{
    TODO_PORT();
}

// PORT: -[PROBattleIntro finish]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleIntro::finish()
{
  this->unschedule("finish");
  this->removeFromParentAndCleanup(1);
  return;
}

// PORT: -[PROBattleIntro blink]  @ 0x001ddde0
void PROBattleIntro::blink()
{
    TODO_PORT();
}

// PORT: -[PROBattleIntro killSprite:]  @ 0x001ddf3c
void PROBattleIntro::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

}  // namespace mm
