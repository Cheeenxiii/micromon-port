#include "game/CharacterSprite.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CharacterSprite initWithFile:andDirection:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool CharacterSprite::initWithFileAndDirection(const std::string& file0, const std::string& direction1)
{
  if (!ax::Node::init())
    return false;
  {
    _file = file0;
    _direction = direction1;
    this->loadVariables();
    this->loadCache();
    this->loadSprite();
    this->schedule([this](float dt) { (void)dt; updateAnimation(); }, 0.01f, "updateAnimation");
  }
  return true;
}

// PORT: -[CharacterSprite loadVariables]  @ 0x000d55b8
void CharacterSprite::loadVariables()
{
    TODO_PORT();
}

// PORT: -[CharacterSprite loadCache]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CharacterSprite::loadCache()
{
  auto IVar1 = ax::SpriteFrameCache::getInstance();
  auto IVar2 = mm::nsformat(std::string("%@.plist"));
  (IVar1)->addSpriteFramesWithFile(IVar2);
  return;
}

// PORT: -[CharacterSprite loadSprite]  @ 0x000d5664
void CharacterSprite::loadSprite()
{
    TODO_PORT();
}

// PORT: -[CharacterSprite updateAnimation]  @ 0x000d5718
void CharacterSprite::updateAnimation()
{
    TODO_PORT();
}

// PORT: -[CharacterSprite refreshAnimation]  @ 0x000d57c8
void CharacterSprite::refreshAnimation()
{
    TODO_PORT();
}

// PORT: -[CharacterSprite changeDirection:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CharacterSprite::changeDirection(const std::string& direction0)
{
  _direction = direction0;
  this->refreshAnimation();
  return;
}

// PORT: -[CharacterSprite getCurrentFrameName]  @ 0x000d5858
std::string CharacterSprite::getCurrentFrameName()
{
    TODO_PORT(); return {};
}

// PORT: -[CharacterSprite getCurrentAnimationInterval]
// PORT-AUTO: tools/codegen/transpile.py (review)
float CharacterSprite::getCurrentAnimationInterval()
{
  return 0.03;
}

// PORT: -[CharacterSprite getCurrentAnimationFrames]
// PORT-AUTO: tools/codegen/transpile.py (review)
int CharacterSprite::getCurrentAnimationFrames()
{
  return 7;
}

}  // namespace mm
