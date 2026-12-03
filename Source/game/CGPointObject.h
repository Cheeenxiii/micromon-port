#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CGPointObject : public ax::Object
{
public:
    CGPointObject()           = default;
    ~CGPointObject() override = default;

    bool initWithCGPointOffset(const ax::Vec2& point0,
                               const ax::Vec2& offset1);  // -[CGPointObject initWithCGPoint:offset:]
    ax::Vec2 ratio() const { return _ratio_; }            // PORT: -[CGPointObject ratio] (generated)
    void setRatio(const ax::Vec2& v) { _ratio_ = v; }     // PORT: -[CGPointObject setRatio:] (generated)
    ax::Vec2 offset() const { return _offset_; }          // PORT: -[CGPointObject offset] (generated)
    void setOffset(const ax::Vec2& v) { _offset_ = v; }   // PORT: -[CGPointObject setOffset:] (generated)
    ax::Node* child() const { return _child_; }           // PORT: -[CGPointObject child] (generated)
    void setChild(ax::Node* v) { _child_ = v; }           // PORT: -[CGPointObject setChild:] (generated)
    static ax::Object* pointWithCGPointOffset(const ax::Vec2& point0,
                                              const ax::Vec2& offset1);  // +[CGPointObject pointWithCGPoint:offset:]

protected:
    ax::Vec2 _ratio_{};          // 0x4
    ax::Vec2 _offset_{};         // 0xc
    ax::Node* _child_{nullptr};  // 0x14
};
}  // namespace mm
