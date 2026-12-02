#include "game/LoadingScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LoadingScreen init]  @ 0x0019c7e0
bool LoadingScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[LoadingScreen onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void LoadingScreen::onEnter()
{
  ax::Layer::onEnter();
  auto IVar1 = ax::Director::getInstance();
  (IVar1)->drawScene();
  this->startLoading();
  return;
}

// PORT: -[LoadingScreen startLoading]
// PORT-AUTO: tools/codegen/transpile.py (review)
void LoadingScreen::startLoading()
{
  this->unschedule("startLoading");
  auto IVar1 = ax::Director::getInstance();
  auto IVar2 = Game::scene();
  (IVar1)->replaceScene(IVar2);
  return;
}

// PORT: -[LoadingScreen loadBackground]  @ 0x0019c99c
void LoadingScreen::loadBackground()
{
    TODO_PORT();
}

// PORT: +[LoadingScreen scene]  @ 0x0019c790
ax::Scene* LoadingScreen::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
