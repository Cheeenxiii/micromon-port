#include "game/NameSelection.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[NameSelection init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool NameSelection::init()
{
  if (!ax::Layer::init())
    return false;
  {
    this->loadBackground();
    this->loadTextField();
    this->loadButton();
  }
  return true;
}

// PORT: -[NameSelection loadBackground]  @ 0x00196fa0
void NameSelection::loadBackground()
{
    TODO_PORT();
}

// PORT: -[NameSelection loadTextField]  @ 0x00197014
void NameSelection::loadTextField()
{
    TODO_PORT();
}

// PORT: -[NameSelection loadButton]  @ 0x001970bc
void NameSelection::loadButton()
{
    TODO_PORT();
}

// PORT: -[NameSelection textField]  @ 0x00197194
std::string NameSelection::textField()
{
    TODO_PORT(); return {};
}

// PORT: -[NameSelection buttonPressed]  @ 0x001971a4
void NameSelection::buttonPressed()
{
    TODO_PORT();
}

}  // namespace mm
