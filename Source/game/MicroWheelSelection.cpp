#include "game/MicroWheelSelection.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelSelection init]  @ 0x001c77f0
bool MicroWheelSelection::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[MicroWheelSelection onEnter]
// PORT-AUTO
void MicroWheelSelection::onEnter()
{
    ax::Layer::onEnter();
    (_bars)->updateData();
    this->loadSlots();
    return;
}

// PORT: -[MicroWheelSelection loadBackground]  @ 0x001c79ac
void MicroWheelSelection::loadBackground()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection loadBackIcons]  @ 0x001c7afc
void MicroWheelSelection::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection loadBars]  @ 0x001c7d28
void MicroWheelSelection::loadBars()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection loadCover]  @ 0x001c7db4
void MicroWheelSelection::loadCover()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection loadSlots]  @ 0x001c7e50
void MicroWheelSelection::loadSlots()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001c862c
void MicroWheelSelection::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                                        SEL_NAME selector1,
                                                                        SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection goldSlotPressed]  @ 0x001c8730
void MicroWheelSelection::goldSlotPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection silverSlotPressed]  @ 0x001c8788
void MicroWheelSelection::silverSlotPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection getSilverEggsPressed]  @ 0x001c87e0
void MicroWheelSelection::getSilverEggsPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection getGoldenEggsPressed]  @ 0x001c8940
void MicroWheelSelection::getGoldenEggsPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection barsWantToBuyDiamonds]  @ 0x001c8aa0
void MicroWheelSelection::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection useSilverEggsPressed]  @ 0x001c8af8
void MicroWheelSelection::useSilverEggsPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection useGoldenEggsPressed]  @ 0x001c8b50
void MicroWheelSelection::useGoldenEggsPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection barsWantToBuySilverEgg]  @ 0x001c8ba8
void MicroWheelSelection::barsWantToBuySilverEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection barsWantToBuyGoldenEgg]  @ 0x001c8c00
void MicroWheelSelection::barsWantToBuyGoldenEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection barsCloseButtonPressed]  @ 0x001c8c58
void MicroWheelSelection::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection getMoreDiamondsPromptYesPressed]  @ 0x001c8cec
void MicroWheelSelection::getMoreDiamondsPromptYesPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection getMoreDiamondsPromptNoPressed]  @ 0x001c8df4
void MicroWheelSelection::getMoreDiamondsPromptNoPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection buyGoldenEggsForDiamondsYesPressed]  @ 0x001c8eac
void MicroWheelSelection::buyGoldenEggsForDiamondsYesPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection buyGoldenEggsForDiamondsNoPressed]  @ 0x001c90b8
void MicroWheelSelection::buyGoldenEggsForDiamondsNoPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection buySilverEggsForDiamondsYesPressed]  @ 0x001c9170
void MicroWheelSelection::buySilverEggsForDiamondsYesPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection buySilverEggsForDiamondsNoPressed]  @ 0x001c937c
void MicroWheelSelection::buySilverEggsForDiamondsNoPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection repositionScrollingTexture]  @ 0x001c9434
void MicroWheelSelection::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection enableMenu]  @ 0x001c9510
void MicroWheelSelection::enableMenu()
{
    TODO_PORT();
}

// PORT: -[MicroWheelSelection disableMenu]  @ 0x001c968c
void MicroWheelSelection::disableMenu()
{
    TODO_PORT();
}

// PORT: +[MicroWheelSelection scene]  @ 0x001c77a0
ax::Scene* MicroWheelSelection::scene()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
