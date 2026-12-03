#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Traveler : public ax::Node
{
public:
    Traveler()           = default;
    ~Traveler() override = default;

    bool init() override;                      // -[Traveler init]
    void buttonPressed(ax::Object* pressed0);  // -[Traveler buttonPressed:]

protected:
    // (no ivars)
};
}  // namespace mm
