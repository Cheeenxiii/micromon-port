#include "game/Reboot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Reboot init]  @ 0x00018ff4
bool Reboot::init()
{
    if (!ax::Layer::init())
        return false;
    _tapAllowed = false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _blueBG = Sprite::create("RebootBlue.png");
    _redBG  = Sprite::create("RebootRed.png");
    _zero   = Sprite::create("Reboot0.png");
    _one    = Sprite::create("Reboot1.png");
    _two    = Sprite::create("Reboot2.png");

    Vec2 center(winSize().width * 0.5f, winSize().height * 0.5f);
    _blueBG->setPosition(center);
    _redBG->setPosition(center);
    _redBG->setScale(1.25f);
    _blueBG->setScale(1.25f);
    _two->setPosition(center);
    _one->setPosition(center);
    _zero->setPosition(center);
    addChild(_blueBG, 0);
    addChild(_redBG, 0);
    addChild(_zero, 1);
    addChild(_one, 1);
    addChild(_two, 1);
    _two->setVisible(false);
    _zero->setVisible(false);
    _redBG->setVisible(false);
    _blueBG->setOpacity(0);
    _one->setOpacity(0);
    _blueBG->runAction(Sequence::create(DelayTime::create(2.0f), FadeIn::create(2.0f), nullptr));
    _one->runAction(Sequence::create(DelayTime::create(2.0f), FadeIn::create(2.0f), nullptr));
    schedule([this](float) { doStuff(); }, 8.0f, "doStuff");
    schedule([this](float) { sound(); }, 1.5f, "sound");
    schedule([this](float) { change(); }, 0.55f, "change");
    return true;
}

// PORT: -[Reboot ccTouchesEnded:withEvent:]  @ 0x0001952c
void Reboot::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& touches, ax::Event* event)
{
    (void)touches;
    (void)event;
    if (!_tapAllowed)
        return;
    _tapAllowed = false;
    if (auto* title = GameTitle::scene())
        Director::getInstance()->replaceScene(TransitionFade::create(2.0f, title));
}

// PORT: -[Reboot doStuff]  @ 0x000195c0
void Reboot::doStuff()
{
    unschedule("doStuff");
    _one->setOpacity(0);
    _zero->setVisible(false);
    _one->setVisible(false);
    _blueBG->setVisible(false);
    _redBG->setVisible(true);
    _two->setVisible(true);
    unschedule("sound");
    unschedule("change");
    schedule([this](float) { finish(); }, 5.5f, "finish");
}

// PORT: -[Reboot finish]  @ 0x000196d0
void Reboot::finish()
{
    unschedule("finish");
    _redBG->runAction(FadeOut::create(6.0f));
    _two->runAction(FadeOut::create(6.0f));
    auto* words = Sprite::create("CreditsWords.png");
    // The x offset constants at 0x19934 / 0x19938 (15 / 30) are subtracted from the centre x.
    float x = winSize().width * 0.5f - (GameData::sharedData()->ipad() ? 30.0f : 15.0f);
    words->setPosition(Vec2(x, winSize().height * 0.5f));
    words->setOpacity(0);
    words->runAction(Sequence::create(DelayTime::create(5.0f), FadeIn::create(7.0f), nullptr));
    addChild(words, 100);
    schedule([this](float) { allowTap(); }, 15.0f, "allowTap");
}

// PORT: -[Reboot allowTap]  @ 0x0001993c
void Reboot::allowTap()
{
    unschedule("allowTap");
    _tapAllowed = true;
}

// PORT: -[Reboot sound]  @ 0x00019974
void Reboot::sound()
{
    Audio::shared().playEffect("AlarmSound.wav");
}

// PORT: -[Reboot change]  @ 0x000199b4
void Reboot::change()
{
    _one->setVisible(!_one->isVisible());
    _zero->setVisible(!_zero->isVisible());
}

// PORT: +[Reboot scene]  @ 0x00018fa4
ax::Scene* Reboot::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<Reboot>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
