#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WaterSurface : public ax::Node
{
public:
    WaterSurface()           = default;
    ~WaterSurface() override = default;

    bool init() override;    // -[WaterSurface init]
    void repositionBatch();  // -[WaterSurface repositionBatch]

protected:
    ax::SpriteBatchNode* _batch{nullptr};  // 0xe8
    ax::ValueVector _sprites{};            // 0xec
};
}  // namespace mm
