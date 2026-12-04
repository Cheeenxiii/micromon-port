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

    // The original is given a target and two selectors; here the screen passes what the Yes and No buttons do.
    bool initWithTextAndYesSelectorAndNoSelectorForTarget(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);  // -[MicroWheelPrompt initWithText:andYesSelector:andNoSelector:forTarget:]
    void loadPrompt();               // -[MicroWheelPrompt loadPrompt]

protected:
    std::function<void()> _selectorForYes{};  // 0xec
    std::function<void()> _selectorForNo{};   // 0xf0
    std::string _text{};                      // 0xf4
    bool _usingIPad{};                        // 0xfc
};
}  // namespace mm
