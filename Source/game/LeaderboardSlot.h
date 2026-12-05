#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LeaderboardSlot : public ax::Node
{
public:
    LeaderboardSlot()           = default;
    ~LeaderboardSlot() override = default;

    bool initForIndex(int index0);  // -[LeaderboardSlot initForIndex:]
    void loadSlot();                // -[LeaderboardSlot loadSlot]

protected:
    std::string _playerID{};               // 0xe8
    ax::Sprite* _slot{nullptr};            // 0xec
    ax::Label* _positionLabel{nullptr};    // 0xf0
    ax::Label* _aliasLabel{nullptr};       // 0xf4
    ax::Label* _scoreLabel{nullptr};       // 0xf8
    ax::Label* _victoriesLabel{nullptr};   // 0xfc
    ax::Label* _defeatsLabel{nullptr};     // 0x100
    ax::Sprite* _league{nullptr};          // 0x104
    WebRequest* _profileRequest{nullptr};  // 0x108
    int _leaderboardIndex{};               // 0x10c
};
}  // namespace mm
