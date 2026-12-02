#include "game/StoryTeller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[StoryTeller init]  @ 0x0019ac68
bool StoryTeller::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[StoryTeller loadSkipButton]  @ 0x0019adc0
void StoryTeller::loadSkipButton()
{
    TODO_PORT();
}

// PORT: -[StoryTeller skip:]  @ 0x0019afa8
void StoryTeller::skip(ax::Object* skip0)
{
    TODO_PORT();
}

// PORT: -[StoryTeller loadDialog]  @ 0x0019b114
void StoryTeller::loadDialog()
{
    TODO_PORT();
}

// PORT: -[StoryTeller start]  @ 0x0019b184
void StoryTeller::start()
{
    TODO_PORT();
}

// PORT: -[StoryTeller centerSprite:]  @ 0x0019b3a0
void StoryTeller::centerSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[StoryTeller dismissDialog]  @ 0x0019b4a4
void StoryTeller::dismissDialog()
{
    TODO_PORT();
}

// PORT: -[StoryTeller doLogic]
// PORT-AUTO: tools/codegen/transpile.py (review)
void StoryTeller::doLogic()
{
  return;
}

// PORT: -[StoryTeller finalSlide]  @ 0x0019bed0
void StoryTeller::finalSlide()
{
    TODO_PORT();
}

// PORT: -[StoryTeller ccTouchesEnded:withEvent:]  @ 0x0019bfe4
void StoryTeller::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[StoryTeller goToProfileCreation]
// PORT-AUTO: tools/codegen/transpile.py (review)
void StoryTeller::goToProfileCreation()
{
  this->unschedule("goToProfileCreation");
  auto IVar1 = ax::Director::getInstance();
  auto IVar2 = ProfileCreation::scene();
  (IVar1)->replaceScene(IVar2);
  return;
}

// PORT: -[StoryTeller tiledAnimation]  @ 0x0019c19c
void StoryTeller::tiledAnimation()
{
    TODO_PORT();
}

// PORT: +[StoryTeller scene]  @ 0x0019ac18
ax::Scene* StoryTeller::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
