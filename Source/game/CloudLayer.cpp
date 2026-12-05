#include "game/CloudLayer.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CloudLayer initWithMaxClouds:andMapSize:andDirection:andSource:]  @ 0x000d9cb4
bool CloudLayer::initWithMaxCloudsAndMapSizeAndDirectionAndSource(int clouds0,
                                                                  const ax::Size& size1,
                                                                  const ax::Vec2& direction2,
                                                                  int source3)
{
    if (!Node::init())
        return false;
    _clouds.clear();
    _speedTable.clear();
    _max       = clouds0;
    _mapSize   = size1;
    _direction = direction2;
    _source    = source3;
    loadCache();
    loadInitialClouds();
    schedule([this](float dt) { updateClouds(dt); }, 0.025f, "updateClouds");
    return true;
}

// PORT: -[CloudLayer loadInitialClouds]  @ 0x000d9de8
void CloudLayer::loadInitialClouds()
{
    for (int i = 0; i < _max; ++i)
        spawnCloudAtRandom(true);
}

// PORT: -[CloudLayer loadCache]  @ 0x000d9e30
void CloudLayer::loadCache()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Clouds.plist");
    _batch = SpriteBatchNode::create("Clouds.png");
    _batch->setPosition(Vec2::ZERO);
    addChild(_batch, 0);
}

// PORT: -[CloudLayer updateClouds:]  @ 0x000d9ee0
void CloudLayer::updateClouds(float clouds0)
{
    ax::Vector<Sprite*> toKill;
    for (auto* cloud : _clouds)
    {
        // Clouds drift along the layer's direction, each at its own speed.
        auto it           = _speedTable.find(extraTag(cloud));
        const float speed = it != _speedTable.end() ? it->second : 0.0f;
        const float moveX = _direction.x * 0.5f * speed * 25.0f * clouds0;
        const float moveY = _direction.y * 0.5f * speed * 25.0f * clouds0;
        cloud->setPosition(Vec2(cloud->getPositionX() + moveX, cloud->getPositionY() + moveY));
        if (!isCloudWithinMap(cloud))
        {
            // A cloud that left the map lingers for its tag's worth of updates before it is replaced.
            if (cloud->getTag() < 1)
                toKill.pushBack(cloud);
            else
                cloud->setTag(cloud->getTag() - 1);
        }
    }
    for (auto* cloud : toKill)
    {
        killCloud(cloud);
        spawnCloudAtRandom(false);
    }
}

// PORT: -[CloudLayer spawnCloudAtRandom:]  @ 0x000da284
void CloudLayer::spawnCloudAtRandom(bool random0)
{
    auto* cloud = spriteWithFrameName(nsformat("Cloud%d.png", static_cast<int>(randomUniform(4)) + 1));
    Vec2 position;
    if (random0)
    {
        // Initial clouds are scattered over the whole map.
        position.x = static_cast<float>(randomUniform(static_cast<uint32_t>(static_cast<int>(_mapSize.width))));
        position.y = static_cast<float>(randomUniform(static_cast<uint32_t>(static_cast<int>(_mapSize.height))));
    }
    else
    {
        position = getPositionForDirectionAndCloud(_source, cloud);
    }
    cloud->setPosition(position);
    cloud->setTag(280);
    cloud->setOpacity(0xa0);
    _batch->addChild(cloud);
    _clouds.pushBack(cloud);
    // Not unique per cloud: the speed table is keyed by this number.
    const int tag = static_cast<int>(randomUniform(100) + randomUniform(25) + randomUniform(80) + randomUniform(30));
    setExtraTag(cloud, tag);
    _speedTable[tag] = static_cast<float>(static_cast<double>(randomUniform(8)) * 0.25 + 1.0);
}

// PORT: -[CloudLayer updateFromPlayerPosition:]  @ 0x000da530
void CloudLayer::updateFromPlayerPosition(const ax::Vec2& position0)
{
    // Only the clouds within 600 points of the player are shown.
    for (auto* cloud : _clouds)
        cloud->setVisible(position0.distance(cloud->getPosition()) < 600.0f);
}

// PORT: -[CloudLayer killCloud:]  @ 0x000da64c
void CloudLayer::killCloud(ax::Sprite* cloud0)
{
    cloud0->retain();
    _batch->removeChild(cloud0, true);
    _clouds.eraseObject(cloud0);
    _speedTable.erase(extraTag(cloud0));
    cloud0->release();
}

// PORT: -[CloudLayer isCloudWithinMap:]  @ 0x000da6ec
bool CloudLayer::isCloudWithinMap(ax::Sprite* cloud0)
{
    return cloud0->getBoundingBox().intersectsRect(Rect(0, 0, _mapSize.width, _mapSize.height));
}

// PORT: -[CloudLayer getPositionForDirection:andCloud:]  @ 0x000da754
ax::Vec2 CloudLayer::getPositionForDirectionAndCloud(int direction0, ax::Sprite* cloud1)
{
    // A new cloud starts just outside the map edge it drifts in from: 0 top, 1 right, 2 left, 3 bottom,
    // 4 and 6 the upper and lower half of the right edge, 5 the upper half of the left edge, 7 the bottom
    // edge shifted three cloud widths to the left.
    const auto extras = getExtras();
    const int extra1  = extras[1];
    const int extra3  = extras[3];
    if (direction0 < 0 || direction0 > 7)
        return Vec2::ZERO;  // the original leaves the result unset here
    const int width    = static_cast<int>(_mapSize.width);
    const int height   = static_cast<int>(_mapSize.height);
    const Size size    = cloud1 ? cloud1->getContentSize() : Size::ZERO;
    const auto randomX = [&]() { return static_cast<float>(randomUniform(static_cast<uint32_t>(width))); };
    switch (direction0)
    {
    case 0:
        return Vec2(randomX(), static_cast<float>(height) + size.height * 0.5f);
    case 1:
        return Vec2(static_cast<float>(width) + size.width * 0.5f,
                    static_cast<float>(randomUniform(static_cast<uint32_t>(height))));
    case 2:
        return Vec2(-(size.width * 0.5f),
                    static_cast<float>(randomUniform(static_cast<uint32_t>(height + extra3)) + extra1));
    case 3:
        return Vec2(randomX(), -(size.height * 0.5f));
    case 4:
        return Vec2(static_cast<float>(width) + size.width * 0.5f,
                    static_cast<float>(randomUniform(static_cast<uint32_t>(height / 2)) + height / 2));
    case 5:
        return Vec2(-(size.width * 0.5f),
                    static_cast<float>(randomUniform(static_cast<uint32_t>(height / 2)) + height / 2));
    case 6:
        return Vec2(static_cast<float>(width) + size.width * 0.5f,
                    static_cast<float>(randomUniform(static_cast<uint32_t>(height / 2))));
    default:  // 7
        return Vec2(randomX() - size.width * 3.0f, -(size.height * 0.5f));
    }
}

// PORT: -[CloudLayer getExtras]  @ 0x000daad4
std::vector<int> CloudLayer::getExtras()
{
    // Only used for the left edge (direction 2): on this map the band clouds enter from starts 60 points
    // higher and is 310 points shorter.
    const bool special = GameData::sharedData()->mapName() == "aera_seccion_1";
    return {0, special ? 60 : 0, 0, special ? -310 : 0};
}

}  // namespace mm
