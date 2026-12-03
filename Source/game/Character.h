#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Character : public ax::Layer
{
public:
    Character()           = default;
    ~Character() override = default;

    bool init() override;                         // -[Character init]
    void changeDirection(int direction0);         // -[Character changeDirection:]
    ax::Rect getFrontRect();                      // -[Character getFrontRect]
    ax::Rect getFurtherFrontRect();               // -[Character getFurtherFrontRect]
    ax::Rect getCollisionRect();                  // -[Character getCollisionRect]
    std::string getOppositeDirection();           // -[Character getOppositeDirection]
    int direction() const { return _direction; }  // PORT: -[Character direction] (generated)
    void setDirection(int v) { _direction = v; }  // PORT: -[Character setDirection:] (generated)

protected:
    ax::SpriteBatchNode* _sheet{nullptr};  // 0xec
    ax::Sprite* _sprite{nullptr};          // 0xf0
    int _direction{};                      // 0xf4
};
}  // namespace mm
