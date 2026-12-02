#include "game/IntroToGame.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[IntroToGame init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool IntroToGame::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("Tunnel SFX.mp3"));
    this->loadBackground();
    this->loadParticles();
    this->loadPlayer();
  }
  return true;
}

// PORT: -[IntroToGame loadBackground]  @ 0x001adb60
void IntroToGame::loadBackground()
{
    TODO_PORT();
}

// PORT: -[IntroToGame loadParticles]  @ 0x001adc28
void IntroToGame::loadParticles()
{
    TODO_PORT();
}

// PORT: -[IntroToGame loadPlayer]  @ 0x001adde0
void IntroToGame::loadPlayer()
{
    TODO_PORT();
}

// PORT: -[IntroToGame rotatePlayerBase]  @ 0x001ae16c
void IntroToGame::rotatePlayerBase()
{
    TODO_PORT();
}

// PORT: -[IntroToGame loadFlares]  @ 0x001ae268
void IntroToGame::loadFlares()
{
    TODO_PORT();
}

// PORT: -[IntroToGame reduceFlares]  @ 0x001ae6c8
void IntroToGame::reduceFlares()
{
    TODO_PORT();
}

// PORT: -[IntroToGame reduceParticles]  @ 0x001ae7e8
void IntroToGame::reduceParticles()
{
    TODO_PORT();
}

// PORT: -[IntroToGame showStar]  @ 0x001ae930
void IntroToGame::showStar()
{
    TODO_PORT();
}

// PORT: -[IntroToGame killStuff]  @ 0x001aeb6c
void IntroToGame::killStuff()
{
    TODO_PORT();
}

// PORT: -[IntroToGame blackOut]  @ 0x001aecfc
void IntroToGame::blackOut()
{
    TODO_PORT();
}

// PORT: -[IntroToGame showMessage]
// PORT-AUTO: tools/codegen/transpile.py (review)
void IntroToGame::showMessage()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->stopBackgroundMusic();
  this->unschedule("showMessage");
  this->goToGame();
  return;
}

// PORT: -[IntroToGame goToGame]  @ 0x001aeeb8
void IntroToGame::goToGame()
{
    TODO_PORT();
}

// PORT: -[IntroToGame flash]  @ 0x001aeff0
void IntroToGame::flash()
{
    TODO_PORT();
}

// PORT: -[IntroToGame killSprite:]  @ 0x001af1b4
void IntroToGame::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[IntroToGame dismissDialog]  @ 0x001af1c8
void IntroToGame::dismissDialog()
{
    TODO_PORT();
}

// PORT: +[IntroToGame scene]  @ 0x001ada70
ax::Scene* IntroToGame::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
