#include "game/PROBattleBuffers.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuffers initWithBackParty:andFrontParty:]  @ 0x001a4504
bool PROBattleBuffers::initWithBackPartyAndFrontParty(const std::vector<ax::ValueMap*>& party0,
                                                      const std::vector<ax::ValueMap*>& party1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleBuffers loadBuffersForBackMonsters:]  @ 0x001a459c
void PROBattleBuffers::loadBuffersForBackMonsters(const std::vector<ax::ValueMap*>& monsters0)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers loadBuffersForFrontMonsters:]  @ 0x001a46bc
void PROBattleBuffers::loadBuffersForFrontMonsters(const std::vector<ax::ValueMap*>& monsters0)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers setBuffer:forMicromon:withValue:]  @ 0x001a47dc
void PROBattleBuffers::setBufferForMicromonWithValue(const std::string& buffer0,
                                                     const ax::ValueMap& micromon1,
                                                     int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers isBuffer:ofType:]  @ 0x001a4948
bool PROBattleBuffers::isBufferOfType(const std::string& buffer0, const std::string& type1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleBuffers bufferExists:forMicromon:]  @ 0x001a49bc
bool PROBattleBuffers::bufferExistsForMicromon(const std::string& exists0, const ax::ValueMap& micromon1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleBuffers numberForBuffer:forMicromon:]  @ 0x001a4a88
int PROBattleBuffers::numberForBufferForMicromon(const std::string& buffer0, const ax::ValueMap& micromon1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleBuffers bufferNamesForMicromon:]  @ 0x001a4b9c
ax::ValueVector PROBattleBuffers::bufferNamesForMicromon(const ax::ValueMap& micromon0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleBuffers decreaseBuffers]  @ 0x001a4c6c
void PROBattleBuffers::decreaseBuffers()
{
    TODO_PORT();
}

}  // namespace mm
