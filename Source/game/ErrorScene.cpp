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
    if (!ax::Layer::init())
        return false;
    auto* label = Label::createWithSystemFont("Failed to load B002_NPC01.png texture!!", "Arial", 18.0f);
    label->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(label, 100);
    schedule([this](float) { finish(); }, 25.0f, "finish");
    return true;
}

// PORT: -[ErrorScene finish]
void ErrorScene::finish()
{
    this->unschedule("finish");
    // The original quits the app after showing the message.
    _exit(0);
}

// PORT: +[ErrorScene scene]  @ 0x001d20bc
ax::Scene* ErrorScene::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<ErrorScene>());
    return scene;
}

}  // namespace mm
