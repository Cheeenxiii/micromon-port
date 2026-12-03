#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleBackground : public ax::Node
{
public:
    PROBattleBackground()           = default;
    ~PROBattleBackground() override = default;

    bool initWithFile(const std::string& file0);        // -[PROBattleBackground initWithFile:]
    void loadSpriteWithFile(const std::string& file0);  // -[PROBattleBackground loadSpriteWithFile:]
    void triggerSpriteMovement();                       // -[PROBattleBackground triggerSpriteMovement]

protected:
    ax::Sprite* _sprite{nullptr};  // 0xe8
    bool _usingIPad{};             // 0xec
};
}  // namespace mm
