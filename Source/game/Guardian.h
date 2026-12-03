#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Guardian : public ax::Layer
{
public:
    Guardian()           = default;
    ~Guardian() override = default;

    bool init() override;                              // -[Guardian init]
    void update();                                     // -[Guardian update]
    void setGold(int gold0);                           // -[Guardian setGold:]
    void addGold(int gold0);                           // -[Guardian addGold:]
    void setDiamonds(int diamonds0);                   // -[Guardian setDiamonds:]
    void addDiamonds(int diamonds0);                   // -[Guardian addDiamonds:]
    void analyzePartyStatsAndCorrectThem(bool them0);  // -[Guardian analyzePartyStatsAndCorrectThem:]
    void analyzeGoldAndCorrectIt(bool it0);            // -[Guardian analyzeGoldAndCorrectIt:]
    void analyzeDiamondsAndCorrectThem(bool them0);    // -[Guardian analyzeDiamondsAndCorrectThem:]
    void addCorrecti0n();                              // -[Guardian addCorrecti0n]
    static Guardian* sharedGuardian();                 // +[Guardian sharedGuardian]
    static ax::Object* alloc();                        // +[Guardian alloc]

protected:
    float _goldPieces[10]{};           // 0xec
    float _mirrorGoldPieces[10]{};     // 0x114
    float _diamondPieces[20]{};        // 0x13c
    float _mirrorDiamondPieces[20]{};  // 0x18c
};
}  // namespace mm
