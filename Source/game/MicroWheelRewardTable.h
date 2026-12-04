#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelRewardTable : public ax::Object
{
public:
    MicroWheelRewardTable()           = default;
    ~MicroWheelRewardTable() override = default;

    bool initWithEggType(int type0);          // -[MicroWheelRewardTable initWithEggType:]
    void loadNamesWithFeverMode(bool mode0);  // -[MicroWheelRewardTable loadNamesWithFeverMode:]
    void addNormalNamesOfCategory(int names0,
                                  const std::string& category1);  // -[MicroWheelRewardTable addNormalNames:ofCategory:]
    void addNormalNamesOfQuality(int names0, int quality1);       // -[MicroWheelRewardTable addNormalNames:OfQuality:]
    void addJackpotNamesOfCategoryWithFever(
        int names0,
        const std::string& category1,
        bool fever2);  // -[MicroWheelRewardTable addJackpotNames:ofCategory:withFever:]
    void addJackpotNamesOfQualityWithFever(
        int names0,
        int quality1,
        bool fever2);                   // -[MicroWheelRewardTable addJackpotNames:OfQuality:withFever:]
    ax::ValueVector getJackpotNames();  // -[MicroWheelRewardTable getJackpotNames]
    std::string getReward();            // -[MicroWheelRewardTable getReward]
    ax::ValueVector getUniqueNames();   // -[MicroWheelRewardTable getUniqueNames]

protected:
    int _type{};                            // 0x4
    ax::ValueVector _normalNames{};         // 0x8
    ax::ValueVector _jackpotNames{};        // 0xc
    ax::ValueVector _uniqueJackpotNames{};  // 0x10
    ax::ValueVector _allNames{};            // 0x14
};
}  // namespace mm
