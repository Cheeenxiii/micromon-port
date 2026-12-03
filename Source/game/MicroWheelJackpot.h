#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelJackpot : public ax::Layer
{
public:
    MicroWheelJackpot()           = default;
    ~MicroWheelJackpot() override = default;

    bool initWithMonstersAndInitialLevelAndInitialGrowth(
        const ax::ValueVector& monsters0,
        int level1,
        int growth2);  // -[MicroWheelJackpot initWithMonsters:andInitialLevel:andInitialGrowth:]
    void reloadWithMonsters(const ax::ValueVector& monsters0);  // -[MicroWheelJackpot reloadWithMonsters:]
    void reloadWithMonstersWithEnterAnimation(
        const ax::ValueVector& monsters0,
        bool animation1);                               // -[MicroWheelJackpot reloadWithMonsters:withEnterAnimation:]
    void onEnter() override;                            // -[MicroWheelJackpot onEnter]
    void loadHeader();                                  // -[MicroWheelJackpot loadHeader]
    void loadSlots();                                   // -[MicroWheelJackpot loadSlots]
    void loadSlotsWithEnterAnimation(bool animation0);  // -[MicroWheelJackpot loadSlotsWithEnterAnimation:]

protected:
    ax::Sprite* _header{nullptr};  // 0xec
    ax::ValueVector _monsters{};   // 0xf0
    int _initialLevel{};           // 0xf4
    int _initialGrowth{};          // 0xf8
    bool _usingIPad{};             // 0xfc
};
}  // namespace mm
