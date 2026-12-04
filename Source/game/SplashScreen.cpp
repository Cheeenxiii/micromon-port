#include "game/SplashScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SplashScreen init]  @ 0x00044a84
bool SplashScreen::init()
{
    // [CCTextureCache startDisposalPoolNamed:@"splashscreen"]: Axmol has no disposal pools.
    return ax::Layer::init();
}

// PORT: -[SplashScreen onEnter]  @ 0x00044aec
void SplashScreen::onEnter()
{
    ax::Layer::onEnter();
    // Two logos, one after the other: the first pops in (scale 1.3 to 1.0) with a sound.
    const Size ws = winSize();
    _splash1      = Sprite::create("splashscreen1.png");
    _splash2      = Sprite::create("splashscreen2.png");
    _splash1->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    _splash2->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_splash1, 0);
    addChild(_splash2, 0);
    _splash1->setScale(1.3f);
    _splash1->setOpacity(0);
    _splash2->setOpacity(0);
    _splash1->runAction(Sequence::create(DelayTime::create(0.9f), CallFunc::create([this] { sound(); }),
                                         FadeTo::create(0.15f, 255), DelayTime::create(2.5f),
                                         CallFunc::create([this] { two(); }), nullptr));
    _splash1->runAction(Sequence::create(DelayTime::create(0.9f), ScaleTo::create(0.15f, 1.0f), nullptr));
}

// PORT: -[SplashScreen sound]  @ 0x00044e88
void SplashScreen::sound()
{
    Audio::shared().playEffect("UI Open Menu.wav");
}

// PORT: -[SplashScreen two]  @ 0x00044ec8
void SplashScreen::two()
{
    _splash1->runAction(FadeOut::create(0.1f));
    _splash2->runAction(Sequence::create(DelayTime::create(0.1f), FadeTo::create(0.15f, 255), DelayTime::create(2.0f),
                                         CallFunc::create([this] { three(); }), nullptr));
}

// PORT: -[SplashScreen three]  @ 0x00044fe8
void SplashScreen::three()
{
    _splash2->runAction(Sequence::create(FadeOut::create(0.2f), DelayTime::create(0.3f),
                                         CallFunc::create([this] { four(); }), nullptr));
}

// PORT: -[SplashScreen four]  @ 0x000450bc
void SplashScreen::four()
{
    if (Scene* title = GameTitle::scene())
        Director::getInstance()->replaceScene(title);
}

// PORT: +[SplashScreen scene]  @ 0x00044a34
ax::Scene* SplashScreen::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<SplashScreen>());
    return scene;
}

}  // namespace mm
