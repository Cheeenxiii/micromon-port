#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Treasure : public ax::Object
{
public:
    Treasure()           = default;
    ~Treasure() override = default;

    bool initWithGoldAndDiamonds(int gold0, int diamonds1);  // -[Treasure initWithGold:andDiamonds:]
    void startWithGold(int gold0);                           // -[Treasure startWithGold:]
    void startWithDiamonds(int diamonds0);                   // -[Treasure startWithDiamonds:]
    int getGold();                                           // -[Treasure getGold]
    int getDiamonds();                                       // -[Treasure getDiamonds]
    void addGold(int gold0);                                 // -[Treasure addGold:]
    void addDiamonds(int diamonds0);                         // -[Treasure addDiamonds:]
    std::vector<float> getGoldPieces();                      // -[Treasure getGoldPieces]
    std::vector<float> getDiamondPieces();                   // -[Treasure getDiamondPieces]
    static bool ready();                                     // +[Treasure ready]
    static bool arePricesOK();                               // +[Treasure arePricesOK]
    static Treasure* sharedTreasure();                       // +[Treasure sharedTreasure]
    static ax::Object* alloc();                              // +[Treasure alloc]

protected:
    float _goldPieces[10]{};     // 0x4
    float _diamondPieces[10]{};  // 0x2c
};
}  // namespace mm
