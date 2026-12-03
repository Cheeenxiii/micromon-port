#include "game/FastTravel.h"

using namespace ax;

namespace mm
{
// PORT: -[FastTravel init]  @ 0x0011fc70
bool FastTravel::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[FastTravel loadBackground]  @ 0x0011fd80
void FastTravel::loadBackground()
{
    TODO_PORT();
}

// PORT: -[FastTravel loadBackgroundIcons]  @ 0x0011fe4c
void FastTravel::loadBackgroundIcons()
{
    TODO_PORT();
}

// PORT: -[FastTravel loadBars]  @ 0x00120044
void FastTravel::loadBars()
{
    TODO_PORT();
}

// PORT: -[FastTravel loadMenu]  @ 0x001201dc
void FastTravel::loadMenu()
{
    TODO_PORT();
}

// PORT: -[FastTravel buttonPressed:]  @ 0x00120520
void FastTravel::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[FastTravel loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x00120728
void FastTravel::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                               SEL_NAME selector1,
                                                               SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[FastTravel yesTravel]  @ 0x0012081c
void FastTravel::yesTravel()
{
    TODO_PORT();
}

// PORT: -[FastTravel noTravel]  @ 0x001209ec
void FastTravel::noTravel()
{
    TODO_PORT();
}

// PORT: -[FastTravel yesBuyCoins]  @ 0x00120aac
void FastTravel::yesBuyCoins()
{
    TODO_PORT();
}

// PORT: -[FastTravel noBuyCoins]  @ 0x00120bbc
void FastTravel::noBuyCoins()
{
    TODO_PORT();
}

// PORT: -[FastTravel repositionScrollingTexture]  @ 0x00120c7c
void FastTravel::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[FastTravel barsWantToBuyDiamonds]  @ 0x00120d58
void FastTravel::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[FastTravel barsWantToBuyGold]  @ 0x00120de4
void FastTravel::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[FastTravel barsCloseButtonPressed]  @ 0x00120e70
void FastTravel::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: +[FastTravel scene]  @ 0x0011fc20
ax::Scene* FastTravel::scene()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
