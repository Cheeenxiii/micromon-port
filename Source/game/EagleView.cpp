#include "game/EagleView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[EagleView initWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]  @ 0x0012611c
bool EagleView::initWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(ax::Object* rectangles0, int width1, int height2, const std::string& name3, const ax::ValueVector& events4, ax::Object* entradas5)
{
    TODO_PORT(); return {};
}

// PORT: -[EagleView drawForIPad]  @ 0x00126b2c
void EagleView::drawForIPad()
{
    TODO_PORT();
}

// PORT: -[EagleView getEvents]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Vector<Event*>& EagleView::getEvents()
{
  return _events;
}

// PORT: -[EagleView fixRect:]  @ 0x00127238
ax::Rect EagleView::fixRect(const ax::Rect& rect0)
{
    TODO_PORT(); return {};
}

// PORT: -[EagleView disable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleView::disable()
{
  _enabled = 0;
  return;
}

// PORT: -[EagleView updateWithPlayerPosition:]  @ 0x001272c4
void EagleView::updateWithPlayerPosition(const ax::Vec2& position0)
{
    TODO_PORT();
}

// PORT: -[EagleView updateQuestSignals]  @ 0x00127364
void EagleView::updateQuestSignals()
{
    TODO_PORT();
}

// PORT: -[EagleView checkForMapStatus]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleView::checkForMapStatus()
{
  _hasMap = 1;
  return;
}

}  // namespace mm
