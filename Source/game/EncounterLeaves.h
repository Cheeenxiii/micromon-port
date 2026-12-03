#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class EncounterLeaves : public ax::Node
{
public:
    EncounterLeaves()           = default;
    ~EncounterLeaves() override = default;

    bool init() override;  // -[EncounterLeaves init]
    void loadSprites();    // -[EncounterLeaves loadSprites]
    void kill();           // -[EncounterLeaves kill]

protected:
    ax::Vector<ax::Sprite*> _sprites{};  // 0xe8
};
}  // namespace mm
