#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelPrompt : public ax::Layer
{
public:
    MicroWheelPrompt()           = default;
    ~MicroWheelPrompt() override = default;

    bool initWithTextAndYesSelectorAndNoSelectorForTarget(
        const std::string& text0,
        SEL_NAME selector1,
        SEL_NAME selector2,
        const std::string& target3);  // -[MicroWheelPrompt initWithText:andYesSelector:andNoSelector:forTarget:]
    void loadPrompt();                // -[MicroWheelPrompt loadPrompt]

protected:
    SEL_NAME _selectorForYes{};  // 0xec
    SEL_NAME _selectorForNo{};   // 0xf0
    std::string _text{};         // 0xf4
    std::string _target{};       // 0xf8
    bool _usingIPad{};           // 0xfc
};
}  // namespace mm
