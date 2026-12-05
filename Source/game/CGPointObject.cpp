#include "game/CGPointObject.h"

using namespace ax;

namespace mm
{
// PORT: -[CGPointObject initWithCGPoint:offset:]  @ 0x0002a814
bool CGPointObject::initWithCGPointOffset(const ax::Vec2& point0, const ax::Vec2& offset1)
{
    _ratio_  = point0;
    _offset_ = offset1;
    return true;
}

// PORT: +[CGPointObject pointWithCGPoint:offset:]  @ 0x0002a7c8
ax::Object* CGPointObject::pointWithCGPointOffset(const ax::Vec2& point0, const ax::Vec2& offset1)
{
    auto* p = new CGPointObject();
    p->initWithCGPointOffset(point0, offset1);
    p->autorelease();
    return p;
}

}  // namespace mm
