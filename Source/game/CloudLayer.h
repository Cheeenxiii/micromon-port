#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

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
    void killCloud(ax::Object* cloud0);                        // -[CloudLayer killCloud:]
    bool isCloudWithinMap(const std::string& map0);            // -[CloudLayer isCloudWithinMap:]
    ax::Vec2 getPositionForDirectionAndCloud(int direction0,
                                             ax::Object* cloud1);  // -[CloudLayer getPositionForDirection:andCloud:]
    ax::Object* getExtras();                                       // -[CloudLayer getExtras]

protected:
    ax::ValueVector _clouds{};             // 0xe8
    ax::ValueMap _speedTable{};            // 0xec
    int _max{};                            // 0xf0
    ax::Size _mapSize{};                   // 0xf4
    ax::Vec2 _direction{};                 // 0xfc
    int _source{};                         // 0x104
    ax::SpriteBatchNode* _batch{nullptr};  // 0x108
};
}  // namespace mm
