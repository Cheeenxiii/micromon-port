#include "game/PROBattleExperienceBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleExperienceBar init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleExperienceBar::init()
{
  if (!ax::Node::init())
    return false;
  {
    this->loadSprites();
    this->loadBar();
  }
  return true;
}

// PORT: -[PROBattleExperienceBar loadSprites]  @ 0x00119098
void PROBattleExperienceBar::loadSprites()
{
    TODO_PORT();
}

// PORT: -[PROBattleExperienceBar loadBar]  @ 0x001191c0
void PROBattleExperienceBar::loadBar()
{
    TODO_PORT();
}

// PORT: -[PROBattleExperienceBar refreshBarWithCurrent:andMax:]  @ 0x00119270
void PROBattleExperienceBar::refreshBarWithCurrentAndMax(float current0, float max1)
{
    TODO_PORT();
}

}  // namespace mm
