#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class RatingStarsBar : public ax::Layer
{
public:
    RatingStarsBar()           = default;
    ~RatingStarsBar() override = default;

    bool initWithStars(float stars0);                           // -[RatingStarsBar initWithStars:]
    bool initWithStarsAndFlipped(float stars0, bool flipped1);  // -[RatingStarsBar initWithStars:andFlipped:]
    bool initWithStarsAndFlippedAndCompact(float stars0,
                                           bool flipped1,
                                           bool compact2);  // -[RatingStarsBar initWithStars:andFlipped:andCompact:]
    void reloadWithStars(float stars0);                     // -[RatingStarsBar reloadWithStars:]
    void loadStars();                                       // -[RatingStarsBar loadStars]

protected:
    float _stars{};   // 0xec
    bool _flipped{};  // 0xf0
    bool _compact{};  // 0xf1
};
}  // namespace mm
