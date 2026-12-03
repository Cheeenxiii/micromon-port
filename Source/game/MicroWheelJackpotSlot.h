#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelJackpotSlot : public ax::Layer
{
public:
    MicroWheelJackpotSlot()           = default;
    ~MicroWheelJackpotSlot() override = default;

    bool initWithMonsterAndIndexWithLevelAndGrowth(
        const ax::ValueVector& monster0,
        int index1,
        int level2,
        int growth3);           // -[MicroWheelJackpotSlot initWithMonster:andIndex:withLevel:andGrowth:]
    void onEnter() override;    // -[MicroWheelJackpotSlot onEnter]
    void loadSlot();            // -[MicroWheelJackpotSlot loadSlot]
    void loadMonster();         // -[MicroWheelJackpotSlot loadMonster]
    void loadStars();           // -[MicroWheelJackpotSlot loadStars]
    void loadName();            // -[MicroWheelJackpotSlot loadName]
    void loadPlate();           // -[MicroWheelJackpotSlot loadPlate]
    void loadElement();         // -[MicroWheelJackpotSlot loadElement]
    void loadCategory();        // -[MicroWheelJackpotSlot loadCategory]
    void loadLevelAndGrowth();  // -[MicroWheelJackpotSlot loadLevelAndGrowth]

protected:
    ax::Sprite* _slot{nullptr};                 // 0xec
    std::string _monsterName{};                 // 0xf0
    PROBattleMonster* _monster{nullptr};        // 0xf4
    MicroWheelRatingStarsBar* _stars{nullptr};  // 0xf8
    ax::Sprite* _plate{nullptr};                // 0xfc
    int _index{};                               // 0x100
    int _myLevel{};                             // 0x104
    int _myGrowth{};                            // 0x108
    bool _usingIPad{};                          // 0x10c
};
}  // namespace mm
