#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LeavesLayer : public ax::Layer
{
public:
    LeavesLayer() = default;
    ~LeavesLayer() override { unloadCache(); }  // -[LeavesLayer dealloc]

    bool init() override;                // -[LeavesLayer init]
    void spawnLeaves();                  // -[LeavesLayer spawnLeaves]
    void loadBatch();                    // -[LeavesLayer loadBatch]
    void loadCache();                    // -[LeavesLayer loadCache]
    void unloadCache();                  // -[LeavesLayer unloadCache]
    void killSprite(ax::Node* sprite0);  // -[LeavesLayer killSprite:]

protected:
    ax::SpriteBatchNode* _batch{nullptr};  // 0xec
    bool _usingIPad{};                     // 0xf0
};
}  // namespace mm
