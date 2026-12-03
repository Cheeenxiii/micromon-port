#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ChaosLayer : public ax::Layer
{
public:
    ChaosLayer()           = default;
    ~ChaosLayer() override = default;

    bool init() override;    // -[ChaosLayer init]
    void loadBlack();        // -[ChaosLayer loadBlack]
    void loadSprite();       // -[ChaosLayer loadSprite]
    void nextSprite();       // -[ChaosLayer nextSprite]
    void shakeSprite();      // -[ChaosLayer shakeSprite]
    void fadingSpriteOut();  // -[ChaosLayer fadingSpriteOut]
    void finish();           // -[ChaosLayer finish]

protected:
    int _index{};                  // 0xec
    ax::Sprite* _black{nullptr};   // 0xf0
    ax::Sprite* _sprite{nullptr};  // 0xf4
    bool _usingIPad{};             // 0xf8
};
}  // namespace mm
