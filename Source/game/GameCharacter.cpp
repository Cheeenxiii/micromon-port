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
    if (_direction != direction0)
    {
        _direction = direction0;
        _sprite->changeDirection(direction0);
    }
}

// PORT: -[GameCharacter loadSprite]  @ 0x000b98a0
void GameCharacter::loadSprite()
{
    // The sprite is owned by the child list (original: alloc/initWith.../addChild/release).
    _sprite = mm::create<CharacterSprite>([&](CharacterSprite* o) { return o->initWithFileAndDirection(_file, _direction); });
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
}

}  // namespace mm
