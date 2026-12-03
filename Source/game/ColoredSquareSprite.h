#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ColoredSquareSprite : public ax::Node
{
public:
    ColoredSquareSprite()           = default;
    ~ColoredSquareSprite() override = default;

    bool initWithColorSize(const ax::Color4B& color0,
                           const ax::Size& size1);        // -[ColoredSquareSprite initWithColor:size:]
    bool init() override;                                 // -[ColoredSquareSprite init]
    void setSize(const ax::Size& v) { _size_ = v; }       // PORT: -[ColoredSquareSprite setSize:] (generated)
    void setContentSize(const ax::Size& size0) override;  // -[ColoredSquareSprite setContentSize:]
    void updateContentSize();                             // -[ColoredSquareSprite updateContentSize]
    void setColor(const ax::Color3B& color) override;     // -[ColoredSquareSprite setColor:]
    void setOpacity(uint8_t opacity) override;            // -[ColoredSquareSprite setOpacity:]
    bool containsPoint(const ax::Vec2& point0);           // -[ColoredSquareSprite containsPoint:]
    ax::Size size() const { return _size_; }              // PORT: -[ColoredSquareSprite size] (generated)
    unsigned char opacity() const { return _opacity_; }   // PORT: -[ColoredSquareSprite opacity] (generated)
    ax::Color3B color() const { return _color_; }         // PORT: -[ColoredSquareSprite color] (generated)
    ax::Value /*struct*/ blendFunc() const
    {
        return _blendFunc_;
    }  // PORT: -[ColoredSquareSprite blendFunc] (generated)
    void setBlendFunc(ax::Value /*struct*/ v)
    {
        _blendFunc_ = v;
    }  // PORT: -[ColoredSquareSprite setBlendFunc:] (generated)
    static ax::Object* squareWithColorSize(const ax::Color4B& color0,
                                           const ax::Size& size1);  // +[ColoredSquareSprite squareWithColor:size:]

protected:
    ax::Size _size_{};                   // 0xe8
    unsigned char _opacity_{};           // 0xf0
    ax::Color3B _color_{};               // 0xf1
    void* _squareVertices_{nullptr};     // 0xf4
    ax::Value /*struct*/ _blendFunc_{};  // 0xf8
};
}  // namespace mm
