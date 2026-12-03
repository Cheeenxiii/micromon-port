#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ColoredCircleSprite : public ax::Node
{
public:
    ColoredCircleSprite()           = default;
    ~ColoredCircleSprite() override = default;

    bool initWithColorRadius(const ax::Color4B& color0, float radius1);  // -[ColoredCircleSprite initWithColor:radius:]
    bool init() override;                                                // -[ColoredCircleSprite init]
    void setRadius(float v) { _radius_ = v; }             // PORT: -[ColoredCircleSprite setRadius:] (generated)
    void setContentSize(const ax::Size& size0) override;  // -[ColoredCircleSprite setContentSize:]
    void updateContentSize();                             // -[ColoredCircleSprite updateContentSize]
    void setColor(const ax::Color3B& color) override;     // -[ColoredCircleSprite setColor:]
    void setOpacity(uint8_t opacity) override;            // -[ColoredCircleSprite setOpacity:]
    bool containsPoint(const ax::Vec2& point0);           // -[ColoredCircleSprite containsPoint:]
    float radius() const { return _radius_; }             // PORT: -[ColoredCircleSprite radius] (generated)
    unsigned char opacity() const { return _opacity_; }   // PORT: -[ColoredCircleSprite opacity] (generated)
    ax::Color3B color() const { return _color_; }         // PORT: -[ColoredCircleSprite color] (generated)
    ax::Value /*struct*/ blendFunc() const
    {
        return _blendFunc_;
    }  // PORT: -[ColoredCircleSprite blendFunc] (generated)
    void setBlendFunc(ax::Value /*struct*/ v)
    {
        _blendFunc_ = v;
    }  // PORT: -[ColoredCircleSprite setBlendFunc:] (generated)
    static ColoredCircleSprite* circleWithColorRadius(const ax::Color4B& color0,
                                                      float radius1);  // +[ColoredCircleSprite circleWithColor:radius:]

protected:
    float _radius_{};                    // 0xe8
    unsigned char _opacity_{};           // 0xec
    ax::Color3B _color_{};               // 0xed
    unsigned int _numberOfSegments{};    // 0xf0
    void* _circleVertices_{nullptr};     // 0xf4
    ax::Value /*struct*/ _blendFunc_{};  // 0xf8
};
}  // namespace mm
