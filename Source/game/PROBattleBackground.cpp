#include "game/PROBattleBackground.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBackground initWithFile:]  @ 0x0010c900
bool PROBattleBackground::initWithFile(const std::string& file0)
{
    if (!ax::Node::init())
        return false;
    {
        auto IVar2 = GameData::sharedData();
        auto cVar1 = (IVar2)->ipad();
        _usingIPad = cVar1;
        this->loadSpriteWithFile(file0);
    }
    return true;
}

// PORT: -[PROBattleBackground loadSpriteWithFile:]  @ 0x0010c984
void PROBattleBackground::loadSpriteWithFile(const std::string& file0)
{
    if (_sprite)
        _sprite->removeFromParentAndCleanup(true);
    _sprite = Sprite::create(file0);
    _sprite->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_sprite, 0);
    // The backdrop is only needed while the battle lasts, so it is dropped from the cache once it is on screen.
    Director::getInstance()->getTextureCache()->removeTextureForKey(file0);
    if (_usingIPad)
        _sprite->setScale(1.2f);
}

// PORT: -[PROBattleBackground triggerSpriteMovement]  @ 0x0010caf8
void PROBattleBackground::triggerSpriteMovement()
{
    // Slow drifting loop that ends back at the centre of the screen.
    auto seq = Sequence::create(MoveBy::create(1.65f, Vec2(85.0f, 25.0f)), MoveBy::create(1.45f, Vec2(-30.0f, -25.0f)),
                                MoveBy::create(1.7f, Vec2(45.0f, -20.0f)), MoveBy::create(1.45f, Vec2(-30.0f, 35.0f)),
                                MoveTo::create(1.35f, Vec2(240.0f, 160.0f)), nullptr);
    _sprite->runAction(RepeatForever::create(seq));
}

}  // namespace mm
