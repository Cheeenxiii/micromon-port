#include "game/FogTerrain.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[FogTerrain init]  @ 0x001a2cf0
bool FogTerrain::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[FogTerrain onEnter]
// PORT-AUTO
void FogTerrain::onEnter()
{
    ax::Layer::onEnter();
    this->spawnInitialFogs();
    this->updateFogsZ();
    this->schedule([this](float dt) {
        (void)dt;
        updateWind();
    }, 0.05f, "updateWind");
    return;
}

// PORT: -[FogTerrain spawnInitialFogs]  @ 0x001a2dd0
void FogTerrain::spawnInitialFogs()
{
    TODO_PORT();
}

// PORT: -[FogTerrain updateFogsZ]  @ 0x001a3114
void FogTerrain::updateFogsZ()
{
    TODO_PORT();
}

// PORT: -[FogTerrain updateWind]  @ 0x001a32c8
void FogTerrain::updateWind()
{
    TODO_PORT();
}

// PORT: -[FogTerrain moveBy:]  @ 0x001a37b8
void FogTerrain::moveBy(const ax::Vec2& by0)
{
    TODO_PORT();
}

// PORT: -[FogTerrain topBatch]  @ 0x001a3eb4
ax::Object* FogTerrain::topBatch()
{
    TODO_PORT();
    return nullptr;
}

// PORT: -[FogTerrain bottomBatch]  @ 0x001a3edc
ax::Object* FogTerrain::bottomBatch()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
