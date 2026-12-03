#include "game/InfiniteDessertLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[InfiniteDessertLayer init]
// PORT-AUTO
bool InfiniteDessertLayer::init()
{
    if (!ax::Node::init())
        return false;
    {
        this->loadBatchNode();
        this->loadSprites();
    }
    return true;
}

// PORT: -[InfiniteDessertLayer loadBatchNode]  @ 0x00129e1c
void InfiniteDessertLayer::loadBatchNode()
{
    auto* texture = Sprite::create("Dessert_Texture.png")->getTexture();
    _batchNode    = SpriteBatchNode::createWithTexture(texture);
    _batchNode->setPosition(Vec2::ZERO);
    addChild(_batchNode, 0);
}

// PORT: -[InfiniteDessertLayer loadSprites]  @ 0x00129ec4
void InfiniteDessertLayer::loadSprites()
{
    // 3x3 grid of screen-sized tiles centred on the screen.
    const Size ws = winSize();
    for (int i = 0; i != 3; ++i)
    {
        for (int j = 0; j != 3; ++j)
        {
            auto* tile = Sprite::create("Dessert_Texture.png");
            // FPToFixed truncates to int, then back to float.
            float x = (float)(int)((float)j * ws.width - ws.width * 0.5f);
            float y = (float)(int)((float)i * ws.height - ws.height * 0.5f);
            tile->setPosition(Vec2(x, y));
            _batchNode->addChild(tile, 0);
            tile->setScale(1.1f);
        }
    }
}

// PORT: -[InfiniteDessertLayer playerMovedBy:]  @ 0x0012a0ac
void InfiniteDessertLayer::playerMovedBy(const ax::Vec2& by0)
{
    const Size ws = winSize();
    // Wrap-around limits of the 3x3 tile grid (each axis spans 3 screens).
    const float lowX        = -0.5f * ws.width - ws.width;              // -1.5 W
    const float highX       = ws.width + (ws.width + ws.width * 0.5f);  //  2.5 W
    const float lowY        = -0.5f * ws.height - ws.height;
    const float highY       = ws.height + (ws.height + ws.height * 0.5f);
    const float jumpToHighX = ws.width + ws.width * 0.5f;  //  1.5 W
    const float jumpToLowX  = -0.5f * ws.width;
    const float jumpToHighY = ws.height + ws.height * 0.5f;
    const float jumpToLowY  = -0.5f * ws.height;
    for (auto* child : _batchNode->getChildren())
    {
        child->setPosition(Vec2(child->getPosition().x - by0.x, child->getPosition().y - by0.y));
        if (lowX <= child->getPosition().x)
        {
            if (highX < child->getPosition().x)
                child->setPosition(Vec2(jumpToLowX, child->getPosition().y));
        }
        else
            child->setPosition(Vec2(jumpToHighX, child->getPosition().y));
        if (lowY <= child->getPosition().y)
        {
            if (highY < child->getPosition().y)
                child->setPosition(Vec2(child->getPosition().x, jumpToLowY));
        }
        else
            child->setPosition(Vec2(child->getPosition().x, jumpToHighY));
    }
}

}  // namespace mm
