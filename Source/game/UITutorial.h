#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class UITutorial : public ax::Layer
{
public:
    UITutorial()           = default;
    ~UITutorial() override = default;

    bool initWithMode(const std::string& mode0);  // -[UITutorial initWithMode:]
    void displayArrow();                          // -[UITutorial displayArrow]
    ax::Vec2 arrowPosition();                     // -[UITutorial arrowPosition]
    ax::Action* repeatAction();                   // -[UITutorial repeatAction]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[UITutorial ccTouchesEnded:withEvent:]
    void dismiss();                                   // -[UITutorial dismiss]

protected:
    std::string _mode{};        // 0xec
    ax::Sprite* _tap{nullptr};  // 0xf0
    bool _dismissing{};         // 0xf4
    bool _usingIPad{};          // 0xf5
};
}  // namespace mm
