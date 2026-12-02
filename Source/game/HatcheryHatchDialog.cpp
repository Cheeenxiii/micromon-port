#include "game/HatcheryHatchDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryHatchDialog initWithItem:andTimeString:]  @ 0x00194590
bool HatcheryHatchDialog::initWithItemAndTimeString(const ax::ValueVector& item0, const std::string& string1)
{
    TODO_PORT(); return {};
}

// PORT: -[HatcheryHatchDialog loadBackground]  @ 0x00194618
void HatcheryHatchDialog::loadBackground()
{
    TODO_PORT();
}

// PORT: -[HatcheryHatchDialog loadButtons]  @ 0x00194808
void HatcheryHatchDialog::loadButtons()
{
    TODO_PORT();
}

// PORT: -[HatcheryHatchDialog drawItemIcon]
// PORT-AUTO: tools/codegen/transpile.py (review)
void HatcheryHatchDialog::drawItemIcon()
{
  return;
}

// PORT: -[HatcheryHatchDialog drawTimeString]  @ 0x00194908
void HatcheryHatchDialog::drawTimeString()
{
    TODO_PORT();
}

// PORT: -[HatcheryHatchDialog yes]  @ 0x001949a0
void HatcheryHatchDialog::yes()
{
    TODO_PORT();
}

// PORT: -[HatcheryHatchDialog no]  @ 0x001949c8
void HatcheryHatchDialog::no()
{
    TODO_PORT();
}

}  // namespace mm
