#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Sunburst : public ax::Layer
{
public:
    Sunburst()           = default;
    ~Sunburst() override = default;

    bool init() override;                  // -[Sunburst init]
    bool initWithScaling(float scaling0);  // -[Sunburst initWithScaling:]
    void loadSprite();                     // -[Sunburst loadSprite]
    ax::Node* getBase();                   // -[Sunburst getBase]

protected:
    ax::Sprite* _back{nullptr};   // 0xec
    ax::Sprite* _front{nullptr};  // 0xf0
    float _spriteScaling{};       // 0xf4
    ax::Node* _base{nullptr};     // 0xf8
};
}  // namespace mm
