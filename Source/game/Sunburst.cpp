#include "game/Sunburst.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Sunburst init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool Sunburst::init()
{
  if (!ax::Layer::init())
    return false;
  {
    _spriteScaling = 0.75f;
    this->loadSprite();
  }
  return true;
}

// PORT: -[Sunburst initWithScaling:]  @ 0x001c1d48
bool Sunburst::initWithScaling(float scaling0)
{
    if (!ax::Layer::init())
        return false;
    _spriteScaling = scaling0;
    loadSprite();
    return true;
}

// PORT: -[Sunburst loadSprite]  @ 0x001c1da8
void Sunburst::loadSprite()
{
    ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);  // cocos2d format 1
    _base  = Node::create();
    _back  = Sprite::create("Sunburst1.png");
    _front = Sprite::create("Sunburst2.png");
    _back->runAction(RepeatForever::create(RotateBy::create(4.8f, 360.0f)));
    _front->runAction(RepeatForever::create(RotateBy::create(6.5f, 360.0f)));
    _base->addChild(_back, 0);
    _base->addChild(_front, 1);
    _front->setScale(_spriteScaling);
    _back->setScale(_spriteScaling);
    _base->setPosition(Vec2::ZERO);
    addChild(_base, 0);
    if (GameData::sharedData()->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);  // cocos2d format 7
}

// PORT: -[Sunburst getBase]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Node* Sunburst::getBase()
{
  return _base;
}

}  // namespace mm
