#include "game/CreditsScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CreditsScene init]  @ 0x001af798
bool CreditsScene::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[CreditsScene onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CreditsScene::onEnter()
{
  ax::Layer::onEnter();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setGameState(1);
  return;
}

// PORT: -[CreditsScene playMusic]  @ 0x001afb0c
void CreditsScene::playMusic()
{
    TODO_PORT();
}

// PORT: -[CreditsScene loadConfirmation]  @ 0x001afb7c
void CreditsScene::loadConfirmation()
{
    TODO_PORT();
}

// PORT: -[CreditsScene thanks]  @ 0x001afc60
void CreditsScene::thanks()
{
    TODO_PORT();
}

// PORT: -[CreditsScene allowSave]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CreditsScene::allowSave()
{
  this->unschedule("allowSave");
  _canSave = 1;
  return;
}

// PORT: -[CreditsScene finish]  @ 0x001afe44
void CreditsScene::finish()
{
    TODO_PORT();
}

// PORT: -[CreditsScene confirmationSaveYes]  @ 0x001aff48
void CreditsScene::confirmationSaveYes()
{
    TODO_PORT();
}

// PORT: -[CreditsScene confirmationSaveNo]  @ 0x001b0108
void CreditsScene::confirmationSaveNo()
{
    TODO_PORT();
}

// PORT: -[CreditsScene ccTouchesEnded:withEvent:]  @ 0x001b01a0
void CreditsScene::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: +[CreditsScene scene]  @ 0x001af748
ax::Scene* CreditsScene::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
