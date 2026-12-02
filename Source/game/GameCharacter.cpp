#include "game/GameCharacter.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[GameCharacter initWithFile:andDirection:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool GameCharacter::initWithFileAndDirection(const std::string& file0, const std::string& direction1)
{
  if (!ax::Node::init())
    return false;
  {
    _file = file0;
    _direction = direction1;
    this->loadSprite();
  }
  return true;
}

// PORT: -[GameCharacter changeDirection:]  @ 0x000b984c
void GameCharacter::changeDirection(const std::string& direction0)
{
    TODO_PORT();
}

// PORT: -[GameCharacter loadSprite]  @ 0x000b98a0
void GameCharacter::loadSprite()
{
    TODO_PORT();
}

}  // namespace mm
