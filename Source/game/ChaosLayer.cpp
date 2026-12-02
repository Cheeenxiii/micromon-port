#include "game/ChaosLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ChaosLayer init]  @ 0x001c6ea8
bool ChaosLayer::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[ChaosLayer loadBlack]  @ 0x001c6f70
void ChaosLayer::loadBlack()
{
    TODO_PORT();
}

// PORT: -[ChaosLayer loadSprite]  @ 0x001c70d4
void ChaosLayer::loadSprite()
{
    TODO_PORT();
}

// PORT: -[ChaosLayer nextSprite]  @ 0x001c7290
void ChaosLayer::nextSprite()
{
    TODO_PORT();
}

// PORT: -[ChaosLayer shakeSprite]  @ 0x001c751c
void ChaosLayer::shakeSprite()
{
    TODO_PORT();
}

// PORT: -[ChaosLayer fadingSpriteOut]  @ 0x001c76c8
void ChaosLayer::fadingSpriteOut()
{
    TODO_PORT();
}

// PORT: -[ChaosLayer finish]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ChaosLayer::finish()
{
  this->removeFromParentAndCleanup(1);
  return;
}

}  // namespace mm
