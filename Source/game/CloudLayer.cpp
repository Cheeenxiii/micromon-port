#include "game/CloudLayer.h"

using namespace ax;

namespace mm
{
// PORT: -[CloudLayer initWithMaxClouds:andMapSize:andDirection:andSource:]  @ 0x000d9cb4
bool CloudLayer::initWithMaxCloudsAndMapSizeAndDirectionAndSource(int clouds0,
                                                                  const ax::Size& size1,
                                                                  const ax::Vec2& direction2,
                                                                  int source3)
{
    TODO_PORT();
    return {};
}

// PORT: -[CloudLayer loadInitialClouds]  @ 0x000d9de8
void CloudLayer::loadInitialClouds()
{
    TODO_PORT();
}

// PORT: -[CloudLayer loadCache]  @ 0x000d9e30
void CloudLayer::loadCache()
{
    TODO_PORT();
}

// PORT: -[CloudLayer updateClouds:]  @ 0x000d9ee0
void CloudLayer::updateClouds(float clouds0)
{
    TODO_PORT();
}

// PORT: -[CloudLayer spawnCloudAtRandom:]  @ 0x000da284
void CloudLayer::spawnCloudAtRandom(bool random0)
{
    TODO_PORT();
}

// PORT: -[CloudLayer updateFromPlayerPosition:]  @ 0x000da530
void CloudLayer::updateFromPlayerPosition(const ax::Vec2& position0)
{
    TODO_PORT();
}

// PORT: -[CloudLayer killCloud:]  @ 0x000da64c
void CloudLayer::killCloud(ax::Object* cloud0)
{
    TODO_PORT();
}

// PORT: -[CloudLayer isCloudWithinMap:]  @ 0x000da6ec
bool CloudLayer::isCloudWithinMap(const std::string& map0)
{
    TODO_PORT();
    return {};
}

// PORT: -[CloudLayer getPositionForDirection:andCloud:]  @ 0x000da754
ax::Vec2 CloudLayer::getPositionForDirectionAndCloud(int direction0, ax::Object* cloud1)
{
    TODO_PORT();
    return {};
}

// PORT: -[CloudLayer getExtras]  @ 0x000daad4
ax::Object* CloudLayer::getExtras()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
