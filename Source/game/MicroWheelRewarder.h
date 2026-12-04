#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelRewarder : public ax::Layer
{
public:
    MicroWheelRewarder()           = default;
    ~MicroWheelRewarder() override = default;

    bool initWithRewardAndData(const std::string& reward0,
                               const ax::ValueMap& data1);  // -[MicroWheelRewarder initWithReward:andData:]
    void onEnter() override;                                // -[MicroWheelRewarder onEnter]
    void loadPlatform();                                    // -[MicroWheelRewarder loadPlatform]
    void loadEgg();                                         // -[MicroWheelRewarder loadEgg]
    void sound();                                           // -[MicroWheelRewarder sound]
    void show();                                            // -[MicroWheelRewarder show]
    void breakEgg();                                        // -[MicroWheelRewarder breakEgg]
    void spawnMonster();                                    // -[MicroWheelRewarder spawnMonster]
    void loadMonster();                                     // -[MicroWheelRewarder loadMonster]
    std::string getRewardName();                            // -[MicroWheelRewarder getRewardName]
    bool sentToStorage() const { return _sentToStorage; }   // PORT: -[MicroWheelRewarder sentToStorage] (generated)
    void setSentToStorage(bool v) { _sentToStorage = v; }   // PORT: -[MicroWheelRewarder setSentToStorage:] (generated)

protected:
    std::string _reward{};                // 0xec
    ax::Sprite* _platform{nullptr};       // 0xf0
    ax::Sprite* _egg{nullptr};            // 0xf4
    PROBattleMonster* _monster{nullptr};  // 0xf8
    bool _sentToStorage{};                // 0xfc
    ax::ValueMap _rewardedMonsterData{};  // 0x100
    bool _usingIPad{};                    // 0x104
    // The battle monster keeps a pointer to its data, so the generated level-1 data lives here.
    ax::ValueMap _displayMonsterData{};
};
}  // namespace mm
