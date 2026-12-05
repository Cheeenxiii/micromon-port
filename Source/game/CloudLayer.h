#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

#include <map>
#include <vector>

namespace mm
{
class CloudLayer : public ax::Node
{
public:
    CloudLayer()           = default;
    ~CloudLayer() override = default;

    bool initWithMaxCloudsAndMapSizeAndDirectionAndSource(
        int clouds0,
        const ax::Size& size1,
        const ax::Vec2& direction2,
        int source3);                       // -[CloudLayer initWithMaxClouds:andMapSize:andDirection:andSource:]
    void loadInitialClouds();               // -[CloudLayer loadInitialClouds]
    void loadCache();                       // -[CloudLayer loadCache]
    void updateClouds(float clouds0);       // -[CloudLayer updateClouds:]
    void spawnCloudAtRandom(bool random0);  // -[CloudLayer spawnCloudAtRandom:]
    void updateFromPlayerPosition(const ax::Vec2& position0);  // -[CloudLayer updateFromPlayerPosition:]
    void killCloud(ax::Sprite* cloud0);                        // -[CloudLayer killCloud:]
    bool isCloudWithinMap(ax::Sprite* cloud0);                 // -[CloudLayer isCloudWithinMap:]
    ax::Vec2 getPositionForDirectionAndCloud(int direction0,
                                             ax::Sprite* cloud1);  // -[CloudLayer getPositionForDirection:andCloud:]
    std::vector<int> getExtras();                                  // -[CloudLayer getExtras]

protected:
    // The original CCNode category's extraTag, kept per cloud (Axmol nodes have no extraTag).
    static int extraTag(ax::Sprite* s) { return static_cast<int>(reinterpret_cast<intptr_t>(s->getUserData())); }
    static void setExtraTag(ax::Sprite* s, int v) { s->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(v))); }

    ax::Vector<ax::Sprite*> _clouds;       // 0xe8
    std::map<int, float> _speedTable{};    // 0xec (speed factor per cloud, keyed by the cloud's extraTag)
    int _max{};                            // 0xf0
    ax::Size _mapSize{};                   // 0xf4
    ax::Vec2 _direction{};                 // 0xfc
    int _source{};                         // 0x104
    ax::SpriteBatchNode* _batch{nullptr};  // 0x108
};
}  // namespace mm
