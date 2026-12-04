#include "game/MicroWheelRewardTable.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelRewardTable initWithEggType:]  @ 0x001dbb64
bool MicroWheelRewardTable::initWithEggType(int type0)
{
    _type = type0;
    _normalNames.clear();
    _jackpotNames.clear();
    _uniqueJackpotNames.clear();
    _allNames.clear();
    return true;
}

// PORT: -[MicroWheelRewardTable loadNamesWithFeverMode:]  @ 0x001dbc40
void MicroWheelRewardTable::loadNamesWithFeverMode(bool mode0)
{
    // The wheel draws uniformly from allNames, so each count below is a weight. Normal names are random picks
    // of a category (with repeats); jackpot names repeat one monster that count times.
    _normalNames.clear();
    _jackpotNames.clear();
    _uniqueJackpotNames.clear();
    _allNames.clear();
    if (_type == 0)
    {
        // Silver egg.
        addNormalNamesOfCategory(40, "A");
        addNormalNamesOfCategory(30, "B");
        addNormalNamesOfCategory(15, "C");
        addNormalNamesOfCategory(9, "D");
        addJackpotNamesOfCategoryWithFever(3, "E", false);
        addJackpotNamesOfCategoryWithFever(2, "F", false);
        addJackpotNamesOfCategoryWithFever(1, "G", false);
    }
    else if (_type == 1)
    {
        // Golden egg.
        if (mode0)
        {
            // Full fever: two category F jackpots of equal weight and a rarer G.
            addJackpotNamesOfCategoryWithFever(45, "F", false);
            addJackpotNamesOfCategoryWithFever(45, "F", false);
            addJackpotNamesOfCategoryWithFever(10, "G", false);
        }
        else if (GameData::sharedData()->shoppingTutorialStage() < 6)
        {
            addNormalNamesOfCategory(38, "D");
            addJackpotNamesOfCategoryWithFever(42, "E", false);
            addJackpotNamesOfCategoryWithFever(15, "F", false);
            addJackpotNamesOfCategoryWithFever(5, "G", false);
        }
        else
        {
            // The spin given by the shopping tutorial: only D and E.
            addJackpotNamesOfCategoryWithFever(53, "D", false);
            addJackpotNamesOfCategoryWithFever(30, "E", false);
            addJackpotNamesOfCategoryWithFever(17, "E", false);
        }
    }
    else
    {
        return;
    }
    _allNames.insert(_allNames.end(), _normalNames.begin(), _normalNames.end());
    _allNames.insert(_allNames.end(), _jackpotNames.begin(), _jackpotNames.end());
}

// PORT: -[MicroWheelRewardTable addNormalNames:ofCategory:]  @ 0x001dbeec
void MicroWheelRewardTable::addNormalNamesOfCategory(int names0, const std::string& category1)
{
    ValueVector names = GameData::sharedData()->allMicromonNamesExcludingOfCategory(
        ValueVector{Value("B002"), Value("B003")}, category1);
    if (names.empty())
        return;
    ValueVector picked = GameData::sharedData()->extractWithRepeatsRandomElementsFrom(names0, names);
    _normalNames.insert(_normalNames.end(), picked.begin(), picked.end());
}

// PORT: -[MicroWheelRewardTable addNormalNames:OfQuality:]  @ 0x001dbfd4
void MicroWheelRewardTable::addNormalNamesOfQuality(int names0, int quality1)
{
    ValueVector names =
        GameData::sharedData()->allMicromonNamesExcludingOfQuality(ValueVector{Value("B002"), Value("B003")}, quality1);
    if (names.empty())
        return;
    ValueVector picked = GameData::sharedData()->extractWithRepeatsRandomElementsFrom(names0, names);
    _normalNames.insert(_normalNames.end(), picked.begin(), picked.end());
}

// PORT: -[MicroWheelRewardTable addJackpotNames:ofCategory:withFever:]  @ 0x001dc0bc
void MicroWheelRewardTable::addJackpotNamesOfCategoryWithFever(int names0, const std::string& category1, bool fever2)
{
    // A monster already chosen for another jackpot slot can't be chosen again.
    ValueVector excluded{Value("B002"), Value("B003")};
    excluded.insert(excluded.end(), _uniqueJackpotNames.begin(), _uniqueJackpotNames.end());
    ValueVector names = GameData::sharedData()->allMicromonNamesExcludingOfCategory(excluded, category1);
    if (names.empty())
        return;
    Value chosen = at(names, randomUniform(static_cast<uint32_t>(names.size())));
    for (int i = 0; i < names0; ++i)
        _jackpotNames.push_back(chosen);
    _uniqueJackpotNames.push_back(chosen);
}

// PORT: -[MicroWheelRewardTable addJackpotNames:OfQuality:withFever:]  @ 0x001dc218
void MicroWheelRewardTable::addJackpotNamesOfQualityWithFever(int names0, int quality1, bool fever2)
{
    ValueVector excluded{Value("B002"), Value("B003")};
    excluded.insert(excluded.end(), _uniqueJackpotNames.begin(), _uniqueJackpotNames.end());
    ValueVector names = GameData::sharedData()->allMicromonNamesExcludingOfQuality(excluded, quality1);
    if (names.empty())
        return;
    ValueVector picked = GameData::sharedData()->extractWithRepeatsRandomElementsFrom(names0, names);
    // Higher qualities are added several times (more under fever), raising their weight.
    int times = 1;
    if (_type == 0)
    {
        if (quality1 == 10 || quality1 == 8)
            times = fever2 ? 2 : 1;
        else if (quality1 == 6)
            times = fever2 ? 4 : 2;
    }
    else if (_type == 1)
    {
        if (quality1 == 12 || quality1 == 10)
            times = fever2 ? 2 : 1;
        else if (quality1 == 8)
            times = fever2 ? 10 : 5;
    }
    int i = 0;
    do
    {
        _jackpotNames.insert(_jackpotNames.end(), picked.begin(), picked.end());
        ++i;
    } while (i < times);
    _uniqueJackpotNames.insert(_uniqueJackpotNames.end(), picked.begin(), picked.end());
}

// PORT: -[MicroWheelRewardTable getJackpotNames]  @ 0x001dc38c
ax::ValueVector MicroWheelRewardTable::getJackpotNames()
{
    return _uniqueJackpotNames;
}

// PORT: -[MicroWheelRewardTable getReward]  @ 0x001dc39c
std::string MicroWheelRewardTable::getReward()
{
    return objc::str(at(_allNames, randomUniform(static_cast<uint32_t>(_allNames.size()))));
}

// PORT: -[MicroWheelRewardTable getUniqueNames]  @ 0x001dc3e8
ax::ValueVector MicroWheelRewardTable::getUniqueNames()
{
    ValueVector unique;
    for (const auto& name : _allNames)
    {
        bool found = false;
        for (const auto& u : unique)
            found = found || u.asString() == name.asString();
        if (!found)
            unique.push_back(name);
    }
    return unique;
}

}  // namespace mm
