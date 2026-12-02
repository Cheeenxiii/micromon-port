#include "world/OMap.h"

using namespace ax;

namespace mm
{
OMap* OMap::create(const std::string& mapFile)
{
    auto* m = new OMap();
    if (m->initWithMapFile(mapFile))
    {
        m->autorelease();
        return m;
    }
    delete m;
    return nullptr;
}

// PORT: -[OMap initWithMapFile:]  (TODO_PORT: low-quality mode, route_1 tile animations)
bool OMap::initWithMapFile(const std::string& mapFile)
{
    // -[OMap initWithMapFile:]. The low-quality texture format switch and the
    // route_1 tile animations are not ported yet.
    if (!Layer::init())
        return false;
    _map = TMXTiledMap::create(mapFile);
    if (!_map)
    {
        AXLOGE("OMap: cannot load {}", mapFile);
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
}  // namespace mm
