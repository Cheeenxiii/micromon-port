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
    return initWithStarsAndFlippedAndCompact(stars0, false, false);
}

// PORT: -[RatingStarsBar initWithStars:andFlipped:]  @ 0x001b7a10
bool RatingStarsBar::initWithStarsAndFlipped(float stars0, bool flipped1)
{
    return initWithStarsAndFlippedAndCompact(stars0, flipped1, false);
}

// PORT: -[RatingStarsBar initWithStars:andFlipped:andCompact:]  @ 0x001b7a90
bool RatingStarsBar::initWithStarsAndFlippedAndCompact(float stars0, bool flipped1, bool compact2)
{
    if (!Layer::init())
        return false;
    _stars   = stars0;
    _flipped = flipped1;
    _compact = compact2;
    loadStars();
    return true;
}

// PORT: -[RatingStarsBar reloadWithStars:]
void RatingStarsBar::reloadWithStars(float stars0)
{
    _stars = stars0;
    removeAllChildrenWithCleanup(true);
    loadStars();
}

// PORT: -[RatingStarsBar loadStars]  @ 0x001b7b50
void RatingStarsBar::loadStars()
{
    GameData* data = GameData::sharedData();
    if (data->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);

    // Seven slots, laid out to the right, or to the left when flipped. Compact bars overlap the stars a little.
    const float sign  = _flipped ? -1.0f : 1.0f;
    const float inset = _compact ? (data->ipad() ? 6.0f : 3.0f) : 0.0f;
    const float shown = ceilf(_stars);
    Sprite* last      = nullptr;
    for (int i = 0; i < 7; ++i)
    {
        // The original places a black star in every slot but keeps it hidden.
        auto* black = Sprite::create("RatingStarBlack.png");
        float width = 0.0f;
        if (black)
        {
            black->setAnchorPoint(Vec2::ZERO);
            width = black->getContentSize().width;
            black->setPosition(Vec2(sign * (static_cast<float>(i) * (width - inset)), 0.0f));
            addChild(black, 0);
            black->setVisible(false);
        }

        if (static_cast<float>(i) < shown)
        {
            last = Sprite::create("RatingStar.png");
            if (last)
            {
                last->setAnchorPoint(Vec2::ZERO);
                const float starWidth = last->getContentSize().width;
                last->setPosition(Vec2(sign * (static_cast<float>(i) * (starWidth - inset)), 0.0f));
                addChild(last, 0);
            }
        }
    }

    // A half rating shows only half of the last star; a flipped bar shows its other half, mirrored in place.
    if (shown != _stars && last)
    {
        Rect rect = last->getTextureRect();
        rect.size.width *= 0.5f;
        if (_flipped)
        {
            last->setFlippedX(true);
            const Vec2 position = last->getPosition();
            last->setPosition(Vec2(position.x + last->getTextureRect().size.width * 0.5f, position.y));
        }
        last->setTextureRect(rect);
    }

    if (data->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

}  // namespace mm
