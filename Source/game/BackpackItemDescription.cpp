#include "game/BackpackItemDescription.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[BackpackItemDescription init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool BackpackItemDescription::init()
{
  if (!ax::Node::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadBackground();
    this->loadLabel();
  }
  return true;
}

// PORT: -[BackpackItemDescription loadBackground]  @ 0x0012feb8
void BackpackItemDescription::loadBackground()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDescription loadLabel]  @ 0x0012ffb8
void BackpackItemDescription::loadLabel()
{
    TODO_PORT();
}

// PORT: -[BackpackItemDescription setDescriptionForItem:]  @ 0x00130090
void BackpackItemDescription::setDescriptionForItem(const ax::ValueVector& item0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDescription setText:]  @ 0x00130104
void BackpackItemDescription::setText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[BackpackItemDescription descriptionForItem:]  @ 0x00130124
ax::ValueVector BackpackItemDescription::descriptionForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

}  // namespace mm
