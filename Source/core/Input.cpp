#include "core/Input.h"

#include <cmath>

using namespace ax;

namespace mm
{
Input& Input::shared()
{
    static Input instance;
    return instance;
}

int snapDegrees8(float degrees)
{
    float d = std::fmod(degrees, 360.0f);
    if (d < 0)
        d += 360.0f;
    int snapped = static_cast<int>(std::lround(d / 45.0f)) * 45;
    return snapped % 360;
}

int Input::joystickDegrees() const
{
    if (_touchActive)
        return _touchDegrees;
    int dx = ((_keyMask & kRight) ? 1 : 0) - ((_keyMask & kLeft) ? 1 : 0);
    int dy = ((_keyMask & kUp) ? 1 : 0) - ((_keyMask & kDown) ? 1 : 0);
    if (dx == 0 && dy == 0)
        return 0;
    return snapDegrees8(std::atan2(static_cast<float>(dy), static_cast<float>(dx)) * 180.0f / static_cast<float>(M_PI));
}

void Input::setTouchStick(bool active, int degrees)
{
    _touchActive  = active;
    _touchDegrees = degrees;
}

void Input::attachKeyboard(Node* owner)
{
    auto* listener = EventListenerKeyboard::create();
    auto keyBit    = [](EventKeyboard::KeyCode code) -> unsigned {
        switch (code)
        {
        case EventKeyboard::KeyCode::KEY_LEFT_ARROW:
        case EventKeyboard::KeyCode::KEY_A:
            return kLeft;
        case EventKeyboard::KeyCode::KEY_RIGHT_ARROW:
        case EventKeyboard::KeyCode::KEY_D:
            return kRight;
        case EventKeyboard::KeyCode::KEY_UP_ARROW:
        case EventKeyboard::KeyCode::KEY_W:
            return kUp;
        case EventKeyboard::KeyCode::KEY_DOWN_ARROW:
        case EventKeyboard::KeyCode::KEY_S:
            return kDown;
        default:
            return 0;
        }
    };
    listener->onKeyPressed = [this, keyBit](EventKeyboard::KeyCode code, Event*) {
        _keyMask |= keyBit(code);
        if (code == EventKeyboard::KeyCode::KEY_LEFT_SHIFT || code == EventKeyboard::KeyCode::KEY_RIGHT_SHIFT)
            _runKey = true;
    };
    listener->onKeyReleased = [this, keyBit](EventKeyboard::KeyCode code, Event*) {
        _keyMask &= ~keyBit(code);
        if (code == EventKeyboard::KeyCode::KEY_LEFT_SHIFT || code == EventKeyboard::KeyCode::KEY_RIGHT_SHIFT)
            _runKey = false;
    };
    owner->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, owner);
}
}  // namespace mm
