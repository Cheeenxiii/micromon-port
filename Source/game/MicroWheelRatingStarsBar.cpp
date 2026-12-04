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
    if (!Layer::init())
        return false;
    _stars     = stars0;
    _usingIPad = GameData::sharedData()->ipad();
    loadStars();
    return true;
}

// PORT: -[MicroWheelRatingStarsBar reloadWithStars:]  @ 0x001c4264
void MicroWheelRatingStarsBar::reloadWithStars(float stars0)
{
    _stars = stars0;
    removeAllChildrenWithCleanup(true);
    loadStars();
}

// PORT: -[MicroWheelRatingStarsBar loadStars]  @ 0x001c42a4
void MicroWheelRatingStarsBar::loadStars()
{
    // Up to seven stars; a fractional rating shows the last star cut in half.
    static const int x[7] = {0, 11, 23, 34, 45, 56, 67};
    const int k           = _usingIPad ? 2 : 1;
    Sprite* star          = nullptr;
    for (int i = 0; i < 7; ++i)
    {
        if (static_cast<float>(i) < ceilf(_stars))
        {
            star = Sprite::create("MicroWheelJackpotSlotStar.png");
            star->setAnchorPoint(Vec2::ZERO);
            star->setPosition(Vec2(static_cast<float>(x[i] * k), 0.0f));
            addChild(star, 0);
        }
    }
    if (ceilf(_stars) != _stars && star)
    {
        Rect rect = star->getTextureRect();
        rect.size.width *= 0.5f;
        star->setTextureRect(rect);
    }
}

}  // namespace mm
