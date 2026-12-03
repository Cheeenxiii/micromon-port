#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WalkSmokeEmitter : public ax::Node
{
public:
    WalkSmokeEmitter()           = default;
    ~WalkSmokeEmitter() override = default;

    bool init() override;                  // -[WalkSmokeEmitter init]
    void loadCache();                      // -[WalkSmokeEmitter loadCache]
    void spawn();                          // -[WalkSmokeEmitter spawn]
    void killSprite(ax::Object* sprite0);  // -[WalkSmokeEmitter killSprite:]

protected:
    ax::SpriteBatchNode* _batchNode{nullptr};  // 0xe8
};
}  // namespace mm
