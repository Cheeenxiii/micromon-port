#include "game/PROBattleBuffers.h"

#include <cstdio>

#include "core/ObjC.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
namespace
{
// The original keys the table by [NSString stringWithFormat:@"%p", monsterDictionary].
std::string monsterKey(const ax::ValueMap* monster)
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%p", static_cast<const void*>(monster));
    return buf;
}
}  // namespace

// PORT: -[PROBattleBuffers initWithBackParty:andFrontParty:]  @ 0x001a4504
bool PROBattleBuffers::initWithBackPartyAndFrontParty(const std::vector<ax::ValueMap*>& party0,
                                                      const std::vector<ax::ValueMap*>& party1)
{
    _buffers.clear();
    loadBuffersForBackMonsters(party0);
    loadBuffersForFrontMonsters(party1);
    return true;
}

// PORT: -[PROBattleBuffers loadBuffersForBackMonsters:]  @ 0x001a459c
void PROBattleBuffers::loadBuffersForBackMonsters(const std::vector<ax::ValueMap*>& monsters0)
{
    for (const ax::ValueMap* monster : monsters0)
        _buffers[monsterKey(monster)] = ax::Value(ax::ValueMap());
}

// PORT: -[PROBattleBuffers loadBuffersForFrontMonsters:]  @ 0x001a46bc
void PROBattleBuffers::loadBuffersForFrontMonsters(const std::vector<ax::ValueMap*>& monsters0)
{
    for (const ax::ValueMap* monster : monsters0)
        _buffers[monsterKey(monster)] = ax::Value(ax::ValueMap());
}

// PORT: -[PROBattleBuffers setBuffer:forMicromon:withValue:]  @ 0x001a47dc
void PROBattleBuffers::setBufferForMicromonWithValue(const std::string& buffer0,
                                                     const ax::ValueMap& micromon1,
                                                     int value2)
{
    // Only these four effects are stored as given; the others get one extra turn, since the counter is
    // decreased at the end of the turn they are applied in.
    if (!isBufferOfType(buffer0, "AttackDownBuffers") && !isBufferOfType(buffer0, "DefenseUpBuffers") &&
        !isBufferOfType(buffer0, "AccuracyDownBuffers") && !isBufferOfType(buffer0, "EvasionUpBuffers"))
        value2 += 1;

    auto it = _buffers.find(monsterKey(&micromon1));
    if (it == _buffers.end())
        return;
    it->second.asValueMap()[buffer0] = ax::Value(value2);
}

// PORT: -[PROBattleBuffers isBuffer:ofType:]  @ 0x001a4948
bool PROBattleBuffers::isBufferOfType(const std::string& buffer0, const std::string& type1)
{
    const ax::ValueMap& info = asMap(at(GameData::sharedData()->supportData(), "BufferInfo"));
    return objc::containsObject(at(info, type1), ax::Value(buffer0));
}

// PORT: -[PROBattleBuffers bufferExists:forMicromon:]  @ 0x001a49bc
bool PROBattleBuffers::bufferExistsForMicromon(const std::string& exists0, const ax::ValueMap& micromon1)
{
    auto it = _buffers.find(monsterKey(&micromon1));
    if (it == _buffers.end())
        return false;
    const ax::ValueMap& entries = it->second.asValueMap();
    return entries.find(exists0) != entries.end();
}

// PORT: -[PROBattleBuffers numberForBuffer:forMicromon:]  @ 0x001a4a88
int PROBattleBuffers::numberForBufferForMicromon(const std::string& buffer0, const ax::ValueMap& micromon1)
{
    auto it = _buffers.find(monsterKey(&micromon1));
    if (it == _buffers.end())
        return -1;
    const ax::ValueMap& entries = it->second.asValueMap();
    auto entry                  = entries.find(buffer0);
    if (entry == entries.end())
        return -1;
    return objc::intValue(entry->second);
}

// PORT: -[PROBattleBuffers bufferNamesForMicromon:]  @ 0x001a4b9c
ax::ValueVector PROBattleBuffers::bufferNamesForMicromon(const ax::ValueMap& micromon0)
{
    ax::ValueVector names;
    auto it = _buffers.find(monsterKey(&micromon0));
    if (it == _buffers.end())
        return names;
    for (const auto& entry : it->second.asValueMap())
        names.emplace_back(entry.first);
    return names;
}

// PORT: -[PROBattleBuffers decreaseBuffers]  @ 0x001a4c6c
void PROBattleBuffers::decreaseBuffers()
{
    // Every counter drops by one; those that reach zero are removed. The new values are collected first and
    // applied afterwards, as the original does, so the tables aren't modified while being walked.
    struct Update
    {
        std::string monster;
        std::string buffer;
        int value;
    };
    std::vector<Update> updates;
    for (const auto& monster : _buffers)
        for (const auto& entry : monster.second.asValueMap())
            updates.push_back({monster.first, entry.first, objc::intValue(entry.second) - 1});

    for (const Update& u : updates)
    {
        ax::ValueMap& entries = _buffers[u.monster].asValueMap();
        if (u.value < 1)
            entries.erase(u.buffer);
        else
            entries[u.buffer] = ax::Value(u.value);
    }
}

}  // namespace mm
