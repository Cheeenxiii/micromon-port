#include "world/Collisions.h"

#include "game/OMap.h"

#include <unordered_map>

using namespace ax;

namespace mm
{
namespace
{
// From -[Game createCollisions] @ 0x000772dc: rectangles in units of 1/32 of
// the tile (the original hard-codes 8, 16, 24 and 32 points for 32-point tiles).
struct Frac
{
    float x, y, w, h;
};
const std::unordered_map<std::string, Frac>& typeTable()
{
    static const std::unordered_map<std::string, Frac> t = {
        {"FULL", {0, 0, 32, 32}},
        {"UP", {0, 16, 32, 16}},
        {"DOWN", {0, 0, 32, 16}},
        {"RIGHT", {16, 0, 16, 32}},
        {"LEFT", {0, 0, 16, 32}},
        {"LEFT_EXTRA", {0, 0, 24, 32}},
        {"RIGHT_EXTRA", {8, 0, 24, 32}},
        {"UP_EXTRA", {0, 8, 32, 24}},
        {"DOWN_EXTRA", {0, 0, 32, 24}},
        {"BOTTOMLEFT", {0, 0, 16, 16}},
        {"BOTTOMRIGHT", {16, 0, 16, 16}},
        {"TOPLEFT", {0, 16, 16, 16}},
        {"TOPRIGHT", {16, 16, 16, 16}},
        {"DOWN_SMALL", {0, 0, 32, 8}},
        {"UP_SMALL", {0, 24, 32, 8}},
        {"RIGHT_SMALL", {24, 0, 8, 32}},
        {"LEFT_SMALL", {0, 0, 8, 32}},
        {"BOTTOM_RIGHT_SMALL", {24, 0, 8, 8}},
        {"BOTTOM_LEFT_SMALL", {0, 0, 8, 8}},
        {"TOP_RIGHT_SMALL", {24, 24, 8, 8}},
        {"TOP_LEFT_SMALL", {0, 24, 8, 8}},
        {"CENTER", {8, 8, 16, 16}},
        {"CENTER_UP", {8, 16, 16, 8}},
        {"CENTER_DOWN", {8, 8, 16, 8}},
    };
    return t;
}

Rect objectRect(const Value& v)
{
    const auto& o = v.asValueMap();
    auto f        = [&](const char* k) {
        auto it = o.find(k);
        return it == o.end() ? 0.0f : it->second.asFloat();
    };
    // Axmol already converts TMX object coordinates to points with a
    // bottom-left origin (the original did the 0.5 scale itself).
    return Rect(f("x"), f("y"), f("width"), f("height"));
}
}  // namespace

Rect Collisions::rectForType(const std::string& type, float tile)
{
    auto it = typeTable().find(type);
    if (it == typeTable().end())
        return Rect::ZERO;
    float s = tile / 32.0f;
    return Rect(it->second.x * s, it->second.y * s, it->second.w * s, it->second.h * s);
}

// PORT: -[Game createCollisions]
// PORT: -[Game loadRectCollisions]
void Collisions::build(TMXTiledMap* map)
{
    _tile.clear();
    _boxTracks.clear();
    _rects.clear();
    _transfers.clear();
    const Size ms = map->getMapSize();
    const Size ts = OMap::tileSizeInPoints(map);
    _mapSize      = Size(ms.width * ts.width, ms.height * ts.height);

    auto forEachTile = [&](TMXLayer* layer, auto&& fn) {
        if (!layer)
            return;
        layer->setVisible(false);  // meta layers are never drawn
        for (int y = 0; y < static_cast<int>(ms.height); ++y)
            for (int x = 0; x < static_cast<int>(ms.width); ++x)
            {
                int gid = layer->getTileGIDAt(Vec2(static_cast<float>(x), static_cast<float>(y)));
                if (gid == 0)
                    continue;
                // Tile coordinates have a top-left origin; node space is bottom-left.
                Vec2 origin(x * ts.width, (ms.height - 1 - y) * ts.height);
                fn(gid, origin);
            }
    };

    forEachTile(map->getLayer("META_COLLISIONS"), [&](int gid, const Vec2& origin) {
        Value props = map->getPropertiesForGID(gid);
        if (props.getType() != Value::Type::MAP)
            return;
        const auto& pm = props.asValueMap();
        auto it        = pm.find("_collisionType");
        if (it == pm.end())
            return;
        Rect r = rectForType(it->second.asString(), ts.width);
        if (r.size.width > 0 && r.size.height > 0)
            _tile.emplace_back(origin.x + r.origin.x, origin.y + r.origin.y, r.size.width, r.size.height);
    });

    forEachTile(map->getLayer("META_BOXTRACKS"),
                [&](int, const Vec2& origin) { _boxTracks.emplace_back(origin.x, origin.y, ts.width, ts.height); });

    if (auto* g = map->getObjectGroup("RECTCOLLISIONS"))
        for (const auto& v : g->getObjects())
            _rects.push_back(objectRect(v));

    if (auto* g = map->getObjectGroup("TRANSFERS"))
        for (const auto& v : g->getObjects())
            _transfers.push_back({objectRect(v), v.asValueMap()});
}

bool Collisions::insideMap(const Rect& r) const
{
    return r.getMinX() >= 0 && r.getMinY() >= 0 && r.getMaxX() <= _mapSize.width && r.getMaxY() <= _mapSize.height;
}

bool Collisions::blocks(const Rect& r) const
{
    if (!insideMap(r))
        return true;
    for (const auto* list : {&_tile, &_boxTracks, &_rects})
        for (const auto& c : *list)
            if (c.intersectsRect(r))
                return true;
    return false;
}
}  // namespace mm
