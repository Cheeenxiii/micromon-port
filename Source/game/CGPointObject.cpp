#include "game/CGPointObject.h"

using namespace ax;

namespace mm
{
// PORT: -[CGPointObject initWithCGPoint:offset:]  @ 0x0002a814
bool CGPointObject::initWithCGPointOffset(const ax::Vec2& point0, const ax::Vec2& offset1)
{
    TODO_PORT();
    return {};
}

// PORT: +[CGPointObject pointWithCGPoint:offset:]  @ 0x0002a7c8
ax::Object* CGPointObject::pointWithCGPointOffset(const ax::Vec2& point0, const ax::Vec2& offset1)
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
