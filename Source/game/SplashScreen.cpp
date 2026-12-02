#include "game/SplashScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SplashScreen init]  @ 0x00044a84
bool SplashScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[SplashScreen onEnter]  @ 0x00044aec
void SplashScreen::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[SplashScreen sound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void SplashScreen::sound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("UI Open Menu.wav"));
  return;
}

// PORT: -[SplashScreen two]  @ 0x00044ec8
void SplashScreen::two()
{
    TODO_PORT();
}

// PORT: -[SplashScreen three]  @ 0x00044fe8
void SplashScreen::three()
{
    TODO_PORT();
}

// PORT: -[SplashScreen four]
// PORT-AUTO: tools/codegen/transpile.py (review)
void SplashScreen::four()
{
  auto IVar1 = ax::Director::getInstance();
  auto IVar2 = GameTitle::scene();
  (IVar1)->replaceScene(IVar2);
  return;
}

// PORT: +[SplashScreen scene]  @ 0x00044a34
ax::Scene* SplashScreen::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
