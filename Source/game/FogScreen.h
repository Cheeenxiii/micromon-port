#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class FogScreen : public ax::Layer
{
public:
    FogScreen()           = default;
    ~FogScreen() override = default;

    bool init() override;  // -[FogScreen init]
    void loadFog();        // -[FogScreen loadFog]
    void updateFog();      // -[FogScreen updateFog]
    void reduceFog();      // -[FogScreen reduceFog]

protected:
    bool _usingIPad{};          // 0xea
    ax::Sprite* _fog{nullptr};  // 0xec
};
}  // namespace mm
