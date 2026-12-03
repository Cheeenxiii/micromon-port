#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattlePartyIndicator : public ax::Node
{
public:
    PROBattlePartyIndicator()           = default;
    ~PROBattlePartyIndicator() override = default;

    bool init() override;                                   // -[PROBattlePartyIndicator init]
    void loadBackground();                                  // -[PROBattlePartyIndicator loadBackground]
    void refreshWithSlotsAndAlive(int slots0, int alive1);  // -[PROBattlePartyIndicator refreshWithSlots:andAlive:]

protected:
    ax::Sprite* _background{nullptr};  // 0xe8
    bool _usingIPad{};                 // 0xec
};
}  // namespace mm
