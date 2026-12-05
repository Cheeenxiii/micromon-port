#include "game/WaterSurface.h"

using namespace ax;

namespace mm
{
namespace
{
// The 2x2 grid of tiles slides by one tile (480x320) every 5 s, then snaps back: an endless scroll.
ActionInterval* waterScroll(WaterSurface* surface)
{
    return Sequence::create(MoveTo::create(5.0f, Vec2(480.0f, 320.0f)),
                            CallFunc::create([surface] { surface->repositionBatch(); }), nullptr);
}
}  // namespace

// PORT: -[WaterSurface init]  @ 0x000dc670
bool WaterSurface::init()
{
    if (!Node::init())
        return false;
    _batch = SpriteBatchNode::create("WaterSurface.png");
    if (!_batch)
        return false;
    _batch->setPosition(Vec2::ZERO);
    addChild(_batch, 0);
    for (int column = 0; column != 2; ++column)
    {
        const float x = static_cast<float>(column * 480 - 240);
        for (int y = -160; y != 480; y += 320)
        {
            auto* tile = Sprite::createWithTexture(_batch->getTexture(), Rect(0.0f, 0.0f, 480.0f, 320.0f));
            tile->setPosition(Vec2(x, static_cast<float>(y)));
            _batch->addChild(tile, 0);
        }
    }
    _batch->runAction(waterScroll(this));
    return true;
}

// PORT: -[WaterSurface repositionBatch]  @ 0x000dc864
void WaterSurface::repositionBatch()
{
    _batch->setPosition(Vec2::ZERO);
    _batch->runAction(waterScroll(this));
}

}  // namespace mm
