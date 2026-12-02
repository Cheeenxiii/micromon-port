#include "game/ErrorScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ErrorScene init]  @ 0x001d210c
bool ErrorScene::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[ErrorScene finish]
// PORT-AUTO: tools/codegen/transpile.py (review)
void ErrorScene::finish()
{
  this->unschedule("finish");
                    /* WARNING: Subroutine does not return */
  _exit(0);
}

// PORT: +[ErrorScene scene]  @ 0x001d20bc
ax::Scene* ErrorScene::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
