#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SystemPrompt : public ax::Layer
{
public:
    SystemPrompt()           = default;
    ~SystemPrompt() override = default;

    bool initWithTextAndDarkScreen(const std::string& text0,
                                   bool screen1);  // -[SystemPrompt initWithText:andDarkScreen:]
    void loadDarkness();                           // -[SystemPrompt loadDarkness]
    void loadDialog();                             // -[SystemPrompt loadDialog]

protected:
    std::string _text{};  // 0xec
};
}  // namespace mm
