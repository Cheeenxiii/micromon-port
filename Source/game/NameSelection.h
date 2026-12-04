#pragma once

#include "core/Compat.h"
#include "core/TextField.h"
#include "game/Forward.h"

namespace mm
{
class NameSelection : public ax::Layer
{
public:
    NameSelection()           = default;
    ~NameSelection() override = default;

    bool init() override;    // -[NameSelection init]
    void loadBackground();   // -[NameSelection loadBackground]
    void loadTextField();    // -[NameSelection loadTextField]
    void loadButton();       // -[NameSelection loadButton]
    TextField* textField();  // -[NameSelection textField]
    void buttonPressed();    // -[NameSelection buttonPressed]

protected:
    ax::Sprite* _box{nullptr};  // 0xec
    TextField* _field{};        // 0xf0
};
}  // namespace mm
