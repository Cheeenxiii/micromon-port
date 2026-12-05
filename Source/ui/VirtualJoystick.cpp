#include "ui/VirtualJoystick.h"

#include "core/Input.h"

#include <cmath>

using namespace ax;

namespace mm
{
VirtualJoystick* VirtualJoystick::create()
{
    auto* j = new VirtualJoystick();
    if (j->init())
    {
        j->autorelease();
        return j;
    }
    delete j;
    return nullptr;
}

bool VirtualJoystick::init()
{
    if (!Node::init())
        return false;
    _base  = Sprite::create("JoystickBase.png");
    _thumb = Sprite::create("JoystickButton.png");
    if (_base)
    {
        _base->setOpacity(125);
        addChild(_base);
    }
    if (_thumb)
        addChild(_thumb, 1);
    // The game's own copy of SneakyJoystick adds a ring around the stick (-[SneakyJoystick initWithRect:]):
    // hidden and shrunk until a touch starts.
    _ring = Sprite::create("JoystickRing.png");
    if (_ring)
    {
        _ring->setOpacity(0);
        _ring->setScale(0.01f);
        addChild(_ring, 100);
    }
    setVisible(false);

    auto* listener           = EventListenerTouchAllAtOnce::create();
    listener->onTouchesBegan = [this](const std::vector<Touch*>& touches, Event*) {
        for (auto* t : touches)
        {
            Vec2 p = getParent()->convertToNodeSpace(t->getLocation());
            if (_touchId < 0 && _activeArea.containsPoint(p))
            {
                _touchId = t->getID();
                begin(p);
            }
        }
    };
    listener->onTouchesMoved = [this](const std::vector<Touch*>& touches, Event*) {
        for (auto* t : touches)
            if (t->getID() == _touchId)
                move(getParent()->convertToNodeSpace(t->getLocation()));
    };
    auto ended = [this](const std::vector<Touch*>& touches, Event*) {
        for (auto* t : touches)
            if (t->getID() == _touchId)
                end();
    };
    listener->onTouchesEnded     = ended;
    listener->onTouchesCancelled = ended;
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    return true;
}

void VirtualJoystick::begin(const Vec2& p)
{
    _center = p;
    setPosition(p);
    if (_thumb)
        _thumb->setPosition(Vec2::ZERO);
    // -[SneakyJoystick ccTouchBegan:withEvent:]: the ring grows to 1.2 and fades in over 0.25 s, then turns
    // once every 5.5 s. The original never stops the ring's actions, so every touch adds another rotation.
    if (_ring)
    {
        _ring->setPosition(Vec2::ZERO);
        _ring->setOpacity(0);
        _ring->setScale(0.01f);
        _ring->runAction(ScaleTo::create(0.25f, 1.2f));
        _ring->runAction(FadeIn::create(0.25f));
        _ring->runAction(RepeatForever::create(RotateBy::create(5.5f, 360.0f)));
    }
    setVisible(true);
    Input::shared().setTouchStick(false, 0);
}

void VirtualJoystick::move(const Vec2& p)
{
    Vec2 d     = p - _center;
    float dist = d.length();
    if (dist > kRadius)
        d = d * (kRadius / dist);
    if (_thumb)
        _thumb->setPosition(d);
    if (dist < kDeadRadius)
    {
        Input::shared().setTouchStick(false, 0);
        return;
    }
    float deg = std::atan2(d.y, d.x) * 180.0f / static_cast<float>(M_PI);
    Input::shared().setTouchStick(true, snapDegrees8(deg));
}

void VirtualJoystick::end()
{
    _touchId = -1;
    setVisible(false);
    Input::shared().setTouchStick(false, 0);
}
}  // namespace mm
