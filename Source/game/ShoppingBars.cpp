#include "game/ShoppingBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ShoppingBars init]
// PORT-AUTO
bool ShoppingBars::init()
{
    if (!ax::Layer::init())
        return false;
    {
        auto IVar2             = GameData::sharedData();
        auto cVar1             = (IVar2)->ipad();
        _usingIPad             = cVar1;
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = 0;
        this->loadBars();
        this->loadMenu();
        this->loadCloseButton();
        this->loadDiamonds();
        this->loadGold();
        this->loadBottomLabel();
        this->schedule([this](float dt) {
            (void)dt;
            updateDisplayedData();
        }, 0.08f, "updateDisplayedData");
    }
    return true;
}

// PORT: -[ShoppingBars initForMLinker]
// PORT-AUTO
bool ShoppingBars::initForMLinker()
{
    if (!ax::Layer::init())
        return false;
    {
        auto IVar2             = GameData::sharedData();
        auto cVar1             = (IVar2)->ipad();
        _usingIPad             = cVar1;
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = 0;
        _mLinkerMode           = 1;
        this->loadBars();
        this->loadMenu();
        this->loadDiamonds();
        this->loadGold();
        this->schedule([this](float dt) {
            (void)dt;
            updateDisplayedData();
        }, 0.08f, "updateDisplayedData");
    }
    return true;
}

// PORT: -[ShoppingBars initForManual]
// PORT-AUTO
bool ShoppingBars::initForManual()
{
    if (!ax::Layer::init())
        return false;
    {
        auto IVar2             = GameData::sharedData();
        auto cVar1             = (IVar2)->ipad();
        _usingIPad             = cVar1;
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = 0;
        _manualMode            = 1;
        this->loadBars();
        this->loadMenu();
        this->loadCloseButton();
        this->loadBottomLabel();
    }
    return true;
}

// PORT: -[ShoppingBars onEnter]  @ 0x001cd5e4
void ShoppingBars::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[ShoppingBars loadBars]  @ 0x001cd720
void ShoppingBars::loadBars()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars hideBotBar]  @ 0x001cd8bc
void ShoppingBars::hideBotBar()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars hideCloseButton]
// PORT-AUTO
void ShoppingBars::hideCloseButton()
{
    if (_closeButton == 0)
    {
        return;
    }
    (_closeButton)->setVisible(0);
    return;
}

// PORT: -[ShoppingBars loadMenu]  @ 0x001cd934
void ShoppingBars::loadMenu()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars loadCloseButton]  @ 0x001cd9a4
void ShoppingBars::loadCloseButton()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars loadDiamonds]  @ 0x001cdb2c
void ShoppingBars::loadDiamonds()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars loadGold]  @ 0x001cdff4
void ShoppingBars::loadGold()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars loadBottomLabel]  @ 0x001ce4bc
void ShoppingBars::loadBottomLabel()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars closeButtonPressed]  @ 0x001ce54c
void ShoppingBars::closeButtonPressed()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars buyDiamondsButtonPressed]  @ 0x001ce5d4
void ShoppingBars::buyDiamondsButtonPressed()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars buyGoldButtonPressed]  @ 0x001ce6f4
void ShoppingBars::buyGoldButtonPressed()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars setBottomText:]  @ 0x001ce814
void ShoppingBars::setBottomText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[ShoppingBars updateData]
// PORT-AUTO
void ShoppingBars::updateData()
{
    auto IVar2 = _diamondsLabel;
    auto IVar1 = mm::nsformat(std::string("%d"));
    (IVar2)->setString(IVar1);
    IVar2 = _goldLabel;
    IVar1 = mm::nsformat(std::string("%d"));
    (IVar2)->setString(IVar1);
    return;
}

// PORT: -[ShoppingBars updateDisplayedData]  @ 0x001ce8d8
void ShoppingBars::updateDisplayedData()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars disable]  @ 0x001cedc0
void ShoppingBars::disable()
{
    TODO_PORT();
}

// PORT: -[ShoppingBars enable]  @ 0x001cee98
void ShoppingBars::enable()
{
    TODO_PORT();
}

}  // namespace mm
