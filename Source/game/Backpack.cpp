#include "game/Backpack.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Backpack init]  @ 0x0012c350
bool Backpack::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Backpack updateTrainerTimers]  @ 0x0012c590
void Backpack::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[Backpack onEnter]  @ 0x0012c5f0
void Backpack::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[Backpack onExit]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Backpack::onExit()
{
  ax::Layer::onExit();
  this->unschedule("updateTrainerTimers");
  return;
}

// PORT: -[Backpack loadBars]  @ 0x0012c708
void Backpack::loadBars()
{
    TODO_PORT();
}

// PORT: -[Backpack loadBackground]  @ 0x0012c798
void Backpack::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Backpack loadDescriptionBar]  @ 0x0012ca6c
void Backpack::loadDescriptionBar()
{
    TODO_PORT();
}

// PORT: -[Backpack loadMenu]  @ 0x0012cadc
void Backpack::loadMenu()
{
    TODO_PORT();
}

// PORT: -[Backpack loadBackButton]  @ 0x0012cdb0
void Backpack::loadBackButton()
{
    TODO_PORT();
}

// PORT: -[Backpack loadItemPagesForCategory:]  @ 0x0012cedc
void Backpack::loadItemPagesForCategory(const std::string& category0)
{
    TODO_PORT();
}

// PORT: -[Backpack loadPageIndicator]  @ 0x0012d3d4
void Backpack::loadPageIndicator()
{
    TODO_PORT();
}

// PORT: -[Backpack loadItemDialogForItem:]  @ 0x0012d528
void Backpack::loadItemDialogForItem(const ax::ValueVector& item0)
{
    TODO_PORT();
}

// PORT: -[Backpack categoryButtonPressed:]  @ 0x0012d768
void Backpack::categoryButtonPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[Backpack cancelItemDialog]  @ 0x0012dd10
void Backpack::cancelItemDialog()
{
    TODO_PORT();
}

// PORT: -[Backpack loadBlackScreen]  @ 0x0012de78
void Backpack::loadBlackScreen()
{
    TODO_PORT();
}

// PORT: -[Backpack movePages:]  @ 0x0012dfb4
void Backpack::movePages(const ax::Vec2& pages0)
{
    TODO_PORT();
}

// PORT: -[Backpack arrowButtonPressed:]  @ 0x0012e0ec
void Backpack::arrowButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[Backpack updateArrowButtonAvailability]  @ 0x0012e21c
void Backpack::updateArrowButtonAvailability()
{
    TODO_PORT();
}

// PORT: -[Backpack finishedMovingPages]  @ 0x0012e350
void Backpack::finishedMovingPages()
{
    TODO_PORT();
}

// PORT: -[Backpack itemConfirmed:]  @ 0x0012e4a0
void Backpack::itemConfirmed(ax::Object* confirmed0)
{
    TODO_PORT();
}

// PORT: -[Backpack itemSelected:]  @ 0x0012e4e0
void Backpack::itemSelected(ax::Object* selected0)
{
    TODO_PORT();
}

// PORT: -[Backpack refreshCategoryPages]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Backpack::refreshCategoryPages()
{
  this->loadItemPagesForCategory(_lastCategoryName);
  return;
}

// PORT: -[Backpack itemsForCategory:]  @ 0x0012e54c
std::string Backpack::itemsForCategory(const std::string& category0)
{
    TODO_PORT(); return {};
}

// PORT: -[Backpack itemPageDistributionForCategory:]  @ 0x0012e6ec
std::string Backpack::itemPageDistributionForCategory(const std::string& category0)
{
    TODO_PORT(); return {};
}

// PORT: -[Backpack backButtonPressed]  @ 0x0012e864
void Backpack::backButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Backpack disableMenu]  @ 0x0012e934
void Backpack::disableMenu()
{
    TODO_PORT();
}

// PORT: -[Backpack enableMenu]  @ 0x0012e9b0
void Backpack::enableMenu()
{
    TODO_PORT();
}

// PORT: -[Backpack itemWasUsed]  @ 0x0012ea2c
void Backpack::itemWasUsed()
{
    TODO_PORT();
}

// PORT: -[Backpack modifyMenu:withEnabledValue:]  @ 0x0012eb04
void Backpack::modifyMenuWithEnabledValue(ax::Object* menu0, bool value1)
{
    TODO_PORT();
}

// PORT: -[Backpack mlinkerPartyCancel]  @ 0x0012eba4
void Backpack::mlinkerPartyCancel()
{
    TODO_PORT();
}

// PORT: +[Backpack scene]  @ 0x0012c300
ax::Scene* Backpack::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
