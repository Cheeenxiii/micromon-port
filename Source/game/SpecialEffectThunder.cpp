#include "game/SpecialEffectThunder.h"

using namespace ax;

namespace mm
{
// PORT: -[SpecialEffectThunder initWithFile:withInterval:andSpeed:]  @ 0x000d9658
bool SpecialEffectThunder::initWithFileWithIntervalAndSpeed(const std::string& file0, float interval1, float speed2)
{
    if (!Node::init())
        return false;
    _sprite   = nullptr;
    _file     = file0;
    _interval = interval1;  // stored, never read in the original
    _speed    = speed2;     // stored, never read in the original
    createSprite();
    return true;
}

// PORT: -[SpecialEffectThunder createSprite]  @ 0x000d96f0
void SpecialEffectThunder::createSprite()
{
    if (_sprite)
        return;
    _sprite = Sprite::create(_file);
    if (!_sprite)
        return;
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
}

// PORT: -[SpecialEffectThunder killSprite]  @ 0x000d9774
void SpecialEffectThunder::killSprite()
{
    if (_sprite)
        removeChild(_sprite, true);
    _sprite = nullptr;
}

}  // namespace mm
