#include "game/SplashScreen.h"

using namespace ax;

namespace mm
{
// PORT: -[SplashScreen init]  @ 0x00044a84
bool SplashScreen::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[SplashScreen onEnter]  @ 0x00044aec
void SplashScreen::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[SplashScreen sound]  @ 0x00044e88
void SplashScreen::sound()
{
    TODO_PORT();
}

// PORT: -[SplashScreen two]  @ 0x00044ec8
void SplashScreen::two()
{
    TODO_PORT();
}

// PORT: -[SplashScreen three]  @ 0x00044fe8
void SplashScreen::three()
{
    TODO_PORT();
}

// PORT: -[SplashScreen four]  @ 0x000450bc
void SplashScreen::four()
{
    TODO_PORT();
}

// PORT: +[SplashScreen scene]  @ 0x00044a34
ax::Scene* SplashScreen::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
