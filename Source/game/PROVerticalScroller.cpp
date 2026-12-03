#include "game/PROVerticalScroller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROVerticalScroller init]  @ 0x00147c40
bool PROVerticalScroller::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[PROVerticalScroller loadGraphicsWithBar:andButton:andCursor:]  @ 0x00147cac
void PROVerticalScroller::loadGraphicsWithBarAndButtonAndCursor(ax::Object* bar0,
                                                                ax::Object* button1,
                                                                ax::Object* cursor2)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller loadDataWithHeight:andElements:andIndex:]  @ 0x00147d08
void PROVerticalScroller::loadDataWithHeightAndElementsAndIndex(float height0, int elements1, int index2)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller drawBarWithFile:]  @ 0x00147d78
void PROVerticalScroller::drawBarWithFile(const std::string& file0)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller drawCursorWithFile:]  @ 0x00147de8
void PROVerticalScroller::drawCursorWithFile(const std::string& file0)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller drawMenuWithFile:]  @ 0x00147e7c
void PROVerticalScroller::drawMenuWithFile(const std::string& file0)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller buttonPressed:]  @ 0x0014818c
void PROVerticalScroller::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller resizeCursor]
// PORT-AUTO
void PROVerticalScroller::resizeCursor()
{
    return;
}

// PORT: -[PROVerticalScroller positionCursor]  @ 0x00148508
void PROVerticalScroller::positionCursor()
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller cleanGraphics]  @ 0x001485fc
void PROVerticalScroller::cleanGraphics()
{
    TODO_PORT();
}

// PORT: -[PROVerticalScroller activate]
// PORT-AUTO
void PROVerticalScroller::activate()
{
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_menu, '\x01');
    return;
}

// PORT: -[PROVerticalScroller deactivate]
// PORT-AUTO
void PROVerticalScroller::deactivate()
{
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_menu, '\0');
    return;
}

}  // namespace mm
