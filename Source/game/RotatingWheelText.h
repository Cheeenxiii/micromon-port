#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class RotatingWheelText : public ax::Layer
{
public:
    RotatingWheelText()           = default;
    ~RotatingWheelText() override = default;

    bool init() override;  // -[RotatingWheelText init]
    void move();           // -[RotatingWheelText move]

protected:
    ax::Label* _label1{nullptr};  // 0xec
    ax::Label* _label2{nullptr};  // 0xf0
};
}  // namespace mm
