#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleLoot : public ax::Node
{
public:
    PROBattleLoot()           = default;
    ~PROBattleLoot() override = default;

    bool init() override;                                       // -[PROBattleLoot init]
    void onEnter() override;                                    // -[PROBattleLoot onEnter]
    void reportTimesUsedGreed(int greed0);                      // -[PROBattleLoot reportTimesUsedGreed:]
    void loadBackground();                                      // -[PROBattleLoot loadBackground]
    void loadBox();                                             // -[PROBattleLoot loadBox]
    void loadItems(const ax::ValueVector& items0);              // -[PROBattleLoot loadItems:]
    ax::Sprite* lootSlotForItem(const ax::ValueVector& item0);  // -[PROBattleLoot lootSlotForItem:]
    void giveItemsToPlayer(const ax::ValueVector& player0);     // -[PROBattleLoot giveItemsToPlayer:]

protected:
    ax::Sprite* _box{nullptr};  // 0xe8
    int _timesUsedGreed{};      // 0xec
    int _extraLoot{};           // 0xf0
};
}  // namespace mm
