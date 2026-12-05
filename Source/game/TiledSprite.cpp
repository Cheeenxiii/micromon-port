#include "game/TiledSprite.h"

using namespace ax;

namespace mm
{
// PORT: -[TiledSprite initWithFile:horizontalTiles:verticalTiles:andInitiallyVisible:]  @ 0x001acdc8
bool TiledSprite::initWithFileHorizontalTilesVerticalTilesAndInitiallyVisible(const std::string& file0,
                                                                              int tiles1,
                                                                              int tiles2,
                                                                              bool visible3)
{
    if (!ax::Layer::init())
        return false;
    _originalSprite  = Sprite::create(file0);
    _originalTexture = _originalSprite->getTexture();
    addChild(_originalSprite, 0);
    _horizontalTiles = tiles1;
    _verticalTiles   = tiles2;
    createTiles();
    if (!visible3)
    {
        _originalSprite->setOpacity(0);
        for (auto& row : _tiles)
        {
            for (auto* tile : row)
            {
                tile->setOpacity(0);
                tile->setVisible(false);
            }
        }
    }
    return true;
}

// PORT: -[TiledSprite createTiles]  @ 0x001acffc
void TiledSprite::createTiles()
{
    _tiles.clear();
    const Size size        = _originalSprite->getContentSize();
    const float tileWidth  = size.width / static_cast<float>(_horizontalTiles);
    const float tileHeight = size.height / static_cast<float>(_verticalTiles);
    for (int row = 0; row < _verticalTiles; ++row)
    {
        _tiles.emplace_back();
        for (int column = 0; column < _horizontalTiles; ++column)
        {
            // The texture rect counts rows from the top, the position from the bottom.
            const Rect rect(tileWidth * static_cast<float>(column),
                            tileHeight * static_cast<float>(_verticalTiles - 1 - row), tileWidth, tileHeight);
            auto* tile = Sprite::createWithTexture(_originalTexture, rect);
            tile->setAnchorPoint(Vec2::ZERO);
            // The whole picture is centered on this node, like the original sprite.
            tile->setPosition(Vec2(tileWidth * static_cast<float>(column) - size.width * 0.5f,
                                   tileHeight * static_cast<float>(row) - size.height * 0.5f));
            addChild(tile, 1);
            _tiles[row].pushBack(tile);
        }
    }
}

// PORT: -[TiledSprite width]  @ 0x001ad2bc
float TiledSprite::width()
{
    return _originalSprite ? _originalSprite->getContentSize().width : 0.0f;
}

// PORT: -[TiledSprite height]  @ 0x001ad2fc
float TiledSprite::height()
{
    return _originalSprite ? _originalSprite->getContentSize().height : 0.0f;
}

// PORT: -[TiledSprite randomFadeInTilesWithDuration:]  @ 0x001ad340
void TiledSprite::randomFadeInTilesWithDuration(float duration0)
{
    for (auto& row : _tiles)
    {
        for (auto* tile : row)
        {
            tile->setVisible(true);
            tile->stopAllActions();
            // Each tile waits 0 to 0.4 s before it fades in.
            const float delay = static_cast<float>(randomUniform(5) * 0.1);
            tile->runAction(Sequence::create(DelayTime::create(delay), FadeTo::create(duration0, 255), nullptr));
        }
    }
}

// PORT: -[TiledSprite randomShowTiles]  @ 0x001ad580
void TiledSprite::randomShowTiles()
{
    int index = 0;
    for (auto& row : _tiles)
    {
        for (auto* tile : row)
        {
            tile->setOpacity(255);
            tile->stopAllActions();
            // The first ten tiles appear after 0.1 s, the others after 0 to 0.7 s.
            float delay = static_cast<float>(randomUniform(15) * 0.05);
            if (index < 10)
                delay = 0.1f;
            tile->runAction(Sequence::create(DelayTime::create(delay), Show::create(), nullptr));
            ++index;
        }
    }
}

// PORT: -[TiledSprite randomShowTilesSlowly]  @ 0x001ad7f0
void TiledSprite::randomShowTilesSlowly()
{
    for (auto& row : _tiles)
    {
        for (auto* tile : row)
        {
            tile->setOpacity(255);
            tile->stopAllActions();
            const float delay = static_cast<float>(randomUniform(19) * 0.12);
            tile->runAction(Sequence::create(DelayTime::create(delay), Show::create(), nullptr));
        }
    }
}

}  // namespace mm
