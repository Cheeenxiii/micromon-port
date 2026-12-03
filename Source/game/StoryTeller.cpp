#include "game/StoryTeller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace
{
// [dialog displayDialogWithText:t andPosition:p andPortrait:nil andName:nil andPortraitDirection:nil]
void showText(mm::DialogManager* d, const char* text, const char* pos)
{
    d->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(text, pos, "", "", "");
}
// ccScaleTo / sprite scale constants: iPhone value, iPad-retina value (read from the binary).
float retinaScale(float phone, float retina)
{
    return mm::GameData::sharedData()->ipadRetina() ? retina : phone;
}
}  // namespace

namespace mm
{
// PORT: -[StoryTeller init]  @ 0x0019ac68
bool StoryTeller::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"storyteller"]: no equivalent.
    _finishing = false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    GameData::sharedData()->setWillStartNewGame(false);
    GameData::sharedData()->resetAllData();
    _step = 0;
    Audio::shared().stopBackgroundMusic();
    loadDialog();
    start();
    loadSkipButton();
    return true;
}

// PORT: -[StoryTeller loadSkipButton]  @ 0x0019adc0
void StoryTeller::loadSkipButton()
{
    auto* item = MenuItemImage::create("StorySkip1.png", "StorySkip2.png",
                                       [this](ax::Object* s) { skip(static_cast<Node*>(s)); });
    item->setAnchorPoint(Vec2(0.0f, 1.0f));
    auto* menu = Menu::create(item, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 99);
    bool ipad    = GameData::sharedData()->ipad();
    double inset = ipad ? 10.0 : 5.0;
    item->setPosition(Vec2(ipad ? 10.0f : 5.0f, static_cast<float>(winSize().height - inset)));
    item->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[StoryTeller skip:]  @ 0x0019afa8
void StoryTeller::skip(ax::Node* skip0)
{
    Audio::shared().playEffect("UI Back.wav");
    skip0->setVisible(false);
    _finishing = true;
    unschedule("finalSlide");
    schedule([this](float) { goToProfileCreation(); }, 1.5f, "goToProfileCreation");
    Audio::shared().stopBackgroundMusic();
    if (auto* slide = getChildByTag(0x32))
    {
        slide->stopAllActions();
        slide->runAction(FadeOut::create(0.5f));
    }
    schedule([this](float) { tiledAnimation(); }, 0.2f, "tiledAnimation");
    _step = 0xe;
}

// PORT: -[StoryTeller loadDialog]  @ 0x0019b114
void StoryTeller::loadDialog()
{
    _dialog = mm::create<DialogManager>();
    _dialog->setPosition(Vec2::ZERO);
    addChild(_dialog, 100);
}

// PORT: -[StoryTeller start]  @ 0x0019b184
void StoryTeller::start()
{
    Audio::shared().playBackgroundMusic("StoryBGM.mp3");
    auto* slide = Sprite::create("Slide1.png");
    slide->setOpacity(0);
    slide->runAction(FadeIn::create(3.0f));
    slide->setTag(10);
    addChild(slide, 0);
    showText(_dialog, "<br><br>It  all started with a mysterious App...", "Bottom");
    _step = 1;
    slide->setScale(retinaScale(1.0f, 2.0f));
    slide->setAnchorPoint(Vec2(0.7f, 0.2f));
    centerSprite(slide);
    slide->runAction(ScaleTo::create(13.0f, retinaScale(1.7f, 3.4f)));
}

// PORT: -[StoryTeller centerSprite:]  @ 0x0019b3a0
void StoryTeller::centerSprite(ax::Node* sprite0)
{
    Size ws = winSize();
    Vec2 a  = sprite0->getAnchorPoint();
    sprite0->setPosition(Vec2(ws.width * a.x, ws.height * a.y));
}

// PORT: -[StoryTeller dismissDialog]  @ 0x0019b4a4
void StoryTeller::dismissDialog()
{
    if (_dialog->isActive())
        _dialog->clearExistingDialogs();
    auto centered = [](const char* file, int) {
        auto* s = Sprite::create(file);
        s->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
        s->setOpacity(0);
        return s;
    };
    switch (_step)
    {
    case 1:
        showText(_dialog, "<br><br>On a normal night...", "Bottom");
        _step = 2;
        break;
    case 2:
        showText(_dialog, "<br><br>The player, wondering what just happened, grabbed his phone...", "Bottom");
        _step = 3;
        break;
    case 3:
    {
        if (auto* n = getChildByTag(10))
        {
            n->stopAllActions();
            n->runAction(FadeTo::create(0.01f, 0));
        }
        auto* s = centered("Slide2.png", 0x14);
        s->runAction(FadeIn::create(3.0f));
        s->setTag(0x14);
        addChild(s, 0);
        showText(_dialog, "<br><br>The screen lit up the room, gripped The Player and dragged him into the phone.",
                 "Bottom");
        _step = 4;
        s->setScale(retinaScale(1.0f, 2.0f));
        s->setAnchorPoint(Vec2(0.7f, 0.4f));
        centerSprite(s);
        s->runAction(ScaleTo::create(13.0f, retinaScale(1.9f, 3.8f)));
        break;
    }
    case 4:
        showText(_dialog, "<br><br>Little did he know, he was the \"chosen one\".", "Bottom");
        _step = 5;
        break;
    case 5:
        if (auto* n = getChildByTag(0x14))
        {
            n->stopAllActions();
            n->runAction(FadeTo::create(0.01f, 0));
        }
        showText(_dialog,
                 "Once inside, the Player found himself in a peaceful and quiet place, Pixekai. A digital place "
                 "filled with mysteries and wonders.",
                 "Center");
        _step = 6;
        break;
    case 6:
        // Quirk kept: tag 0x1e is never assigned to a node in this class (messaging nil).
        if (auto* n = getChildByTag(0x1e))
        {
            n->stopAllActions();
            n->runAction(FadeTo::create(0.25f, 0));
        }
        showText(_dialog, "... but he had a feeling he wasn't alone.", "Center");
        _step = 7;
        break;
    case 7:
        showText(_dialog, "and all of this happened after that day.", "Center");
        _step = 8;
        break;
    case 8:
        showText(_dialog, "... A few years back a tragic catastrophe struck Pixekai...", "Center");
        _step = 9;
        break;
    case 9:
    {
        auto* s = centered("Slide4.png", 0x28);
        s->runAction(FadeIn::create(1.0f));
        s->setTag(0x28);
        addChild(s, 0);
        showText(_dialog,
                 "<br><br>A Colossus destroyed the town with beams of light so powerful it brought the light of day "
                 "into the night.",
                 "Bottom");
        _step = 10;
        s->setScale(retinaScale(1.0f, 2.0f));
        s->setAnchorPoint(Vec2(0.45f, 0.8f));
        centerSprite(s);
        s->runAction(ScaleTo::create(11.0f, retinaScale(2.3f, 4.6f)));
        break;
    }
    case 10:
        if (auto* n = getChildByTag(0x28))
        {
            n->stopAllActions();
            n->runAction(FadeTo::create(0.7f, 0));
        }
        showText(_dialog,
                 "The World of Pixekai is not as peaceful as it seems. There are more mysteries yet to be revealed...",
                 "Center");
        _step = 0xb;
        break;
    case 0xb:
    {
        auto* s = centered("Slide5.png", 0x32);
        s->runAction(FadeIn::create(1.0f));
        s->setTag(0x32);
        addChild(s, 0);
        _step = 0xc;
        s->setScale(retinaScale(1.0f, 2.0f));
        break;
    }
    default:
        break;
    }
}

// PORT: -[StoryTeller doLogic]
// PORT-AUTO
void StoryTeller::doLogic()
{
    return;
}

// PORT: -[StoryTeller finalSlide]  @ 0x0019bed0
void StoryTeller::finalSlide()
{
    if (_finishing)
        return;
    unschedule("finalSlide");
    _finishing = true;
    schedule([this](float) { goToProfileCreation(); }, 2.5f, "goToProfileCreation");
    Audio::shared().stopBackgroundMusic();
    if (auto* slide = getChildByTag(0x32))
    {
        slide->stopAllActions();
        slide->runAction(FadeOut::create(1.5f));
    }
    schedule([this](float) { tiledAnimation(); }, 1.7f, "tiledAnimation");
}

// PORT: -[StoryTeller ccTouchesEnded:withEvent:]  @ 0x0019bfe4
void StoryTeller::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (_step == 0xd)
    {
        if (_finishing)
            return;
        _finishing = true;
        unschedule("finalSlide");
        schedule([this](float) { goToProfileCreation(); }, 2.5f, "goToProfileCreation");
        Audio::shared().stopBackgroundMusic();
        if (auto* slide = getChildByTag(0x32))
        {
            slide->stopAllActions();
            slide->runAction(FadeOut::create(1.5f));
        }
        schedule([this](float) { tiledAnimation(); }, 1.7f, "tiledAnimation");
        _step = 0xe;
    }
    if (_step == 0xc)
        _step = 0xd;
}

// PORT: -[StoryTeller goToProfileCreation]
// PORT-AUTO
void StoryTeller::goToProfileCreation()
{
    this->unschedule("goToProfileCreation");
    auto IVar1 = ax::Director::getInstance();
    auto IVar2 = ProfileCreation::scene();
    (IVar1)->replaceScene(IVar2);
    return;
}

// PORT: -[StoryTeller tiledAnimation]  @ 0x0019c19c
void StoryTeller::tiledAnimation()
{
    unschedule("tiledAnimation");
    auto* sprite = fullScreenSprite("General_Loading.png");
    sprite->setPosition(Vec2(winSize().width, 0.0f));
    sprite->setAnchorPoint(Vec2(1.0f, 0.0f));
    addChild(sprite, 100);
    sprite->setOpacity(0);
    sprite->runAction(FadeIn::create(1.0f));
    sprite->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: +[StoryTeller scene]  @ 0x0019ac18
ax::Scene* StoryTeller::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<StoryTeller>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
