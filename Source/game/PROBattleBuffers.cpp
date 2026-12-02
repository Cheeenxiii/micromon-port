#include "game/PROBattleBuffers.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuffers initWithBackParty:andFrontParty:]  @ 0x001a4504
bool PROBattleBuffers::initWithBackPartyAndFrontParty(const ax::ValueVector& party0, const ax::ValueVector& party1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleBuffers loadBuffersForBackMonsters:]  @ 0x001a459c
void PROBattleBuffers::loadBuffersForBackMonsters(const ax::ValueVector& monsters0)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers loadBuffersForFrontMonsters:]  @ 0x001a46bc
void PROBattleBuffers::loadBuffersForFrontMonsters(const ax::ValueVector& monsters0)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers setBuffer:forMicromon:withValue:]  @ 0x001a47dc
void PROBattleBuffers::setBufferForMicromonWithValue(ax::Object* buffer0, ax::Object* micromon1, int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleBuffers isBuffer:ofType:]  @ 0x001a4948
bool PROBattleBuffers::isBufferOfType(ax::Object* buffer0, const std::string& type1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleBuffers bufferExists:forMicromon:]  @ 0x001a49bc
bool PROBattleBuffers::bufferExistsForMicromon(ax::Object* exists0, ax::Object* micromon1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleBuffers numberForBuffer:forMicromon:]  @ 0x001a4a88
int PROBattleBuffers::numberForBufferForMicromon(ax::Object* buffer0, ax::Object* micromon1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleBuffers bufferNamesForMicromon:]  @ 0x001a4b9c
ax::Object* PROBattleBuffers::bufferNamesForMicromon(ax::Object* micromon0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[PROBattleBuffers decreaseBuffers]  @ 0x001a4c6c
void PROBattleBuffers::decreaseBuffers()
{
    TODO_PORT();
}

}  // namespace mm
