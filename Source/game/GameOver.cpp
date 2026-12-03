#include "game/GameOver.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[GameOver init]  @ 0x001b3d58
bool GameOver::init()
{
    if (!ax::Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    loadSprite();
    playMusic();
    _tapAllowed = false;
    _tapped     = false;
    schedule([this](float) { allowTap(); }, 3.0f, "allowTap");
    return true;
}

// PORT: -[GameOver loadTap]  @ 0x001b3e04
void GameOver::loadTap()
{
    unschedule("loadTap");
    auto* sprite = Sprite::create("UITutorialTap.png");
    float y      = GameData::sharedData()->ipad() ? 120.0f : 60.0f;
    sprite->setPosition(Vec2(winSize().width * 0.5f, y));
    addChild(sprite, 100);
    sprite->setOpacity(0);
    sprite->runAction(RepeatForever::create(Sequence::create(FadeTo::create(0.7f, 255), FadeTo::create(0.7f, 90), nullptr)));
}

// PORT: -[GameOver loadSprite]  @ 0x001b3fc0
void GameOver::loadSprite()
{
    auto* sprite = Sprite::create("GameOver.png");
    sprite->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(sprite, 0);
    sprite->setOpacity(0);
    sprite->runAction(Sequence::create(DelayTime::create(2.0f), FadeIn::create(1.5f), nullptr));
    schedule([this](float) { loadTap(); }, 3.0f, "loadTap");
}

// PORT: -[GameOver playMusic]  @ 0x001b4158
void GameOver::playMusic()
{
    Audio::shared().playBackgroundMusic("GameTitleBGM.wav", true);
    GameData::sharedData()->setTempBGMBeingPlayed("GameTitleBGM.wav");
}

// PORT: -[GameOver allowTap]
// PORT-AUTO: tools/codegen/transpile.py (review)
void GameOver::allowTap()
{
  this->unschedule("allowTap");
  _tapAllowed = 1;
  return;
}

// PORT: -[GameOver ccTouchesEnded:withEvent:]  @ 0x001b4200
void GameOver::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_tapAllowed)
        return;
    if (!_tapped)
    {
        _tapped = true;
        Audio::shared().playEffect("UI Select Option.wav");
        Director::getInstance()->replaceScene(TransitionFade::create(1.5f, GameTitle::scene()));
    }
}

// PORT: +[GameOver scene]  @ 0x001b3d08
ax::Scene* GameOver::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<GameOver>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
