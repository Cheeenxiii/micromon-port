#include "game/CircleBarSprite.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CircleBarSprite init]  @ 0x000e50d8
// Quirk kept: the game creates it with spriteWithFile:, which never runs init in cocos2d 1.x
// (so fill/radius stay 0 unless set by the caller).
bool CircleBarSprite::init()
{
    if (!ax::Sprite::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    _fill      = 0x168;
    _radius    = _usingIPad ? 0x1e : 0xf;
    return true;
}

}  // namespace mm
