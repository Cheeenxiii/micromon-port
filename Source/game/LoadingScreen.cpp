#include "game/LoadingScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LoadingScreen init]  @ 0x0019c7e0
bool LoadingScreen::init()
{
    if (!ax::Layer::init())
        return false;
    auto* gd = GameData::sharedData();
    gd->setWillLoadSavedData(false);
    Audio::shared().stopBackgroundMusic();
    loadBackground();
    GameData::sharedData()->loadGame();
    GameData::sharedData()->setTempBGMBeingPlayed("");
    return true;
}

// PORT: -[LoadingScreen onEnter]  @ 0x0019c8bc
void LoadingScreen::onEnter()
{
    ax::Layer::onEnter();
    // [CCDirector drawScene]: no equivalent. The original draws the loading image once before it starts loading.
    startLoading();
}

// PORT: -[LoadingScreen startLoading]  @ 0x0019c928
void LoadingScreen::startLoading()
{
    unschedule("startLoading");
    Director::getInstance()->replaceScene(Game::scene());
}

// PORT: -[LoadingScreen loadBackground]  @ 0x0019c99c
void LoadingScreen::loadBackground()
{
    auto* sprite = Sprite::create("General_Loading.png");
    sprite->setAnchorPoint(Vec2(1.0f, 0.0f));
    sprite->setPosition(Vec2(winSize().width, 0.0f));
    addChild(sprite, 0);
}

// PORT: +[LoadingScreen scene]  @ 0x0019c790
ax::Scene* LoadingScreen::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<LoadingScreen>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
