#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelRatingStarsBar : public ax::Layer
{
public:
    MicroWheelRatingStarsBar()           = default;
    ~MicroWheelRatingStarsBar() override = default;

    bool initWithStars(float stars0);    // -[MicroWheelRatingStarsBar initWithStars:]
    void reloadWithStars(float stars0);  // -[MicroWheelRatingStarsBar reloadWithStars:]
    void loadStars();                    // -[MicroWheelRatingStarsBar loadStars]

protected:
    float _stars{};     // 0xec
    bool _usingIPad{};  // 0xf0
};
}  // namespace mm
