#include "game/WaterGlow.h"

using namespace ax;

namespace mm
{
// PORT: -[WaterGlow init]  @ 0x000e6748
bool WaterGlow::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[WaterGlow loadInitialGlows]  @ 0x000e67e4
void WaterGlow::loadInitialGlows()
{
    TODO_PORT();
}

// PORT: -[WaterGlow spawnGlow]  @ 0x000e6830
void WaterGlow::spawnGlow()
{
    TODO_PORT();
}

// PORT: -[WaterGlow removeGlow:]  @ 0x000e6b78
void WaterGlow::removeGlow(ax::Object* glow0)
{
    TODO_PORT();
}

// PORT: -[WaterGlow batchNode]  @ 0x000e6bbc
ax::Object* WaterGlow::batchNode()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[WaterGlow canSpawn]  @ 0x000e6be4
bool WaterGlow::canSpawn()
{
    TODO_PORT(); return {};
}

}  // namespace mm
