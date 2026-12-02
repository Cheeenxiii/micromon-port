#include "game/ErrorScene.h"

using namespace ax;

namespace mm
{
// PORT: -[ErrorScene init]  @ 0x001d210c
bool ErrorScene::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[ErrorScene finish]  @ 0x001d2278
void ErrorScene::finish()
{
    TODO_PORT();
}

// PORT: +[ErrorScene scene]  @ 0x001d20bc
ax::Scene* ErrorScene::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
