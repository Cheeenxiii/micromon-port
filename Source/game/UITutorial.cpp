#include "game/UITutorial.h"

using namespace ax;

namespace mm
{
// PORT: -[UITutorial initWithMode:]  @ 0x001ab1e8
bool UITutorial::initWithMode(const std::string& mode0)
{
    TODO_PORT(); return {};
}

// PORT: -[UITutorial displayArrow]  @ 0x001ab2b0
void UITutorial::displayArrow()
{
    TODO_PORT();
}

// PORT: -[UITutorial arrowPosition]  @ 0x001ab4c0
ax::Vec2 UITutorial::arrowPosition()
{
    TODO_PORT(); return {};
}

// PORT: -[UITutorial repeatAction]  @ 0x001ab7dc
ax::Object* UITutorial::repeatAction()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[UITutorial ccTouchesEnded:withEvent:]  @ 0x001ab968
void UITutorial::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[UITutorial dismiss]  @ 0x001abacc
void UITutorial::dismiss()
{
    TODO_PORT();
}

}  // namespace mm
