#include "game/LoadingScreen.h"

using namespace ax;

namespace mm
{
// PORT: -[LoadingScreen init]  @ 0x0019c7e0
bool LoadingScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[LoadingScreen onEnter]  @ 0x0019c8bc
void LoadingScreen::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[LoadingScreen startLoading]  @ 0x0019c928
void LoadingScreen::startLoading()
{
    TODO_PORT();
}

// PORT: -[LoadingScreen loadBackground]  @ 0x0019c99c
void LoadingScreen::loadBackground()
{
    TODO_PORT();
}

// PORT: +[LoadingScreen scene]  @ 0x0019c790
ax::Scene* LoadingScreen::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
