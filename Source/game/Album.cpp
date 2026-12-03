#include "game/Album.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Album init]  @ 0x0003cba0
bool Album::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Album updateTrainerTimers]  @ 0x0003cd60
void Album::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[Album onEnter]  @ 0x0003cdc0
void Album::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[Album onExit]
// PORT-AUTO
void Album::onExit()
{
    ax::Layer::onExit();
    this->unschedule("updateTrainerTimers");
    return;
}

// PORT: -[Album loadBackground]  @ 0x0003cf10
void Album::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Album loadBackIcons]  @ 0x0003cfd0
void Album::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[Album loadCategories]  @ 0x0003d1fc
void Album::loadCategories()
{
    TODO_PORT();
}

// PORT: -[Album loadBars]  @ 0x0003d510
void Album::loadBars()
{
    TODO_PORT();
}

// PORT: -[Album loadMenu]  @ 0x0003d66c
void Album::loadMenu()
{
    TODO_PORT();
}

// PORT: -[Album loadComments]  @ 0x0003d708
void Album::loadComments()
{
    TODO_PORT();
}

// PORT: -[Album startUpdatingComments]
// PORT-AUTO
void Album::startUpdatingComments()
{
    this->unschedule("startUpdatingComments");
    this->schedule([this](float dt) {
        (void)dt;
        updateComments();
    }, 0.01f, "updateComments");
    return;
}

// PORT: -[Album updateComments]  @ 0x0003d888
void Album::updateComments()
{
    TODO_PORT();
}

// PORT: -[Album disable]
// PORT-AUTO
void Album::disable()
{
    (_bars)->disable();
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_categoryMenu, '\0');
    return;
}

// PORT: -[Album enable]
// PORT-AUTO
void Album::enable()
{
    (_bars)->enable();
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_categoryMenu, '\x01');
    return;
}

// PORT: -[Album categoryButtonPressed:]  @ 0x0003db60
void Album::categoryButtonPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[Album repositionScrollingTexture]  @ 0x0003dd74
void Album::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[Album showInfoForMicromon:]  @ 0x0003de50
void Album::showInfoForMicromon(const ax::ValueMap& micromon0)
{
    TODO_PORT();
}

// PORT: -[Album closeInfoDialog]  @ 0x0003dff8
void Album::closeInfoDialog()
{
    TODO_PORT();
}

// PORT: -[Album barsWantToBuyDiamonds]  @ 0x0003e0cc
void Album::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[Album barsWantToBuyGold]  @ 0x0003e1cc
void Album::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[Album barsCloseButtonPressed]  @ 0x0003e2cc
void Album::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Album tryToBuyMicromonNamed:withDiamondPrice:]  @ 0x0003e3a8
void Album::tryToBuyMicromonNamedWithDiamondPrice(ax::Object* named0, int price1)
{
    TODO_PORT();
}

// PORT: -[Album loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x0003e530
void Album::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                          SEL_NAME selector1,
                                                          SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[Album yesBuySelectedMicromonWithDiamonds]  @ 0x0003e674
void Album::yesBuySelectedMicromonWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[Album noBuySelectedMicromonWithDiamonds]  @ 0x0003ea00
void Album::noBuySelectedMicromonWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[Album yesBuyMoreDiamonds]  @ 0x0003ead8
void Album::yesBuyMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[Album noBuyMoreDiamonds]  @ 0x0003eb8c
void Album::noBuyMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[Album closeHatch]  @ 0x0003ec64
void Album::closeHatch()
{
    TODO_PORT();
}

// PORT: +[Album scene]  @ 0x0003cb50
ax::Scene* Album::scene()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
