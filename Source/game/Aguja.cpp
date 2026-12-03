#include "game/Aguja.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Aguja initWithSprite:andAxis:andID:]  @ 0x000dbf90
bool Aguja::initWithSpriteAndAxisAndID(const std::string& file, const std::string& axis, int id)
{
    if (!Node::init())
        return false;
    _sprite = Sprite::create(file);
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
    _right = (axis == "Right");
    _myPos = "NONE";
    _moving = false;
    _number = id;
    _firstTime = true;
    _myAxis = axis;
    setAnchor();
    return true;
}

// PORT: -[Aguja setAnchor]  @ 0x000dc0d8
void Aguja::setAnchor()
{
    if (!_right)
        _sprite->setAnchorPoint(Vec2(0.05f, 0.5f));
    else
        _sprite->setAnchorPoint(Vec2(0.95f, 0.5f));
}

// PORT: -[Aguja rise]  @ 0x000dc128
void Aguja::rise()
{
    if (_lifted)
        return;
    _lifted = true;
    _moving = true;
    _sprite->runAction(Sequence::create(RotateTo::create(0.6f, _right ? 90.0f : -90.0f),
                                        CallFunc::create([this] { stopMoving(); }), nullptr));
}

// PORT: -[Aguja lower]  @ 0x000dc230
void Aguja::lower()
{
    if (!_lifted)
        return;
    _lifted = false;
    _moving = true;
    _sprite->runAction(Sequence::create(RotateTo::create(0.6f, 0.0f),
                                        CallFunc::create([this] { stopMoving(); }), nullptr));
}

// PORT: -[Aguja setAbove]  @ 0x000dc314
void Aguja::setAbove()
{
    Node* n = getParent();
    for (int i = 0; i < 3 && n; ++i)
        n = n->getParent();
    if (n)
        if (Node* layer = static_cast<Game*>(n)->interactiveLayer())
            layer->reorderChild(this, 10);
}

// PORT: -[Aguja setBelow]  @ 0x000dc368
void Aguja::setBelow()
{
    Node* n = getParent();
    for (int i = 0; i < 3 && n; ++i)
        n = n->getParent();
    if (n)
        if (Node* layer = static_cast<Game*>(n)->interactiveLayer())
            layer->reorderChild(this, -2);
}

// PORT: -[Aguja stopMoving]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Aguja::stopMoving()
{
  _moving = 0;
  return;
}

// PORT: -[Aguja updateWithPlayerPosition:]  @ 0x000dc3d4
void Aguja::updateWithPlayerPosition(const ax::Vec2& position0)
{
    float py = position0.y;
    if (_moving && !_firstTime)
        return;
    if (_firstTime)
    {
        _firstTime = false;
        if (getPositionY() <= py)
        {
            _myPos = "TOP";
            setAbove();
        }
        else
        {
            _myPos = "BOTTOM";
            setBelow();
        }
        return;
    }
    if (_myPos == "BOTTOM")
    {
        if (py < getPositionY())
            return;
        _myPos = "TOP";
        setAbove();
    }
    else if (_myPos == "TOP")
    {
        if (getPositionY() <= py)
            return;
        _myPos = "BOTTOM";
        setBelow();
    }
}

}  // namespace mm
