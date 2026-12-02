#include "game/PROBattleBackground.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBackground initWithFile:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleBackground::initWithFile(const std::string& file0)
{
  if (!ax::Node::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadSpriteWithFile(file0);
  }
  return true;
}

// PORT: -[PROBattleBackground loadSpriteWithFile:]  @ 0x0010c984
void PROBattleBackground::loadSpriteWithFile(const std::string& file0)
{
    TODO_PORT();
}

// PORT: -[PROBattleBackground triggerSpriteMovement]  @ 0x0010caf8
void PROBattleBackground::triggerSpriteMovement()
{
    TODO_PORT();
}

}  // namespace mm
