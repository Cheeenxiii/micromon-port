#include "game/FogScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[FogScreen init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool FogScreen::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadFog();
    this->schedule([this](float dt) { (void)dt; updateFog(); }, 0.03f, "updateFog");
  }
  return true;
}

// PORT: -[FogScreen loadFog]  @ 0x001af3f4
void FogScreen::loadFog()
{
    TODO_PORT();
}

// PORT: -[FogScreen updateFog]  @ 0x001af524
void FogScreen::updateFog()
{
    TODO_PORT();
}

// PORT: -[FogScreen reduceFog]  @ 0x001af6c8
void FogScreen::reduceFog()
{
    TODO_PORT();
}

}  // namespace mm
