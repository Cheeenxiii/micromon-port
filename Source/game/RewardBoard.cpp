#include "game/RewardBoard.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[RewardBoard init]  @ 0x00020a68
bool RewardBoard::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[RewardBoard onEnter]  @ 0x00020c94
void RewardBoard::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[RewardBoard loadBackground]  @ 0x00020dc0
void RewardBoard::loadBackground()
{
    TODO_PORT();
}

// PORT: -[RewardBoard loadBackgroundIcons]  @ 0x00020e8c
void RewardBoard::loadBackgroundIcons()
{
    TODO_PORT();
}

// PORT: -[RewardBoard loadBars]  @ 0x00021084
void RewardBoard::loadBars()
{
    TODO_PORT();
}

// PORT: -[RewardBoard loadInitialMenu]  @ 0x00021218
void RewardBoard::loadInitialMenu()
{
    TODO_PORT();
}

// PORT: -[RewardBoard loadMenu]  @ 0x000213c4
void RewardBoard::loadMenu()
{
    TODO_PORT();
}

// PORT: -[RewardBoard loadArrows]  @ 0x000216c4
void RewardBoard::loadArrows()
{
    TODO_PORT();
}

// PORT: -[RewardBoard buttonPressed:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void RewardBoard::buttonPressed(ax::Object* pressed0)
{
  return;
}

// PORT: -[RewardBoard toRewardsPressed]  @ 0x000219e8
void RewardBoard::toRewardsPressed()
{
    TODO_PORT();
}

// PORT: -[RewardBoard toArenaPressed]  @ 0x00021aa8
void RewardBoard::toArenaPressed()
{
    TODO_PORT();
}

// PORT: -[RewardBoard rightPressed]  @ 0x00021b68
void RewardBoard::rightPressed()
{
    TODO_PORT();
}

// PORT: -[RewardBoard leftPressed]  @ 0x00021c78
void RewardBoard::leftPressed()
{
    TODO_PORT();
}

// PORT: -[RewardBoard repositionScrollingTexture]  @ 0x00021d80
void RewardBoard::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[RewardBoard barsWantToBuyDiamonds]  @ 0x00021e5c
void RewardBoard::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[RewardBoard barsWantToBuyGold]  @ 0x00021ee8
void RewardBoard::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[RewardBoard barsCloseButtonPressed]  @ 0x00021f74
void RewardBoard::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: +[RewardBoard scene]  @ 0x00020a18
ax::Scene* RewardBoard::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
