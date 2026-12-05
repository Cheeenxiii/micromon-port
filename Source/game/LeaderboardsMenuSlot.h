#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LeaderboardsMenuSlot : public ax::Layer
{
public:
    LeaderboardsMenuSlot()           = default;
    ~LeaderboardsMenuSlot() override = default;

    bool initWithLeaderboardPositionAndProfile(
        int position0,
        const ax::ValueMap& profile1);  // -[LeaderboardsMenuSlot initWithLeaderboardPosition:andProfile:]
    void loadFields();                  // -[LeaderboardsMenuSlot loadFields]
    ax::Sprite* getSprite();            // -[LeaderboardsMenuSlot getSprite]

protected:
    int _leaderboardPosition{};    // 0xec
    ax::ValueMap _profile{};       // 0xf0
    ax::Sprite* _sprite{nullptr};  // 0xf4
    bool _usingIPad{};             // 0xf8
};
}  // namespace mm
