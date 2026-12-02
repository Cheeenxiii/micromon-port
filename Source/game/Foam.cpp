#include "game/Foam.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Foam initWithName:]  @ 0x000d97a8
bool Foam::initWithName(const std::string& name0)
{
    TODO_PORT(); return {};
}

// PORT: -[Foam onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Foam::onEnter()
{
  this->appear();
  return;
}

// PORT: -[Foam appear]  @ 0x000d9920
void Foam::appear()
{
    TODO_PORT();
}

// PORT: -[Foam disappear]  @ 0x000d9c50
void Foam::disappear()
{
    TODO_PORT();
}

}  // namespace mm
