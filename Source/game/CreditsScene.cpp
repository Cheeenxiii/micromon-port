#include "game/CreditsScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CreditsScene init]  @ 0x001af798
bool CreditsScene::init()
{
    if (!ax::Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _thanked           = false;
    _finished          = false;
    _canSave           = false;
    _showingSaveDialog = false;
    _usingIPad         = GameData::sharedData()->ipad();
    _dialogIndex       = 0;
    playMusic();

    auto* pic = Sprite::create("CreditsPic.png");
    pic->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(pic, 10);

    _words = Sprite::create("CreditsWords.png");
    _words->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_words, 10);
    _words->setOpacity(0);
    _words->runAction(Sequence::create(DelayTime::create(0.5f), FadeIn::create(2.5f), nullptr));
    return true;
}

// PORT: -[CreditsScene onEnter]
void CreditsScene::onEnter()
{
    ax::Layer::onEnter();
    GameData::sharedData()->setGameState(1);
}

// PORT: -[CreditsScene playMusic]  @ 0x001afb0c
void CreditsScene::playMusic()
{
    Audio::shared().playBackgroundMusic("StoryBGM.mp3", true);
    GameData::sharedData()->setTempBGMBeingPlayed("StoryBGM.mp3");
}

// PORT: -[CreditsScene loadConfirmation]  @ 0x001afb7c
void CreditsScene::loadConfirmation()
{
    _dialogManager = mm::create<DialogManager>();
    _dialogManager->setPosition(Vec2::ZERO);
    addChild(_dialogManager, 10000);
    _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
        "Would you like to save your progress before returning to the title screen?", "Bottom", "", "<System>", "Left");
}

// PORT: -[CreditsScene thanks]  @ 0x001afc60
void CreditsScene::thanks()
{
    _thanked     = true;
    auto* thanks = Sprite::create("CreditsThanks.png");
    thanks->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(thanks, 25);
    thanks->setOpacity(0);
    thanks->runAction(Sequence::create(DelayTime::create(0.5f), FadeIn::create(2.5f), nullptr));
    schedule([this](float) { allowSave(); }, 3.0f, "allowSave");
}

// PORT: -[CreditsScene allowSave]
void CreditsScene::allowSave()
{
    this->unschedule("allowSave");
    _canSave = true;
}

// PORT: -[CreditsScene finish]  @ 0x001afe44
void CreditsScene::finish()
{
    _finished = true;
    auto* gd  = GameData::sharedData();
    gd->setMapName("minisite_research");
    gd->setPlayerPosition(Vec2(16.0f, 5.0f));
    gd->setExtraPostion(Vec2(5.0f, 0.0f));
    gd->setPlayerDirection("Down");
    Director::getInstance()->replaceScene(Game::scene());
}

// PORT: -[CreditsScene confirmationSaveYes]  @ 0x001aff48
void CreditsScene::confirmationSaveYes()
{
    _dialogManager->clearExistingDialogs();
    auto* gd = GameData::sharedData();
    gd->setMapName("minisite_research");
    const float scale = _usingIPad ? 2.0f : 1.0f;
    gd->setPlayerPosition(Vec2(scale * 496.0f, scale * 149.0f));
    gd->setExtraPostion(Vec2(_usingIPad ? 10.0f : 5.0f, 0.0f));
    gd->setPlayerDirection("Down");
    gd->saveGame();
    Director::getInstance()->replaceScene(TransitionFade::create(1.5f, GameTitle::scene()));
}

// PORT: -[CreditsScene confirmationSaveNo]  @ 0x001b0108
void CreditsScene::confirmationSaveNo()
{
    _dialogManager->clearExistingDialogs();
    Director::getInstance()->replaceScene(TransitionFade::create(1.5f, GameTitle::scene()));
}

// PORT: -[CreditsScene ccTouchesEnded:withEvent:]  @ 0x001b01a0
void CreditsScene::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_thanked)
    {
        thanks();
        return;
    }
    if (!_canSave)
        return;

    if (!_showingSaveDialog)
    {
        if (_dialogIndex < 4)
        {
            _showingSaveDialog = true;
            _dialogManager     = mm::create<DialogManager>();
            _dialogManager->setPosition(Vec2::ZERO);
            addChild(_dialogManager, 10000);
            _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
                "Thanks for playing!", "Bottom", "", "<SYSTEM>", "Left");
            _dialogIndex = 1;
        }
        return;
    }
    if (_dialogIndex >= 4)
        return;

    if (_dialogIndex == 3)
    {
        _dialogManager->clearExistingDialogs();
        _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
            "You will return to the title screen. Save game now?", "Bottom", "", "<SYSTEM>", "Left");
        _confirmationBox = mm::create<ConfirmationBox>();
        _confirmationBox->setPosition(Vec2::ZERO);
        addChild(_confirmationBox, 0x4e21);
        _dialogIndex = 4;
    }
    else if (_dialogIndex == 2)
    {
        _dialogManager->clearExistingDialogs();
        _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
            "Remember to battle other players in the online arena! You can access it through your M-Linker.", "Bottom",
            "", "<SYSTEM>", "Left");
        _dialogIndex = 3;
    }
    else if (_dialogIndex == 1)
    {
        _dialogManager->clearExistingDialogs();
        int captured = static_cast<int>(asList(at(GameData::sharedData()->playerData(), "CapturedMicromon")).size());
        // The species table also holds three non-capturable entries.
        int total = static_cast<int>(GameData::sharedData()->mobimon().size()) - 3;
        std::string text;
        if (captured < total)
            text = nsformat("You captured %d of %d micromon! Try to catch them all!", captured, total);
        else
            text = nsformat("You captured all the %d micromon in the game! Congratulations!", captured);
        _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(text, "Bottom", "",
                                                                                               "<SYSTEM>", "Left");
        _dialogIndex = 2;
    }
}

// PORT: +[CreditsScene scene]  @ 0x001af748
ax::Scene* CreditsScene::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<CreditsScene>());
    return scene;
}

}  // namespace mm
