#include "game/OMap.h"

using namespace ax;

namespace mm
{
// PORT: -[OMap initWithMapFile:]  @ 0x000b5300
bool OMap::initWithMapFile(const std::string& file0)
{
    // TODO_PORT: low-quality texture formats and the route_1 tile animations.
    if (!Layer::init())
        return false;
    _map = TMXTiledMap::create(file0);
    if (!_map)
    {
        AXLOGE("OMap: cannot load {}", file0);
        return false;
    }
    _map->setPosition(Vec2::ZERO);
    addChild(_map, 0);
    if (auto* marker = _map->getLayer("Player"))
    {
        _playerZ = marker->getLocalZOrder();
        marker->setVisible(false);
    }
    return true;
}

Size OMap::tileSizeInPoints(TMXTiledMap* map)
{
    const float scale = Director::getInstance()->getContentScaleFactor();
    const Size ts     = map->getTileSize();
    return Size(ts.width / scale, ts.height / scale);
}

Size OMap::sizeInPoints() const
{
    const Size ms = _map->getMapSize();
    const Size ts = tileSizeInPoints(_map);
    return Size(ms.width * ts.width, ms.height * ts.height);
}

// PORT: -[OMap animateTiles]  @ 0x000b5940
void OMap::animateTiles()
{
    TODO_PORT();
}

// PORT: -[OMap updateTilesFromPlayerPosition:]  @ 0x000b5bf8
void OMap::updateTilesFromPlayerPosition(const ax::Vec2& position0)
{
    TODO_PORT();
}

}  // namespace mm
