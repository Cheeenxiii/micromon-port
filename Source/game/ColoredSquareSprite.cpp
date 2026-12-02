#include "game/ColoredSquareSprite.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ColoredSquareSprite initWithColor:size:]  @ 0x000b14a8
bool ColoredSquareSprite::initWithColorSize(const ax::Color4B& color0, const ax::Size& size1)
{
    TODO_PORT(); return {};
}

// PORT: -[ColoredSquareSprite init]  @ 0x000b1548
bool ColoredSquareSprite::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[ColoredSquareSprite setContentSize:]  @ 0x000b1700
void ColoredSquareSprite::setContentSize(const ax::Size& size0)
{
    TODO_PORT();
}

// PORT: -[ColoredSquareSprite updateContentSize]  @ 0x000b1710
void ColoredSquareSprite::updateContentSize()
{
    TODO_PORT();
}

// PORT: -[ColoredSquareSprite setColor:]  @ 0x000b1860
void ColoredSquareSprite::setColor(const ax::Color3B& color)
{
    TODO_PORT();
    ax::Node::setColor(color);
}

// PORT: -[ColoredSquareSprite setOpacity:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ColoredSquareSprite::setOpacity(uint8_t opacity)
{
  _opacity_ = opacity;
  this->updateColor();
  return;
}

// PORT: -[ColoredSquareSprite containsPoint:]  @ 0x000b1898
bool ColoredSquareSprite::containsPoint(const ax::Vec2& point0)
{
    TODO_PORT(); return {};
}

// PORT: +[ColoredSquareSprite squareWithColor:size:]  @ 0x000b1460
ax::Object* ColoredSquareSprite::squareWithColorSize(const ax::Color4B& color0, const ax::Size& size1)
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
