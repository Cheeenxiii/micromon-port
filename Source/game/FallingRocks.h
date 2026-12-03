#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class FallingRocks : public ax::Layer
{
public:
    FallingRocks() = default;
    ~FallingRocks() override { unloadCache(); }  // -[FallingRocks dealloc]

    bool init() override;                   // -[FallingRocks init]
    void spawnRockAt(const ax::Vec2& at0);  // -[FallingRocks spawnRockAt:]
    void killRock(ax::Node* rock0);         // -[FallingRocks killRock:]
    void loadCache();                       // -[FallingRocks loadCache]
    void unloadCache();                     // -[FallingRocks unloadCache]

protected:
    ax::SpriteBatchNode* _batchNode{nullptr};  // 0xec
    bool _usingIPad{};                         // 0xf0
};
}  // namespace mm
