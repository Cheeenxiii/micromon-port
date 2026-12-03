#include "game/ColoredCircleSprite.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ColoredCircleSprite initWithColor:radius:]  @ 0x000b0ea4
bool ColoredCircleSprite::initWithColorRadius(const ax::Color4B& color0, float radius1)
{
    TODO_PORT(); return {};
}

// PORT: -[ColoredCircleSprite init]  @ 0x000b0f48
bool ColoredCircleSprite::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[ColoredCircleSprite setContentSize:]  @ 0x000b1154
void ColoredCircleSprite::setContentSize(const ax::Size& size0)
{
    TODO_PORT();
}

// PORT: -[ColoredCircleSprite updateContentSize]  @ 0x000b1174
void ColoredCircleSprite::updateContentSize()
{
    TODO_PORT();
}

// PORT: -[ColoredCircleSprite setColor:]  @ 0x000b12d8
void ColoredCircleSprite::setColor(const ax::Color3B& color)
{
    TODO_PORT();
    ax::Node::setColor(color);
}

// PORT: -[ColoredCircleSprite setOpacity:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ColoredCircleSprite::setOpacity(uint8_t opacity)
{
  _opacity_ = opacity;
  this->updateColor();
  return;
}

// PORT: -[ColoredCircleSprite containsPoint:]  @ 0x000b1310
bool ColoredCircleSprite::containsPoint(const ax::Vec2& point0)
{
    TODO_PORT(); return {};
}

// PORT: +[ColoredCircleSprite circleWithColor:radius:]  @ 0x000b0e64
ColoredCircleSprite* ColoredCircleSprite::circleWithColorRadius(const ax::Color4B& color0, float radius1)
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
