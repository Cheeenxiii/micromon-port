#include "game/PROBattleStatus.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleStatus initWithDirection:]  @ 0x00112c48
bool PROBattleStatus::initWithDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleStatus loadBackground]  @ 0x00112cfc
void PROBattleStatus::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleStatus loadFields]  @ 0x00112ec0
void PROBattleStatus::loadFields()
{
    TODO_PORT();
}

// PORT: -[PROBattleStatus loadWithData:]  @ 0x001136c8
void PROBattleStatus::loadWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[PROBattleStatus spriteForStatusEffect:]  @ 0x00114a14
std::string PROBattleStatus::spriteForStatusEffect(const std::string& effect0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleStatus bufferIconFileNamesForMicromon:]  @ 0x00114a90
std::string PROBattleStatus::bufferIconFileNamesForMicromon(const std::string& micromon0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleStatus hasBufferOfType:forMicromon:]  @ 0x00114c68
bool PROBattleStatus::hasBufferOfTypeForMicromon(const std::string& type0, ax::Object* micromon1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleStatus buffers]  @ 0x00114dac
ax::Object* PROBattleStatus::buffers()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[PROBattleStatus startMoving]  @ 0x00114ddc
void PROBattleStatus::startMoving()
{
    TODO_PORT();
}

// PORT: -[PROBattleStatus stopMoving]  @ 0x00114f14
void PROBattleStatus::stopMoving()
{
    TODO_PORT();
}

}  // namespace mm
