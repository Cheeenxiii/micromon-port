#include "game/ProfileCreation.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ProfileCreation init]  @ 0x0019dc44
bool ProfileCreation::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[ProfileCreation loadBackground]  @ 0x0019dde4
void ProfileCreation::loadBackground()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation loadBackIcons]  @ 0x0019df3c
void ProfileCreation::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation repositionScrollingTexture]  @ 0x0019e0f4
void ProfileCreation::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation loadHeader]  @ 0x0019e1d0
void ProfileCreation::loadHeader()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation updateDots]  @ 0x0019e4d0
void ProfileCreation::updateDots()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation updateDots2]  @ 0x0019e64c
void ProfileCreation::updateDots2()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation loadBot]  @ 0x0019e7c8
void ProfileCreation::loadBot()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation loadDialog]  @ 0x0019ea08
void ProfileCreation::loadDialog()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation makeIntro]  @ 0x0019eaa8
void ProfileCreation::makeIntro()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation afterIntro]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ProfileCreation::afterIntro()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("UI Select Option.wav"));
  this->unschedule("updateDots2");
  mm::objc::removeAllObjects(_dots2);
  (_introMessage)->removeFromParentAndCleanup(1);
  (_introMenu)->removeFromParentAndCleanup(1);
  this->doLogic();
  return;
}

// PORT: -[ProfileCreation dismissDialog]  @ 0x0019f0a8
void ProfileCreation::dismissDialog()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation askForName]  @ 0x0019f238
void ProfileCreation::askForName()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation askForGender]  @ 0x0019f968
void ProfileCreation::askForGender()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation askForConfirmation]  @ 0x001a0624
void ProfileCreation::askForConfirmation()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation checkForGhostName]  @ 0x001a09d0
void ProfileCreation::checkForGhostName()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation updateTicker]  @ 0x001a0aa8
void ProfileCreation::updateTicker()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation showDetails]  @ 0x001a0c4c
void ProfileCreation::showDetails()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation pickMale]  @ 0x001a1370
void ProfileCreation::pickMale()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation pickFemale]  @ 0x001a19e8
void ProfileCreation::pickFemale()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation genderPicked]  @ 0x001a1fbc
void ProfileCreation::genderPicked()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation nameButtonPressed]  @ 0x001a20b8
void ProfileCreation::nameButtonPressed()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation confirmYes]  @ 0x001a244c
void ProfileCreation::confirmYes()
{
    TODO_PORT();
}

// PORT: -[ProfileCreation confirmNo]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ProfileCreation::confirmNo()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("UI Back.wav"));
  _confirmed = 0;
  (_confirmationDialog)->removeFromParentAndCleanup(1);
  (_details)->removeFromParentAndCleanup(1);
  (_confirmationMenu)->removeFromParentAndCleanup(1);
  _step = 0;
  this->doLogic();
  return;
}

// PORT: -[ProfileCreation goToMap]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ProfileCreation::goToMap()
{
  auto IVar1 = ax::Director::getInstance();
  auto IVar2 = Game::scene();
  (IVar1)->replaceScene(IVar2);
  return;
}

// PORT: -[ProfileCreation doLogic]  @ 0x001a27f4
void ProfileCreation::doLogic()
{
    TODO_PORT();
}

// PORT: +[ProfileCreation scene]  @ 0x0019dbf4
ax::Scene* ProfileCreation::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
