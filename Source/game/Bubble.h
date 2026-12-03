#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Bubble : public ax::Node
{
public:
    Bubble()           = default;
    ~Bubble() override = default;

    bool initWithType(const std::string& type0);  // -[Bubble initWithType:]
    ax::Sprite* getSprite();                      // -[Bubble getSprite]
    void loadSprite();                            // -[Bubble loadSprite]
    void kill();                                  // -[Bubble kill]

protected:
    std::string _type{};           // 0xe8
    ax::Sprite* _sprite{nullptr};  // 0xec
};
}  // namespace mm
