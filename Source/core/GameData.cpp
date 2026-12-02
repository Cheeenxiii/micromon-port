#include "core/GameData.h"

using namespace ax;

namespace mm
{
namespace
{
const ValueMap kEmptyMap;

ValueMap loadPlist(const char* name)
{
    auto m = FileUtils::getInstance()->getValueMapFromFile(name);
    if (m.empty())
        AXLOGE("GameData: could not load {}", name);
    return m;
}
}  // namespace

GameData& GameData::shared()
{
    static GameData instance;
    return instance;
}

bool GameData::load()
{
    _mapPropertyData = loadPlist("MapPropertyData_SYSTEM.plist");
    _avatarsAndPets  = loadPlist("AvatarsAndPets_SYSTEM.plist");
    _playerData      = loadPlist("PlayerData_SYSTEM.plist");  // new-game defaults
    resetAllData();
    return !_mapPropertyData.empty() && !_avatarsAndPets.empty() && !_playerData.empty();
}

// PORT: -[GameData resetAllData]  @ 0x000c33b4  (location part only; TODO_PORT the rest)
void GameData::resetAllData()
{
    _mapName         = "minisite_research";
    _playerPosition  = Vec2(22, 4);
    _extraPosition   = Vec2(-16, 0);
    _playerDirection = "Up";
}

const ValueMap& GameData::mapProperties(const std::string& mapName) const
{
    return valueMap(_mapPropertyData, mapName);
}

std::string GameData::currentAvatarFile() const
{
    const auto& avatars = valueMap(_avatarsAndPets, "Avatars");
    const auto avatar   = valueString(_playerData, "CurrentAvatar", "Boy");
    return valueString(valueMap(avatars, avatar), "File", avatar);
}

const ValueMap& valueMap(const ValueMap& m, const std::string& key)
{
    auto it = m.find(key);
    if (it == m.end() || it->second.getType() != Value::Type::MAP)
        return kEmptyMap;
    return it->second.asValueMap();
}

std::string valueString(const ValueMap& m, const std::string& key, const std::string& fallback)
{
    auto it = m.find(key);
    return it == m.end() ? fallback : it->second.asString();
}

float valueFloat(const ValueMap& m, const std::string& key, float fallback)
{
    auto it = m.find(key);
    return it == m.end() ? fallback : it->second.asFloat();
}
}  // namespace mm
