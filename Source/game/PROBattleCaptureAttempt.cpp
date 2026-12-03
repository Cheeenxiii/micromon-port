#include "game/PROBattleCaptureAttempt.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleCaptureAttempt initWithChipItemName:andChances:andMicromonName:]  @ 0x001720f8
bool PROBattleCaptureAttempt::initWithChipItemNameAndChancesAndMicromonName(const std::string& name0,
                                                                            float chances1,
                                                                            const std::string& name2)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleCaptureAttempt showDex]  @ 0x0017222c
void PROBattleCaptureAttempt::showDex()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt vibrateDexWithIntensity:]  @ 0x00172430
void PROBattleCaptureAttempt::vibrateDexWithIntensity(int intensity0)
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt showMonster]  @ 0x0017275c
void PROBattleCaptureAttempt::showMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt showBar]  @ 0x00172d68
void PROBattleCaptureAttempt::showBar()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt decideSuccess]  @ 0x001731b8
void PROBattleCaptureAttempt::decideSuccess()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt fillBar]  @ 0x00173250
void PROBattleCaptureAttempt::fillBar()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt reportResult]  @ 0x00173804
void PROBattleCaptureAttempt::reportResult()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt setLabel:]  @ 0x00173ad4
void PROBattleCaptureAttempt::setLabel(const std::string& label0)
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt segmentMade]  @ 0x00173c34
void PROBattleCaptureAttempt::segmentMade()
{
    TODO_PORT();
}

// PORT: -[PROBattleCaptureAttempt sound]
// PORT-AUTO
void PROBattleCaptureAttempt::sound()
{
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("CaptureJiggle.wav"));
    return;
}

}  // namespace mm
