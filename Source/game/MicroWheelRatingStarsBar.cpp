#include "game/MicroWheelRatingStarsBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelRatingStarsBar initWithStars:]  @ 0x001c41c8
bool MicroWheelRatingStarsBar::initWithStars(float stars0)
{
    TODO_PORT(); return {};
}

// PORT: -[MicroWheelRatingStarsBar reloadWithStars:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelRatingStarsBar::reloadWithStars(float stars0)
{
  _stars = stars0;
  this->removeAllChildrenWithCleanup(1);
  this->loadStars();
  return;
}

// PORT: -[MicroWheelRatingStarsBar loadStars]  @ 0x001c42a4
void MicroWheelRatingStarsBar::loadStars()
{
    TODO_PORT();
}

}  // namespace mm
