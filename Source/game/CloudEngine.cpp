#include "game/CloudEngine.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 6)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[CloudEngine initWithMapSize:withObjectGroup:]  @ 0x000dabc0
bool CloudEngine::initWithMapSizeWithObjectGroup(const ax::Size& size0, ax::TMXObjectGroup* group1)
{
    if (!Node::init())
        return false;
    _emitters.clear();
    _clouds.clear();
    _group     = group1;  // not retained in the original either (owned by the tiled map)
    _mapSize   = size0;
    _killed    = false;
    _usingIPad = GameData::sharedData()->ipad();
    loadCache();
    loadBatchNode();
    loadGroupObjects();
    schedule([this](float dt) { updateClouds(dt); }, 0.05f, "updateClouds");
    schedule([this](float dt) {
        (void)dt;
        updateRespawn();
    }, 1.0f, "updateRespawn");
    return true;
}

// PORT: -[CloudEngine loadCache]  @ 0x000dad48
void CloudEngine::loadCache()
{
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(6);
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Clouds.plist");
    if (GameData::sharedData()->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[CloudEngine loadBatchNode]  @ 0x000dae10
void CloudEngine::loadBatchNode()
{
    _batch = SpriteBatchNode::create("Clouds.png");
    _batch->setPosition(Vec2::ZERO);
    addChild(_batch, 0);
}

// PORT: -[CloudEngine loadGroupObjects]  @ 0x000dae88
void CloudEngine::loadGroupObjects()
{
    // First pass: index the emitters by their _id.
    for (const auto& v : _group->getObjects())
    {
        const ValueMap& obj = asMap(v);
        if (at(obj, "_type").asString() == "Emitter")
            _emitters[at(obj, "_id").asInt()] = obj;
    }
    // Second pass: place the initial clouds. The original computes x * (1/64) * 32 + 16 on pixel coordinates;
    // Axmol's TMX object coordinates are already points, so that is x + 16.
    const float scale = _usingIPad ? 2.0f : 1.0f;
    for (const auto& v : _group->getObjects())
    {
        const ValueMap& obj = asMap(v);
        if (at(obj, "_type").asString() == "Cloud")
        {
            const float x = at(obj, "x").asFloat() + 16.0f;
            const float y = at(obj, "y").asFloat() + 16.0f;
            createCloudAtPositionWithTag(Vec2(x * scale, y * scale), at(obj, "_id").asInt());
        }
    }
}

// PORT: -[CloudEngine updateClouds:]  @ 0x000db1f0
void CloudEngine::updateClouds(float clouds0)
{
    if (_killed)
        return;
    const float scale = _usingIPad ? 2.0f : 1.0f;
    for (auto* cloud : _clouds)
    {
        auto it = _emitters.find(cloud->getTag());
        if (it == _emitters.end())
            continue;  // the original would send messages to nil here
        const ValueMap& emitter = it->second;
        const auto dir          = split(at(emitter, "_direction").asString(), ",");  // e.g. "1,0"
        const float dx          = dir.size() > 0 ? Value(dir[0]).asFloat() : 0.0f;
        const float dy          = dir.size() > 1 ? Value(dir[1]).asFloat() : 0.0f;
        const float speed       = at(emitter, "_speed").asFloat();
        const float mx          = dx * speed * 18.0f * scale * clouds0;
        const float my          = dy * speed * 18.0f * scale * clouds0;
        cloud->setPosition(Vec2(mx + cloud->getPositionX(), my + cloud->getPositionY()));
    }
}

// PORT: -[CloudEngine updateRespawn]  @ 0x000db4a4
void CloudEngine::updateRespawn()
{
    if (_killed)
        return;
    ax::Vector<Sprite*> toKill;
    for (auto* cloud : _clouds)
    {
        if (!isCloudWithinMap(cloud))
        {
            if (extraTag(cloud) < 1)
                toKill.pushBack(cloud);
            else
                setExtraTag(cloud, extraTag(cloud) - 1);
        }
    }
    for (auto* cloud : toKill)
        killCloud(cloud);
}

// PORT: -[CloudEngine updateFromPlayerPosition:]  @ 0x000db6a0
void CloudEngine::updateFromPlayerPosition(const ax::Vec2& position0)
{
    // Clouds only live in the batch node while they intersect the screen around the player.
    const Size win = winSize();
    const Rect view(position0.x - win.width * 0.5f, position0.y - win.height * 0.5f, win.width, win.height);
    for (auto* cloud : _clouds)
    {
        const bool visible = view.intersectsRect(cloud->getBoundingBox());
        if (visible)
        {
            if (!cloud->getParent())
                _batch->addChild(cloud, 0);
        }
        else if (cloud->getParent())
        {
            cloud->removeFromParentAndCleanup(true);
        }
    }
}

// PORT: -[CloudEngine createCloudAtPosition:withTag:]  @ 0x000db918
void CloudEngine::createCloudAtPositionWithTag(const ax::Vec2& position0, int tag1)
{
    auto it = _emitters.find(tag1);
    if (it == _emitters.end())
        return;
    const auto files = split(at(it->second, "_files").asString(), ",");  // e.g. "Cloud1.png,Cloud2.png,Cloud3.png"
    if (files.empty())
        return;
    int idx          = static_cast<int>(randomUniform(static_cast<uint32_t>(files.size())));
    std::string name = files[idx];
    if (2 < idx)
        name = files[0];
    if (lowercase(name) == "cloud4.png")
        name = "Cloud1.png";
    auto* cloud = Sprite::createWithSpriteFrameName(name);
    cloud->setPosition(position0);
    cloud->setTag(tag1);
    setExtraTag(cloud, 4);
    cloud->setOpacity(0x99);
    _batch->addChild(cloud, 0);
    _clouds.pushBack(cloud);
}

// PORT: -[CloudEngine createCloudAtEmitter:]  @ 0x000dbb10
void CloudEngine::createCloudAtEmitter(int emitter0)
{
    auto it = _emitters.find(emitter0);
    if (it == _emitters.end())
        return;
    const float scale = _usingIPad ? 2.0f : 1.0f;
    const float x     = at(it->second, "x").asFloat() + 16.0f;  // see loadGroupObjects for the coordinate conversion
    const float y     = at(it->second, "y").asFloat() + 16.0f;
    createCloudAtPositionWithTag(Vec2(x * scale, y * scale), emitter0);
}

// PORT: -[CloudEngine killCloud:]  @ 0x000dbc48
void CloudEngine::killCloud(ax::Sprite* cloud0)
{
    const int tag = cloud0->getTag();
    cloud0->retain();
    if (cloud0->getParent() == _batch)  // culled clouds are no longer in the batch node
        _batch->removeChild(cloud0, true);
    _clouds.eraseObject(cloud0);
    cloud0->release();
    createCloudAtEmitter(tag);
}

// PORT: -[CloudEngine isCloudWithinMap:]  @ 0x000dbcc0
bool CloudEngine::isCloudWithinMap(ax::Sprite* cloud0)
{
    const float scale = _usingIPad ? 2.0f : 1.0f;
    const Rect map(0, 0, _mapSize.width * scale, _mapSize.height * scale);
    return cloud0->getBoundingBox().intersectsRect(map);
}

// PORT: -[CloudEngine kill]  @ 0x000dbd58
void CloudEngine::kill()
{
    unschedule("updateClouds");
    // Quirk kept: the original unschedules @selector(updateRespawn:) (with a colon), which does not exist, so
    // updateRespawn stays scheduled; it is guarded by _killed.
    ax::Vector<Sprite*> removed;
    for (auto* cloud : _clouds)
    {
        removeChild(cloud, true);  // clouds are children of the batch node, not of self: effectively a no-op
        removed.pushBack(cloud);
    }
    for (auto* cloud : removed)
        _clouds.eraseObject(cloud);
    removed.clear();
    _clouds.clear();
    _emitters.clear();
    _killed = true;
}

}  // namespace mm
