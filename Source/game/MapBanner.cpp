#include "game/MapBanner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MapBanner initWithFile:]  @ 0x001abf38
bool MapBanner::initWithFile(const std::string& file0)
{
    TODO_PORT(); return {};
}

// PORT: -[MapBanner loadSprite]  @ 0x001abfd8
void MapBanner::loadSprite()
{
    TODO_PORT();
}

// PORT: -[MapBanner getSprite]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* MapBanner::getSprite()
{
  return _spriteNew;
}

// PORT: -[MapBanner killSprite]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MapBanner::killSprite()
{
  this->unschedule("killSprite");
  (_spriteNew)->removeFromParentAndCleanup(1);
  return;
}

}  // namespace mm
