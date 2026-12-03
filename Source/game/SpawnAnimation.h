#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SpawnAnimation : public ax::Layer
{
public:
    SpawnAnimation()           = default;
    ~SpawnAnimation() override = default;

    bool init() override;    // -[SpawnAnimation init]
    bool initForPowerRay();  // -[SpawnAnimation initForPowerRay]
    void loadTextures();     // -[SpawnAnimation loadTextures]
    void loadBody();         // -[SpawnAnimation loadBody]
    ax::Sprite* getBody();   // -[SpawnAnimation getBody]
    void start();            // -[SpawnAnimation start]
    void step();             // -[SpawnAnimation step]
    bool isFinished();       // -[SpawnAnimation isFinished]

protected:
    // The original retains GameData's shared array (so loadTextures also mutates it); GameData outlives this layer.
    ax::Vector<ax::Texture2D*>* _textures{nullptr};  // 0xec
    ax::Sprite* _body{nullptr};                      // 0xf0
    int _frameIndex{};                               // 0xf4
    bool _finished{};                                // 0xf8
    bool _powerRay{};                                // 0xf9
};
}  // namespace mm
