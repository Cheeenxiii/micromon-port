#include "game/RatingStarsBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[RatingStarsBar initWithStars:]  @ 0x001b7990
bool RatingStarsBar::initWithStars(float stars0)
{
    TODO_PORT(); return {};
}

// PORT: -[RatingStarsBar initWithStars:andFlipped:]  @ 0x001b7a10
bool RatingStarsBar::initWithStarsAndFlipped(float stars0, bool flipped1)
{
    TODO_PORT(); return {};
}

// PORT: -[RatingStarsBar initWithStars:andFlipped:andCompact:]  @ 0x001b7a90
bool RatingStarsBar::initWithStarsAndFlippedAndCompact(float stars0, bool flipped1, bool compact2)
{
    TODO_PORT(); return {};
}

// PORT: -[RatingStarsBar reloadWithStars:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void RatingStarsBar::reloadWithStars(float stars0)
{
  _stars = stars0;
  this->removeAllChildrenWithCleanup(1);
  this->loadStars();
  return;
}

// PORT: -[RatingStarsBar loadStars]  @ 0x001b7b50
void RatingStarsBar::loadStars()
{
    TODO_PORT();
}

}  // namespace mm
