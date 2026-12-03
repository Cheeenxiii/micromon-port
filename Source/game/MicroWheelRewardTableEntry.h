#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelRewardTableEntry : public ax::Object
{
public:
    MicroWheelRewardTableEntry()           = default;
    ~MicroWheelRewardTableEntry() override = default;

    bool initWithQualityAndSlotsDuplicable(
        int quality0,
        int slots1,
        bool duplicable2);        // -[MicroWheelRewardTableEntry initWithQuality:andSlots:duplicable:]
    void populateMonsterNames();  // -[MicroWheelRewardTableEntry populateMonsterNames]
    void describe();              // -[MicroWheelRewardTableEntry describe]

protected:
    int _quality{};                   // 0x4
    int _slots{};                     // 0x8
    bool _duplicable{};               // 0xc
    ax::ValueVector _monsterNames{};  // 0x10
};
}  // namespace mm
