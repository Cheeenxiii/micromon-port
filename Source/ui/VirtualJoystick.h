#pragma once
// Floating touch joystick, replacing SneakyJoystick + SneakyJoystickSkinnedBase.
//
// Matches the original setup in -[Game createJoystick]: hidden until touched,
// appears under the finger, 128x128 point area, background at opacity 125,
// skinned with JoystickBase.png / JoystickButton.png, with the game's spinning
// JoystickRing.png around the stick. Output goes to mm::Input.

#include "axmol.h"

namespace mm
{
class VirtualJoystick : public ax::Node
{
public:
    static VirtualJoystick* create();
    bool init() override;

    // Touches that start in this screen region (in node space of the parent) control the stick.
    void setActiveArea(const ax::Rect& area) { _activeArea = area; }

private:
    void begin(const ax::Vec2& p);
    void move(const ax::Vec2& p);
    void end();

    ax::Sprite* _base  = nullptr;
    ax::Sprite* _thumb = nullptr;
    ax::Sprite* _ring  = nullptr;
    ax::Rect _activeArea;
    ax::Vec2 _center;
    int _touchId                       = -1;
    static constexpr float kRadius     = 64.0f;  // initWithRect:{0,0,128,128}
    static constexpr float kDeadRadius = 8.0f;
};
}  // namespace mm
