#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class DialogCommunicatorSprite : public ax::Layer
{
public:
    DialogCommunicatorSprite()           = default;
    ~DialogCommunicatorSprite() override = default;

    bool init() override;  // -[DialogCommunicatorSprite init]
    void load();           // -[DialogCommunicatorSprite load]
    void updateDots();     // -[DialogCommunicatorSprite updateDots]

protected:
    int _dotIndex{};                  // 0xec
    ax::Sprite* _phone{nullptr};      // 0xf0
    ax::Sprite* _box{nullptr};        // 0xf4
    ax::Sprite* _label{nullptr};      // 0xf8
    ax::Vector<ax::Sprite*> _dots{};  // 0xfc
    bool _usingIPad{};                // 0x100
};
}  // namespace mm
