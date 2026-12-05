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
    if (!this->init())
        return false;
    setRadius(radius1);
    _color_   = Color3B(color0.r, color0.g, color0.b);
    _opacity_ = color0.a;
    redraw();
    return true;
}

// PORT: -[ColoredCircleSprite init]  @ 0x000b0f48
bool ColoredCircleSprite::init()
{
    if (!ax::Node::init())
        return false;
    _radius_          = 10.0f;
    _numberOfSegments = 36;
    _blendFunc_       = BlendFunc::ALPHA_PREMULTIPLIED;  // GL_ONE, GL_ONE_MINUS_SRC_ALPHA
    _color_           = Color3B(0, 0, 0);
    _opacity_         = 255;
    // Axmol: the original fills a triangle fan inside -draw; a DrawNode child does the same here.
    _canvas = DrawNode::create();
    // The vertices go to GL without the content scale, so they are pixels, not points.
    _canvas->setScale(1.0f / Director::getInstance()->getContentScaleFactor());
    addChild(_canvas, 0);
    setRadius(_radius_);
    return true;
}

// PORT: -[ColoredCircleSprite setRadius:]  @ 0x000b1048
void ColoredCircleSprite::setRadius(float v)
{
    _radius_ = v;
    // The original computes the vertices here around the node's current position, in the node's own
    // space, so a circle moved afterwards is drawn offset by its old position.
    _center = getPosition();
    updateContentSize();
    redraw();
}

// PORT: -[ColoredCircleSprite setContentSize:]  @ 0x000b1154
void ColoredCircleSprite::setContentSize(const ax::Size& size0)
{
    setRadius(size0.width * 0.5f);
}

// PORT: -[ColoredCircleSprite updateContentSize]  @ 0x000b1174
void ColoredCircleSprite::updateContentSize()
{
    // The original truncates the diameter to an int.
    const float d = static_cast<float>(static_cast<int>(_radius_ + _radius_));
    ax::Node::setContentSize(Size(d, d));
}

// PORT: -[ColoredCircleSprite setColor:]  @ 0x000b12d8
void ColoredCircleSprite::setColor(const ax::Color3B& color)
{
    _color_ = color;
    ax::Node::setColor(color);
    redraw();
}

// PORT: -[ColoredCircleSprite setOpacity:]  @ 0x000b12f0
void ColoredCircleSprite::setOpacity(uint8_t opacity)
{
    _opacity_ = opacity;
    ax::Node::setOpacity(opacity);
    redraw();
}

// PORT: -[ColoredCircleSprite containsPoint:]  @ 0x000b1310
bool ColoredCircleSprite::containsPoint(const ax::Vec2& point0)
{
    return point0.x * point0.x + point0.y * point0.y <= _radius_ * _radius_;
}

// PORT: -[ColoredCircleSprite setBlendFunc:]  @ 0x000b144c
void ColoredCircleSprite::setBlendFunc(const ax::BlendFunc& v)
{
    _blendFunc_ = v;
    redraw();
}

// PORT: +[ColoredCircleSprite circleWithColor:radius:]  @ 0x000b0e64
ColoredCircleSprite* ColoredCircleSprite::circleWithColorRadius(const ax::Color4B& color0, float radius1)
{
    return mm::create<ColoredCircleSprite>(
        [&](ColoredCircleSprite* o) { return o->initWithColorRadius(color0, radius1); });
}

// PORT: -[ColoredCircleSprite draw]  @ 0x000b11bc
// Redraws the filled circle (36-segment fan around the stored centre) with straight colour and alpha. With the default
// blend function the original drew with GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA (or no blending when fully opaque).
void ColoredCircleSprite::redraw()
{
    if (!_canvas)
        return;
    _canvas->clear();
    bool defaultBlend =
        _blendFunc_.src == BlendFunc::ALPHA_PREMULTIPLIED.src && _blendFunc_.dst == BlendFunc::ALPHA_PREMULTIPLIED.dst;
    _canvas->setBlendFunc(defaultBlend ? BlendFunc::ALPHA_NON_PREMULTIPLIED : _blendFunc_);
    if (_radius_ <= 0.0f)
        return;
    _canvas->drawSolidCircle(_center, _radius_, 0.0f, _numberOfSegments,
                             Color4F(_color_.r / 255.0f, _color_.g / 255.0f, _color_.b / 255.0f, _opacity_ / 255.0f));
}

// PORT: -[ColoredCircleSprite description]  @ 0x000b134c
std::string ColoredCircleSprite::description()
{
    return nsformat("<%@ = %8@ | Tag = %i | Color = %02X%02X%02X%02X | Radius = %1.2f>", "ColoredCircleSprite",
                    nsformat("%x", static_cast<unsigned>(reinterpret_cast<uintptr_t>(this))), getTag(), _color_.r,
                    _color_.g, _color_.b, _opacity_, _radius_);
}

}  // namespace mm
