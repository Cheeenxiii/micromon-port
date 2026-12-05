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
                           const ax::Size& size1);           // -[ColoredSquareSprite initWithColor:size:]
    bool init() override;                                    // -[ColoredSquareSprite init]
    void setSize(const ax::Size& size0);                     // -[ColoredSquareSprite setSize:]
    void setContentSize(const ax::Size& size0) override;     // -[ColoredSquareSprite setContentSize:]
    void updateContentSize();                                // -[ColoredSquareSprite updateContentSize]
    void setColor(const ax::Color3B& color) override;        // -[ColoredSquareSprite setColor:]
    void setOpacity(uint8_t opacity) override;               // -[ColoredSquareSprite setOpacity:]
    bool containsPoint(const ax::Vec2& point0);              // -[ColoredSquareSprite containsPoint:]
    std::string description();                               // -[ColoredSquareSprite description]
    ax::Size size() const { return _size_; }                 // PORT: -[ColoredSquareSprite size] (generated)
    unsigned char opacity() const { return _opacity_; }      // PORT: -[ColoredSquareSprite opacity] (generated)
    ax::Color3B color() const { return _color_; }            // PORT: -[ColoredSquareSprite color] (generated)
    ax::BlendFunc blendFunc() const { return _blendFunc_; }  // PORT: -[ColoredSquareSprite blendFunc] (generated)
    void setBlendFunc(const ax::BlendFunc& v);               // -[ColoredSquareSprite setBlendFunc:]
    static ColoredSquareSprite* squareWithColorSize(
        const ax::Color4B& color0,
        const ax::Size& size1);  // +[ColoredSquareSprite squareWithColor:size:]

protected:
    ax::Size _size_{};               // 0xe8
    unsigned char _opacity_{};       // 0xf0
    ax::Color3B _color_{};           // 0xf1
    ax::Rect _squareVertices_;       // 0xf4, the 4 strip corners
    ax::BlendFunc _blendFunc_{};     // 0xf8
    ax::DrawNode* _canvas{nullptr};  // draws the strip the original submitted with glDrawArrays

    void redraw();
};
}  // namespace mm
