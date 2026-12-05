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
    if (!this->init())
        return false;
    setSize(size1);
    _color_   = Color3B(color0.r, color0.g, color0.b);
    _opacity_ = color0.a;
    redraw();
    return true;
}

// PORT: -[ColoredSquareSprite init]  @ 0x000b1548
bool ColoredSquareSprite::init()
{
    if (!ax::Node::init())
        return false;
    _size_      = Size(10.0f, 10.0f);
    _blendFunc_ = BlendFunc::ALPHA_PREMULTIPLIED;  // GL_ONE, GL_ONE_MINUS_SRC_ALPHA
    _color_     = Color3B(0, 0, 0);
    _opacity_   = 255;
    // Axmol: the original fills a triangle strip inside -draw; a DrawNode child does the same here.
    _canvas = DrawNode::create();
    // The vertices go to GL without the content scale, so they are pixels, not points.
    _canvas->setScale(1.0f / Director::getInstance()->getContentScaleFactor());
    addChild(_canvas, 0);
    setSize(_size_);
    return true;
}

// PORT: -[ColoredSquareSprite setSize:]  @ 0x000b1634
void ColoredSquareSprite::setSize(const ax::Size& size0)
{
    _size_ = size0;
    // The corners are the node's current position plus or minus the full size, in the node's own
    // space: the square is twice the size and offset by the position it had when the size was set.
    const Vec2 p     = getPosition();
    _squareVertices_ = Rect(p.x - _size_.width, p.y - _size_.height, _size_.width * 2, _size_.height * 2);
    updateContentSize();
    redraw();
}

// PORT: -[ColoredSquareSprite setContentSize:]  @ 0x000b1700
void ColoredSquareSprite::setContentSize(const ax::Size& size0)
{
    setSize(size0);
}

// PORT: -[ColoredSquareSprite updateContentSize]  @ 0x000b1710
void ColoredSquareSprite::updateContentSize()
{
    ax::Node::setContentSize(_size_);
}

// PORT: -[ColoredSquareSprite setColor:]  @ 0x000b1860
void ColoredSquareSprite::setColor(const ax::Color3B& color)
{
    _color_ = color;
    redraw();
}

// PORT: -[ColoredSquareSprite setOpacity:]  @ 0x000b1878
void ColoredSquareSprite::setOpacity(uint8_t opacity)
{
    _opacity_ = opacity;
    // The original then sends -updateColor, which neither this class nor CCNode implements.
    redraw();
}

// PORT: -[ColoredSquareSprite containsPoint:]  @ 0x000b1898
bool ColoredSquareSprite::containsPoint(const ax::Vec2& point0)
{
    return getBoundingBox().containsPoint(point0);
}

// PORT: -[ColoredSquareSprite setBlendFunc:]  @ 0x000b19f4
void ColoredSquareSprite::setBlendFunc(const ax::BlendFunc& v)
{
    _blendFunc_ = v;
    redraw();
}

// PORT: -[ColoredSquareSprite description]  @ 0x000b18dc
std::string ColoredSquareSprite::description()
{
    return nsformat("<%@ = %8@ | Tag = %i | Color = %02X%02X%02X%02X | Size = %f,%f>", "ColoredSquareSprite",
                    nsformat("%x", static_cast<unsigned>(reinterpret_cast<uintptr_t>(this))), getTag(), _color_.r,
                    _color_.g, _color_.b, _opacity_, _size_.width, _size_.height);
}

// PORT: +[ColoredSquareSprite squareWithColor:size:]  @ 0x000b1460
ColoredSquareSprite* ColoredSquareSprite::squareWithColorSize(const ax::Color4B& color0, const ax::Size& size1)
{
    return mm::create<ColoredSquareSprite>([&](ColoredSquareSprite* o) { return o->initWithColorSize(color0, size1); });
}

// PORT: -[ColoredSquareSprite draw]  @ 0x000b1750
// Redraws the square with straight colour and alpha. With the default blend function the original drew
// with GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, or no blending when fully opaque.
void ColoredSquareSprite::redraw()
{
    if (!_canvas)
        return;
    _canvas->clear();
    bool defaultBlend =
        _blendFunc_.src == BlendFunc::ALPHA_PREMULTIPLIED.src && _blendFunc_.dst == BlendFunc::ALPHA_PREMULTIPLIED.dst;
    _canvas->setBlendFunc(defaultBlend ? BlendFunc::ALPHA_NON_PREMULTIPLIED : _blendFunc_);
    const Rect& r = _squareVertices_;
    _canvas->drawSolidRect(r.origin, Vec2(r.getMaxX(), r.getMaxY()),
                           Color4F(_color_.r / 255.0f, _color_.g / 255.0f, _color_.b / 255.0f, _opacity_ / 255.0f));
}

}  // namespace mm
