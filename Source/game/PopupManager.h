#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PopupManager : public ax::Layer
{
public:
    PopupManager()           = default;
    ~PopupManager() override = default;

    bool init() override;                        // -[PopupManager init]
    void addWithText(const std::string& text0);  // -[PopupManager addWithText:]
    void showNextPopup();                        // -[PopupManager showNextPopup]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PopupManager ccTouchesEnded:withEvent:]
    bool active() const { return _active; }           // PORT: -[PopupManager active] (generated)
    void setActive(bool v) { _active = v; }           // PORT: -[PopupManager setActive:] (generated)

protected:
    ax::ValueVector _queue{};     // 0xec
    bool _active{};               // 0xf0
    ax::Sprite* _popup{nullptr};  // 0xf4
};
}  // namespace mm
