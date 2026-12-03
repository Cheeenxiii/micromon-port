#pragma once
// Input abstraction. Game code reads actions from here, never raw touches or
// keys, so other input sources (gamepad, PC keyboard) can be added later.
//
// The joystick part mirrors the SneakyJoystick API the original game used
// (isActive, degrees snapped to 8 directions), so translated code reads the
// same way.

#include "axmol.h"

namespace mm
{
class Input
{
public:
    static Input& shared();

    // Joystick (touch stick or keyboard arrows).
    bool joystickActive() const { return _touchActive || _keyMask != 0; }
    // Direction in degrees, counter-clockwise from right, snapped to 0,45,...,315.
    int joystickDegrees() const;

    // "Run"/action button (touch button or Shift key).
    bool runHeld() const { return _runTouch || _runKey; }

    // Fed by the input sources.
    void setTouchStick(bool active, int degrees);
    void setRunTouch(bool held) { _runTouch = held; }

    // Keyboard handling (desktop). Attach once to a node that lives as long as the game.
    void attachKeyboard(ax::Node* owner);

private:
    enum Key : unsigned
    {
        kLeft  = 1,
        kRight = 2,
        kUp    = 4,
        kDown  = 8,
    };
    bool _touchActive = false;
    int _touchDegrees = 0;
    unsigned _keyMask = 0;
    bool _runTouch    = false;
    bool _runKey      = false;
};

// Snaps an angle in degrees to the nearest of 8 directions (0..315).
int snapDegrees8(float degrees);
}  // namespace mm
