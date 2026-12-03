#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class InfiniteDessertLayer : public ax::Node
{
public:
    InfiniteDessertLayer()           = default;
    ~InfiniteDessertLayer() override = default;

    bool init() override;                     // -[InfiniteDessertLayer init]
    void loadBatchNode();                     // -[InfiniteDessertLayer loadBatchNode]
    void loadSprites();                       // -[InfiniteDessertLayer loadSprites]
    void playerMovedBy(const ax::Vec2& by0);  // -[InfiniteDessertLayer playerMovedBy:]

protected:
    ax::SpriteBatchNode* _batchNode{nullptr};  // 0xe8
};
}  // namespace mm
