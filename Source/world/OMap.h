#pragma once
// Port of OMap (CCLayer): wraps the map's CCTMXTiledMap.

#include "axmol.h"

#include <string>

namespace mm
{
class OMap : public ax::Layer
{
public:
    static OMap* create(const std::string& mapFile);
    bool initWithMapFile(const std::string& mapFile);

    ax::TMXTiledMap* map() const { return _map; }
    // z-order of the "Player" marker layer: characters are inserted at this depth.
    int playerZ() const { return _playerZ; }
    ax::Size sizeInPoints() const;
    // TMXTiledMap::getTileSize() is in pixels; this is the tile size in points.
    static ax::Size tileSizeInPoints(ax::TMXTiledMap* map);

private:
    ax::TMXTiledMap* _map = nullptr;
    int _playerZ          = 1;
};
}  // namespace mm
