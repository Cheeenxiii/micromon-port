#include "game/EagleViewController.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[EagleViewController init]  @ 0x0012a3f0
bool EagleViewController::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[EagleViewController loadButton]  @ 0x0012a4f4
void EagleViewController::loadButton()
{
    TODO_PORT();
}

// PORT: -[EagleViewController loadArrow]  @ 0x0012a6dc
void EagleViewController::loadArrow()
{
    TODO_PORT();
}

// PORT: -[EagleViewController loadMapWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]  @ 0x0012a9d8
void EagleViewController::loadMapWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(const std::string& rectangles0, int width1, int height2, const std::string& name3, const ax::ValueVector& events4, ax::Object* entradas5)
{
    TODO_PORT();
}

// PORT: -[EagleViewController loadPixel]  @ 0x0012abe8
void EagleViewController::loadPixel()
{
    TODO_PORT();
}

// PORT: -[EagleViewController loadRemoveButton]  @ 0x0012ac8c
void EagleViewController::loadRemoveButton()
{
    TODO_PORT();
}

// PORT: -[EagleViewController loadNoDataSprite]  @ 0x0012ae38
void EagleViewController::loadNoDataSprite()
{
    TODO_PORT();
}

// PORT: -[EagleViewController buttonPressed]  @ 0x0012af88
void EagleViewController::buttonPressed()
{
    TODO_PORT();
}

// PORT: -[EagleViewController removeButtonPressed]  @ 0x0012b738
void EagleViewController::removeButtonPressed()
{
    TODO_PORT();
}

// PORT: -[EagleViewController buttonFinishedExpanding]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleViewController::buttonFinishedExpanding()
{
  (_button)->setVisible(0);
  return;
}

// PORT: -[EagleViewController recoverExpandedButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleViewController::recoverExpandedButton()
{
  (_button)->setVisible(1);
  return;
}

// PORT: -[EagleViewController allowOpen]  @ 0x0012bd48
void EagleViewController::allowOpen()
{
    TODO_PORT();
}

// PORT: -[EagleViewController displayBorder]  @ 0x0012be50
void EagleViewController::displayBorder()
{
    TODO_PORT();
}

// PORT: -[EagleViewController displayMap]  @ 0x0012c078
void EagleViewController::displayMap()
{
    TODO_PORT();
}

// PORT: -[EagleViewController hideMap]
// PORT-AUTO: tools/codegen/transpile.py (review)
void EagleViewController::hideMap()
{
  (_map)->setVisible(0);
  (_noDataSprite)->setVisible(0);
  return;
}

// PORT: -[EagleViewController hideBorder]  @ 0x0012c158
void EagleViewController::hideBorder()
{
    TODO_PORT();
}

// PORT: -[EagleViewController removeNodeFromParent:]  @ 0x0012c210
void EagleViewController::removeNodeFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[EagleViewController setPixelBlack]  @ 0x0012c224
void EagleViewController::setPixelBlack()
{
    TODO_PORT();
}

// PORT: -[EagleViewController setPixelWhite]  @ 0x0012c244
void EagleViewController::setPixelWhite()
{
    TODO_PORT();
}

}  // namespace mm
