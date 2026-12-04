#include "game/RotatingWheelText.h"

#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[RotatingWheelText init]  @ 0x000b8e60
bool RotatingWheelText::init()
{
    if (!Layer::init())
        return false;
    const bool ipad = GameData::sharedData()->ipad();
    // Two lines of text scroll right to left along the bottom of the wheel screen, one after the other.
    _label1 = Label::createWithBMFont("Karnivore20White.fnt", "Try your luck! Spin the wheel!");
    _label1->setAnchorPoint(Vec2::ZERO);
    _label1->setPosition(Vec2(ipad ? 100.0f : 50.0f, ipad ? 4.0f : 2.0f));
    addChild(_label1, 2);
    _label2 = Label::createWithBMFont("Karnivore20White.fnt",
                                      "Your egg will have the maximum development rate and also the average level of "
                                      "your five strongest micromon!");
    _label2->setAnchorPoint(Vec2::ZERO);
    _label2->setPosition(Vec2(winSize().width + 10.0f, ipad ? 4.0f : 2.0f));
    addChild(_label2, 2);
    return true;
}

// PORT: -[RotatingWheelText move]  @ 0x000b9064
void RotatingWheelText::move()
{
    const bool ipad = GameData::sharedData()->ipad();
    _label1->setPosition(Vec2(_label1->getPosition().x - 2.0f, _label1->getPosition().y));
    _label2->setPosition(Vec2(_label2->getPosition().x - 2.0f, _label2->getPosition().y));
    // A line that has scrolled off the left edge goes back behind the other one.
    if (_label1->getPosition().x + _label1->getContentSize().width < 10.0f)
    {
        float x = _label2->getPosition().x + _label2->getContentSize().width + (ipad ? 300.0f : 150.0f);
        _label1->setPosition(Vec2(static_cast<float>(static_cast<int>(x)), _label1->getPosition().y));
    }
    if (_label2->getPosition().x + _label2->getContentSize().width < 10.0f)
        _label2->setPosition(Vec2(winSize().width + (ipad ? 20.0f : 10.0f), _label2->getPosition().y));
}

}  // namespace mm
