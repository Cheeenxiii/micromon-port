#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OMap : public ax::Layer
{
public:
    OMap()           = default;
    ~OMap() override = default;

    bool initWithMapFile(const std::string& file0);                 // -[OMap initWithMapFile:]
    void animateTiles();                                            // -[OMap animateTiles]
    void updateTilesFromPlayerPosition(const ax::Vec2& position0);  // -[OMap updateTilesFromPlayerPosition:]
    ax::TMXTiledMap* map() const { return _map; }                   // PORT: -[OMap map] (generated)
    void setMap(ax::TMXTiledMap* v) { _map = v; }                   // PORT: -[OMap setMap:] (generated)

    // ---- Port helpers (not in the original) ----
    // TMXTiledMap::getTileSize() is in pixels; this is the tile size in points.
    static ax::Size tileSizeInPoints(ax::TMXTiledMap* map);
    ax::Size sizeInPoints() const;
    // z-order of the "Player" marker layer, where characters are inserted.
    int playerZ() const { return _playerZ; }

protected:
    int _playerZ = 1;
    ax::TMXTiledMap* _map{nullptr};  // 0xec
    // One entry per animated tile (the original kept NSMutableDictionaries with SPRITE/FRAMES/TIMER/FRAME/INTERVAL).
    struct TileAnimation
    {
        ax::Sprite* sprite{nullptr};      // SPRITE (owned by the tile layer)
        std::vector<std::string> frames;  // FRAMES: "x,y" tile-sheet cell of each frame
        float timer{0.0f};                // TIMER
        int frame{0};                     // FRAME
        float interval{0.0f};             // INTERVAL
    };
    std::vector<TileAnimation> _animations{};                           // 0xf0
    std::vector<std::vector<std::string>> _animationFramesDataCache{};  // 0xf4 (only used for de-duplication)
};
}  // namespace mm
