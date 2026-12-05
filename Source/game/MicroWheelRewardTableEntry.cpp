#include "game/MicroWheelRewardTableEntry.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelRewardTableEntry initWithQuality:andSlots:duplicable:]  @ 0x001dc578
bool MicroWheelRewardTableEntry::initWithQualityAndSlotsDuplicable(int quality0, int slots1, bool duplicable2)
{
    _quality    = quality0;
    _slots      = slots1;
    _duplicable = duplicable2;
    _monsterNames.clear();
    populateMonsterNames();
    return true;
}

// PORT: -[MicroWheelRewardTableEntry populateMonsterNames]  @ 0x001dc628
void MicroWheelRewardTableEntry::populateMonsterNames()
{
    // Draws the entry's slots, with repeats, from every monster of its quality. The duplicable flag is
    // stored but never read in the original.
    _monsterNames.clear();
    GameData* gd            = GameData::sharedData();
    const ValueVector pool  = gd->allMicromonNamesExcludingOfQuality(ValueVector{}, _quality);
    const ValueVector drawn = gd->extractWithRepeatsRandomElementsFrom(_slots, pool);
    _monsterNames.insert(_monsterNames.end(), drawn.begin(), drawn.end());
}

// PORT: -[MicroWheelRewardTableEntry describe]  @ 0x001dc704
void MicroWheelRewardTableEntry::describe()
{
    // The original only logs the entry (TestFlight log).
    AXLOGD("Table Entry of quality {} with {} slots ({} names)", _quality, _slots, _monsterNames.size());
}

}  // namespace mm
