#include "game/MicroWheelFever.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelFever init]  @ 0x001c26e0
bool MicroWheelFever::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[MicroWheelFever onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelFever::onEnter()
{
  ax::Layer::onEnter();
  return;
}

// PORT: -[MicroWheelFever loadBase]  @ 0x001c2800
void MicroWheelFever::loadBase()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever loadArrowAndFace]  @ 0x001c2a74
void MicroWheelFever::loadArrowAndFace()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever refreshFaceSprite]  @ 0x001c2eb0
void MicroWheelFever::refreshFaceSprite()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever animateFiredUpFace]  @ 0x001c2f84
void MicroWheelFever::animateFiredUpFace()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever increaseFever]  @ 0x001c3024
void MicroWheelFever::increaseFever()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever emptyFever]  @ 0x001c3288
void MicroWheelFever::emptyFever()
{
    TODO_PORT();
}

// PORT: -[MicroWheelFever faceSpriteFile]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string MicroWheelFever::faceSpriteFile()
{
  switch(_feverLevel) {
  case 0:
  case 1:
    return std::string("MicroWheelFace1.png");
  case 2:
  case 3:
    return std::string("MicroWheelFace2.png");
  case 4:
  case 5:
    return std::string("MicroWheelFace3.png");
  case 6:
  case 7:
    return std::string("MicroWheelFace4.png");
  case 8:
    return std::string("MicroWheelFace51.png");
  default:
    return 0;
  }
}

// PORT: -[MicroWheelFever getFeverLevel]
// PORT-AUTO: tools/codegen/transpile.py (review)
int MicroWheelFever::getFeverLevel()
{
  return _feverLevel;
}

}  // namespace mm
