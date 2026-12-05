#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class FogTerrain : public ax::Layer
{
public:
    FogTerrain()           = default;
    ~FogTerrain() override = default;

    bool init() override;                // -[FogTerrain init]
    void onEnter() override;             // -[FogTerrain onEnter]
    void spawnInitialFogs();             // -[FogTerrain spawnInitialFogs]
    void updateFogsZ();                  // -[FogTerrain updateFogsZ]
    void updateWind();                   // -[FogTerrain updateWind]
    void moveBy(const ax::Vec2& by0);    // -[FogTerrain moveBy:]
    ax::SpriteBatchNode* topBatch();     // -[FogTerrain topBatch]
    ax::SpriteBatchNode* bottomBatch();  // -[FogTerrain bottomBatch]

protected:
    ax::Vector<ax::Sprite*> _fogs;  // 0xec
};
}  // namespace mm
