#include "game/MicroWheelBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelBars init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool MicroWheelBars::init()
{
  if (!ax::Layer::init())
    return false;
  {
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->loadBars();
    this->loadMenu();
    this->loadCloseButton();
    this->loadDiamonds();
    this->loadSilverEggs();
    this->loadGoldenEgg();
    this->loadBottomLabel();
    this->schedule([this](float dt) { (void)dt; updateDisplay(); }, 0.05f, "updateDisplay");
  }
  return true;
}

// PORT: -[MicroWheelBars loadBars]  @ 0x001c9980
void MicroWheelBars::loadBars()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars loadMenu]  @ 0x001c9b0c
void MicroWheelBars::loadMenu()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars instant]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheelBars::instant()
{
  _decidedChange = 1000;
  return;
}

// PORT: -[MicroWheelBars loadCloseButton]  @ 0x001c9b90
void MicroWheelBars::loadCloseButton()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars loadDiamonds]  @ 0x001c9d18
void MicroWheelBars::loadDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars loadSilverEggs]  @ 0x001ca060
void MicroWheelBars::loadSilverEggs()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars loadGoldenEgg]  @ 0x001ca3b8
void MicroWheelBars::loadGoldenEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars loadBottomLabel]  @ 0x001ca710
void MicroWheelBars::loadBottomLabel()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars closeButtonPressed]  @ 0x001ca7b4
void MicroWheelBars::closeButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars buyDiamondsButtonPressed]  @ 0x001ca808
void MicroWheelBars::buyDiamondsButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars buyGoldButtonPressed]  @ 0x001ca85c
void MicroWheelBars::buyGoldButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars buySilverEggsButtonPressed]  @ 0x001ca8b0
void MicroWheelBars::buySilverEggsButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars buyGoldenEggsButtonPressed]  @ 0x001ca904
void MicroWheelBars::buyGoldenEggsButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars setBottomText:]  @ 0x001ca958
void MicroWheelBars::setBottomText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars updateData]  @ 0x001ca978
void MicroWheelBars::updateData()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars updateDisplay]  @ 0x001caa60
void MicroWheelBars::updateDisplay()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars disable]  @ 0x001cacf0
void MicroWheelBars::disable()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars enable]  @ 0x001cadc8
void MicroWheelBars::enable()
{
    TODO_PORT();
}

// PORT: -[MicroWheelBars getCloseButton]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* MicroWheelBars::getCloseButton()
{
  return _closeButton;
}

}  // namespace mm
