#include "game/Foam.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Foam initWithName:]  @ 0x000d97a8
bool Foam::initWithName(const std::string& name0)
{
    if (!Node::init())
        return false;
    _name   = name0;
    _top    = false;
    _sprite = nullptr;
    float a = (float)randomUniform(5);
    float b = (float)randomUniform(6);
    float c = (float)randomUniform(7);
    _speed  = (float)((double)a * 0.13 + 1.3 + (double)b * 0.08 + (double)c * -0.09);
    if (_speed < 1.3f)
        _speed = 1.3f;
    return true;
}

// PORT: -[Foam onEnter]  @ 0x000d9910
void Foam::onEnter()
{
    // Does not call the superclass onEnter, like the original.
    appear();
}

// PORT: -[Foam appear]  @ 0x000d9920
void Foam::appear()
{
    if (_sprite != nullptr)
        return;
    _sprite = spriteWithFrameName(_name);
    _sprite->setPosition(getPosition());
    Game* game             = static_cast<Game*>(getParent());
    SpriteBatchNode* batch = _top ? game->foamBatchTOP() : game->foamBatch();
    batch->addChild(_sprite, 0);
    _sprite->setOpacity(200);
    _sprite->setScale(0.8f);
    _sprite->runAction(RepeatForever::create(
        Sequence::create(FadeTo::create(_speed, 255), DelayTime::create(0.04f), FadeTo::create(_speed, 200), nullptr)));
    _sprite->runAction(RepeatForever::create(Sequence::create(ScaleTo::create(_speed, 1.05f), DelayTime::create(0.04f),
                                                              ScaleTo::create(_speed, 1.0f), nullptr)));
    _sprite->runAction(
        RepeatForever::create(Sequence::create(MoveBy::create(_speed, Vec2(0.0f, 3.0f)), DelayTime::create(0.04f),
                                               MoveBy::create(_speed, Vec2(0.0f, -3.0f)), nullptr)));
}

// PORT: -[Foam disappear]  @ 0x000d9c50
void Foam::disappear()
{
    if (_sprite == nullptr)
        return;
    _sprite->removeFromParentAndCleanup(true);
    _sprite = nullptr;
}

}  // namespace mm
