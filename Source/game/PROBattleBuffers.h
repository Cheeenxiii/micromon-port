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
        const std::vector<ax::ValueMap*>& party0,
        const std::vector<ax::ValueMap*>& party1);  // -[PROBattleBuffers initWithBackParty:andFrontParty:]
    void loadBuffersForBackMonsters(
        const std::vector<ax::ValueMap*>& monsters0);  // -[PROBattleBuffers loadBuffersForBackMonsters:]
    void loadBuffersForFrontMonsters(
        const std::vector<ax::ValueMap*>& monsters0);  // -[PROBattleBuffers loadBuffersForFrontMonsters:]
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
    ax::ValueMap _buffers{};  // 0x4, keyed by the monster dictionary's address ("%p")
};
}  // namespace mm
