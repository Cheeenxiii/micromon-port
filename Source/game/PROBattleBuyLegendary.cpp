#include "game/PROBattleBuyLegendary.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuyLegendary init]
// PORT-AUTO
bool PROBattleBuyLegendary::init()
{
    if (!ax::Layer::init())
        return false;
    {
        _quantity = 1;
        this->loadDialog();
        this->loadQuantitySelector();
        this->loadInfoLabels();
        this->loadOKButton();
        this->loadBackButton();
        this->updateInfoLabels();
    }
    return true;
}

// PORT: -[PROBattleBuyLegendary loadDialog]  @ 0x001bafdc
void PROBattleBuyLegendary::loadDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary loadQuantitySelector]  @ 0x001bb0e0
void PROBattleBuyLegendary::loadQuantitySelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary loadInfoLabels]  @ 0x001bb2c4
void PROBattleBuyLegendary::loadInfoLabels()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary loadOKButton]  @ 0x001bb4e8
void PROBattleBuyLegendary::loadOKButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary loadBackButton]  @ 0x001bb5d0
void PROBattleBuyLegendary::loadBackButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary okButtonPressed]  @ 0x001bb6b8
void PROBattleBuyLegendary::okButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary backButtonPressed]  @ 0x001bb760
void PROBattleBuyLegendary::backButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary updateInfoLabels]  @ 0x001bb7c4
void PROBattleBuyLegendary::updateInfoLabels()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary upButtonPressed]  @ 0x001bb8cc
void PROBattleBuyLegendary::upButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary downButtonPressed]  @ 0x001bb988
void PROBattleBuyLegendary::downButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary openMissingDialog]  @ 0x001bba44
void PROBattleBuyLegendary::openMissingDialog()
{
    TODO_PORT();
}

// PORT: -[PROBattleBuyLegendary cancelMissingDialog]  @ 0x001bbbc0
void PROBattleBuyLegendary::cancelMissingDialog()
{
    TODO_PORT();
}

}  // namespace mm
