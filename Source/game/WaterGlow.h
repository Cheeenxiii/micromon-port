#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WaterGlow : public ax::Node
{
public:
    WaterGlow()           = default;
    ~WaterGlow() override = default;

    bool init() override;              // -[WaterGlow init]
    void loadInitialGlows();           // -[WaterGlow loadInitialGlows]
    void spawnGlow();                  // -[WaterGlow spawnGlow]
    void removeGlow(ax::Node* glow0);  // -[WaterGlow removeGlow:]
    ax::SpriteBatchNode* batchNode();  // -[WaterGlow batchNode]
    bool canSpawn();                   // -[WaterGlow canSpawn]

protected:
    int _maxGlows{};          // 0xe8
    int _minMovement{};       // 0xec
    int _movementVariance{};  // 0xf0
    bool _usingIPad{};        // 0xf4
};
}  // namespace mm
