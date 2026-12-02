#pragma once
// Port of the original GameData singleton (game-wide data and state).
//
// Only the parts needed so far are here; the rest is added as the classes that
// use it are ported. Data comes from the converted *_SYSTEM.plist files.

#include "axmol.h"

#include <string>

namespace mm
{
class GameData
{
public:
    static GameData& shared();

    // Loads the static data tables. Call once after assets::init().
    bool load();

    const ax::ValueMap& mapPropertyData() const { return _mapPropertyData; }
    const ax::ValueMap& avatarsAndPetsInfo() const { return _avatarsAndPets; }
    ax::ValueMap& playerData() { return _playerData; }

    // MapPropertyData entry for a map name (e.g. "minisite_research"), or an empty map.
    const ax::ValueMap& mapProperties(const std::string& mapName) const;

    // Sprite file of the player's current avatar (Avatars[CurrentAvatar].File).
    std::string currentAvatarFile() const;

    // New-game location (part of -[GameData resetAllData]).
    void resetAllData();
    const std::string& mapName() const { return _mapName; }
    // Tile position as stored by the original: 1-based, Y counted from the bottom.
    const ax::Vec2& playerPosition() const { return _playerPosition; }
    const ax::Vec2& extraPosition() const { return _extraPosition; }
    const std::string& playerDirection() const { return _playerDirection; }

private:
    std::string _mapName;
    ax::Vec2 _playerPosition;
    ax::Vec2 _extraPosition;
    std::string _playerDirection;
    ax::ValueMap _mapPropertyData;
    ax::ValueMap _avatarsAndPets;
    ax::ValueMap _playerData;
};

// Small helpers for reading plist-shaped ax::Value trees.
const ax::ValueMap& valueMap(const ax::ValueMap& m, const std::string& key);
std::string valueString(const ax::ValueMap& m, const std::string& key, const std::string& fallback = "");
float valueFloat(const ax::ValueMap& m, const std::string& key, float fallback = 0.0f);
}  // namespace mm
