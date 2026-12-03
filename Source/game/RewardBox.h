#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class RewardBox : public ax::Node
{
public:
    RewardBox()           = default;
    ~RewardBox() override = default;

    bool initWithRewardID(int id0);  // -[RewardBox initWithRewardID:]
    void load();                     // -[RewardBox load]
    bool canClaim();                 // -[RewardBox canClaim]
    void buttonPressed();            // -[RewardBox buttonPressed]
    void enable();                   // -[RewardBox enable]
    void disable();                  // -[RewardBox disable]

protected:
    int _rewardID{};                      // 0xe8
    bool _usingIPad{};                    // 0xec
    ax::Sprite* _slot{nullptr};           // 0xf0
    ax::MenuItemImage* _button{nullptr};  // 0xf4
    int _buttonType{};                    // 0xf8
};
}  // namespace mm
