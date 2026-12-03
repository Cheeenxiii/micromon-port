#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class NameSelection : public ax::Layer
{
public:
    NameSelection()           = default;
    ~NameSelection() override = default;

    bool init() override;     // -[NameSelection init]
    void loadBackground();    // -[NameSelection loadBackground]
    void loadTextField();     // -[NameSelection loadTextField]
    void loadButton();        // -[NameSelection loadButton]
    std::string textField();  // -[NameSelection textField]
    void buttonPressed();     // -[NameSelection buttonPressed]

protected:
    ax::Sprite* _box{nullptr};           // 0xec
    ax::Node* /*CCTextField*/ _field{};  // 0xf0
};
}  // namespace mm
