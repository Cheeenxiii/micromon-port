#include "game/GameOver.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[GameOver init]  @ 0x001b3d58
bool GameOver::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[GameOver loadTap]  @ 0x001b3e04
void GameOver::loadTap()
{
    TODO_PORT();
}

// PORT: -[GameOver loadSprite]  @ 0x001b3fc0
void GameOver::loadSprite()
{
    TODO_PORT();
}

// PORT: -[GameOver playMusic]  @ 0x001b4158
void GameOver::playMusic()
{
    TODO_PORT();
}

// PORT: -[GameOver allowTap]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameOver::allowTap()
{
  this->unschedule("allowTap");
  _tapAllowed = 1;
  return;
}

// PORT: -[GameOver ccTouchesEnded:withEvent:]  @ 0x001b4200
void GameOver::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: +[GameOver scene]  @ 0x001b3d08
ax::Scene* GameOver::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
