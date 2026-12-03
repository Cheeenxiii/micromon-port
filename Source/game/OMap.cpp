#include "game/OMap.h"

#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[OMap initWithMapFile:]  @ 0x000b5300
bool OMap::initWithMapFile(const std::string& file0)
{
    if (!Layer::init())
        return false;
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
    {
        // cocos2d formats: 7 = RGB5A1, 6 = RGBA4444, 1 = RGBA8888
        auto format = backend::PixelFormat::RGB5A1;
        if (gd->shouldUseAnotherFormatForLowQualityMapFile(file0))
            format = lowercase(file0) == "route_6_3.tmx" ? backend::PixelFormat::RGBA8 : backend::PixelFormat::RGBA4;
        Texture2D::setDefaultAlphaPixelFormat(format);
    }
    _map = TMXTiledMap::create(file0);
    if (!_map)
    {
        AXLOGE("OMap: cannot load {}", file0);
        return false;
    }
    _map->setPosition(Vec2::ZERO);
    addChild(_map, 0);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    // Port: the "Player" marker layer is where characters are inserted (see playerZ()).
    if (auto* marker = _map->getLayer("Player"))
    {
        _playerZ = marker->getLocalZOrder();
        marker->setVisible(false);
    }
    if (lowercase(file0) == "route_1.tmx")
    {
        // Animated water tiles: the tile properties AnimationFrames ("x,y-x,y-...") and AnimationInterval.
        _animations.clear();
        _animationFramesDataCache.clear();
        for (auto* child : _map->getChildren())
        {
            auto* layer = dynamic_cast<TMXLayer*>(child);
            if (!layer)
                continue;
            const Size mapSize = _map->getMapSize();
            for (int x = 0; x < (int)mapSize.width; ++x)
            {
                for (int y = 0; y < (int)mapSize.height; ++y)
                {
                    const Vec2 coord((float)x, (float)y);
                    int gid     = layer->getTileGIDAt(coord);
                    Value props = _map->getPropertiesForGID(gid);
                    if (props.getType() != Value::Type::MAP)
                        continue;
                    const ValueMap& tile     = props.asValueMap();
                    const Value& framesValue = at(tile, "AnimationFrames");
                    if (framesValue.isNull())
                        continue;
                    TileAnimation anim;
                    anim.sprite = layer->getTileAt(coord);
                    anim.frames = split(framesValue.asString(), "-");
                    bool known  = false;
                    for (auto& cached : _animationFramesDataCache)
                        known = known || cached == anim.frames;
                    if (!known)
                        _animationFramesDataCache.push_back(anim.frames);
                    anim.timer    = 0.0f;
                    anim.frame    = 0;
                    anim.interval = at(tile, "AnimationInterval").asFloat();
                    _animations.push_back(std::move(anim));
                }
            }
        }
        schedule([this](float) { animateTiles(); }, 0.1f, "animateTiles");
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
    for (auto& anim : _animations)
    {
        float timer = (float)((double)anim.timer + 0.1);
        if (anim.interval < timer)
        {
            unsigned next = (unsigned)anim.frame + 1;
            if (anim.frames.size() <= next)
                next = 0;
            anim.frame = (int)next;
            auto cell  = split(anim.frames[next], ",");
            int cx     = cell.size() > 0 ? Value(cell[0]).asInt() : 0;
            int cy     = cell.size() > 1 ? Value(cell[1]).asInt() : 0;
            // The tile sheet is made of 32x32 point tiles.
            if (anim.sprite)
                anim.sprite->setTextureRect(Rect((float)(cx << 5), (float)(cy << 5), 32.0f, 32.0f));
            timer = 0.0f;
        }
        anim.timer = timer;
    }
}

// PORT: -[OMap updateTilesFromPlayerPosition:]  @ 0x000b5bf8
void OMap::updateTilesFromPlayerPosition(const ax::Vec2& position0)
{
    // The original walks every cell of the "Bottom" then "Top" layer and hides the tile sprite when it is
    // 500 points or more from the player. Axmol's fast tile layer only creates a Sprite for a cell on
    // demand (getTileAt) and draws the rest as batched quads that are culled by the camera, so only the
    // existing tile sprites (children of the layer) are toggled here.
    for (const char* name : {"Bottom", "Top"})
    {
        auto* layer = _map->getLayer(name);
        if (!layer)
            continue;
        for (auto* tile : layer->getChildren())
            tile->setVisible(position0.distance(tile->getPosition()) < 500.0f);
    }
}

}  // namespace mm
