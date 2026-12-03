#include "game/MapBanner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MapBanner initWithFile:]  @ 0x001abf38
bool MapBanner::initWithFile(const std::string& file0)
{
    if (!ax::Layer::init())
        return false;
    _file      = file0;
    _usingIPad = GameData::sharedData()->ipad();
    loadSprite();
    return true;
}

// PORT: -[MapBanner loadSprite]  @ 0x001abfd8
void MapBanner::loadSprite()
{
    _spriteNew = ax::Sprite::create(_file);
    _spriteNew->setAnchorPoint(Vec2(1.0f, 0.5f));
    const Size ss = _spriteNew->getContentSize();
    // iPhone values (iPad doubles them)
    _spriteNew->setPosition(Vec2(winSize().width + ss.width + (_usingIPad ? 50.0f : 25.0f),
                                 winSize().height - (_usingIPad ? 80.0f : 40.0f)));
    addChild(_spriteNew, 0);
    _spriteNew->runAction(ax::Sequence::create(
        ax::DelayTime::create(0.7f),
        ax::MoveBy::create(0.2f, Vec2(-ss.width - (_usingIPad ? 40.0f : 20.0f), 0.0f)),
        ax::MoveBy::create(0.2f, Vec2(_usingIPad ? 50.0f : 25.0f, 0.0f)),
        ax::DelayTime::create(1.5f),
        ax::MoveBy::create(0.2f, Vec2(_usingIPad ? -50.0f : -25.0f, 0.0f)),
        ax::MoveBy::create(0.2f, Vec2(ss.width + (_usingIPad ? 50.0f : 25.0f), 0.0f)),
        ax::FadeOut::create(0.5f),
        ax::CallFunc::create([this] { killSprite(); }), nullptr));
}

// PORT: -[MapBanner getSprite]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Sprite* MapBanner::getSprite()
{
  return _spriteNew;
}

// PORT: -[MapBanner killSprite]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MapBanner::killSprite()
{
  this->unschedule("killSprite");
  (_spriteNew)->removeFromParentAndCleanup(1);
  return;
}

}  // namespace mm
