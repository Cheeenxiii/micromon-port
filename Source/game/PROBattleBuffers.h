#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleBuffers : public ax::Object
{
public:
    PROBattleBuffers()           = default;
    ~PROBattleBuffers() override = default;

    bool initWithBackPartyAndFrontParty(
        const ax::ValueVector& party0,
        const ax::ValueVector& party1);  // -[PROBattleBuffers initWithBackParty:andFrontParty:]
    void loadBuffersForBackMonsters(
        const ax::ValueVector& monsters0);  // -[PROBattleBuffers loadBuffersForBackMonsters:]
    void loadBuffersForFrontMonsters(
        const ax::ValueVector& monsters0);  // -[PROBattleBuffers loadBuffersForFrontMonsters:]
    void setBufferForMicromonWithValue(const std::string& buffer0,
                                       const ax::ValueMap& micromon1,
                                       int value2);  // -[PROBattleBuffers setBuffer:forMicromon:withValue:]
    bool isBufferOfType(const std::string& buffer0, const std::string& type1);  // -[PROBattleBuffers isBuffer:ofType:]
    bool bufferExistsForMicromon(const std::string& exists0,
                                 const ax::ValueMap& micromon1);  // -[PROBattleBuffers bufferExists:forMicromon:]
    int numberForBufferForMicromon(const std::string& buffer0,
                                   const ax::ValueMap& micromon1);  // -[PROBattleBuffers numberForBuffer:forMicromon:]
    ax::ValueVector bufferNamesForMicromon(
        const ax::ValueMap& micromon0);  // -[PROBattleBuffers bufferNamesForMicromon:]
    void decreaseBuffers();              // -[PROBattleBuffers decreaseBuffers]

protected:
    ax::ValueMap _buffers{};  // 0x4
};
}  // namespace mm
