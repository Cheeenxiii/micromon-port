#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

#include <vector>

namespace mm
{
class TiledSprite : public ax::Layer
{
public:
    TiledSprite()           = default;
    ~TiledSprite() override = default;

    bool initWithFileHorizontalTilesVerticalTilesAndInitiallyVisible(
        const std::string& file0,
        int tiles1,
        int tiles2,
        bool visible3);  // -[TiledSprite initWithFile:horizontalTiles:verticalTiles:andInitiallyVisible:]
    void createTiles();  // -[TiledSprite createTiles]
    float width();       // -[TiledSprite width]
    float height();      // -[TiledSprite height]
    void randomFadeInTilesWithDuration(float duration0);  // -[TiledSprite randomFadeInTilesWithDuration:]
    void randomShowTiles();                               // -[TiledSprite randomShowTiles]
    void randomShowTilesSlowly();                         // -[TiledSprite randomShowTilesSlowly]

protected:
    ax::Sprite* _originalSprite{nullptr};           // 0xec
    ax::Texture2D* _originalTexture{nullptr};       // 0xf0
    int _horizontalTiles{};                         // 0xf4
    int _verticalTiles{};                           // 0xf8
    std::vector<ax::Vector<ax::Sprite*>> _tiles{};  // 0xfc (rows of tiles, bottom row first)
};
}  // namespace mm
