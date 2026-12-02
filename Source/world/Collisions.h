#pragma once
// Map collision data, ported from -[Game createCollisions] and
// -[Game loadRectCollisions].
//
// Three sources, all in map-node points:
//  - META_COLLISIONS tile layer: each tile's "_collisionType" property selects
//    a sub-rectangle of the 32x32 point tile (table in Collisions.cpp).
//  - META_BOXTRACKS tile layer: full-tile rectangles (box-pushing tracks).
//  - RECTCOLLISIONS object group: free rectangles.
// TRANSFERS (map exits) are kept separately with their object properties.

#include "axmol.h"

#include <string>
#include <vector>

namespace mm
{
struct Transfer
{
    ax::Rect rect;
    ax::ValueMap data;  // the object's properties
};

class Collisions
{
public:
    void build(ax::TMXTiledMap* map);

    // True if `r` overlaps any blocking rectangle or leaves the map.
    bool blocks(const ax::Rect& r) const;
    bool insideMap(const ax::Rect& r) const;

    const std::vector<ax::Rect>& tileRects() const { return _tile; }
    const std::vector<ax::Rect>& boxTrackRects() const { return _boxTracks; }
    const std::vector<ax::Rect>& rectCollisions() const { return _rects; }
    const std::vector<Transfer>& transfers() const { return _transfers; }

    // Sub-rectangle for a META_COLLISIONS type, relative to the tile origin
    // (bottom-left), for a tile of the given size in points. Empty if unknown.
    static ax::Rect rectForType(const std::string& type, float tile);

private:
    std::vector<ax::Rect> _tile, _boxTracks, _rects;
    std::vector<Transfer> _transfers;
    ax::Size _mapSize;  // points
};
}  // namespace mm
