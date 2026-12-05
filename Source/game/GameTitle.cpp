#include "game/GameTitle.h"

#include "game/MicroBoards.h"

#include "core/Audio.h"
#include "core/Screenshot.h"
#include "core/ObjC.h"
#include "game/All.h"

#include "game/GameData.h"
#include "game/DataScreen.h"
#include "game/OnlineArena.h"
#include "game/GKNexus.h"

using namespace ax;

namespace mm
{
// From -[GameTitle init] @ 0x00151380 (the initialLoadComplete block).
void GameTitle::initialLoad()
{
    auto* gd = GameData::sharedData();
    if (gd->initialLoadComplete())
        return;
    if (!gd->ultraLowQualityMode())
    {
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
        for (int i = 1; i != 0x1c; ++i)
            if (auto* s = Sprite::create(nsformat("SpawnAnimation%d.png", i)))
                gd->getSpawnAnimationTextures().pushBack(s->getTexture());
        auto* cache = SpriteFrameCache::getInstance();
        cache->addSpriteFramesWithFile("TeleportAnimation1.plist");
        cache->addSpriteFramesWithFile("TeleportAnimation2.plist");
        cache->addSpriteFramesWithFile("HitEffect.plist");
        cache->addSpriteFramesWithFile("HealAnimation.plist");
        // NSMutableArray addObject:nil would raise; missing frames are skipped.
        for (int i = 1; i != 0x14; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("TeleportAnimation%d.png", i)))
                gd->getRecallAnimationFrames().pushBack(f);
        for (int i = 1; i != 8; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("HitEffect%d.png", i)))
                gd->getHitAnimationFrames().pushBack(f);
        for (int i = 1; i != 0x1f; ++i)
            if (auto* f = cache->getSpriteFrameByName(nsformat("HealAnimation_%d.png", i)))
                gd->getHealAnimationFrames().pushBack(f);
        Texture2D::setDefaultAlphaPixelFormat(gd->lowQualityMode() ? backend::PixelFormat::RGB5A1
                                                                   : backend::PixelFormat::RGBA8);
    }
    gd->setInitialLoadComplete(true);
}

// PORT: -[GameTitle request:finishedWithData:]  @ 0x001510e8
void GameTitle::requestFinishedWithData(WebRequest* request, const std::string& data)
{
    // A leftover server test: nothing in the game starts these requests. A downloaded profile is answered
    // with a victory for a fixed Game Center player.
    if (request == _profileRequest)
    {
        const std::string key = MicroBoards::keyForKeyBaseAndPlayerIDAndTime(
            MicroBoards::parseProfileForKeyBase(data), "G:953781267", MicroBoards::parseProfileForTime(data));
        _victoryRequest = MicroBoards::reportPlayerVictoryAndKeyWithDelegate("G:953781267", key, this);
        _victoryRequest->retain();
    }
    // (TFLog of the victory, alias and other answers dropped)
}

// PORT: -[GameTitle waited6Seconds]
// PORT-AUTO
void GameTitle::waited6Seconds()
{
    auto IVar1 = GameData::sharedData();
    (IVar1)->setWaited6SecondsInTitleScreen('\x01');
    this->unschedule("waited6Seconds");
    return;
}

// PORT: -[GameTitle request:failedWithError:]  @ 0x0015134c
void GameTitle::requestFailedWithError(WebRequest* request, offline::Error* error)
{
    // (TFLog "WEBREQUEST ERROR: %@" dropped)
}

// PORT: -[GameTitle init]  @ 0x00151380
bool GameTitle::init()
{
    if (!ax::Layer::init())
    {
        // The original still schedules waited6Seconds when super init fails.
        return false;
    }
    // setIsTouchEnabled:YES: ccTouchesEnded does nothing useful here, no listener needed.
    auto* gd = GameData::sharedData();
    gd->setWaited6SecondsInTitleScreen(false);
    _iPad       = gd->ipad();
    _iPadRetina = gd->ipadRetina();
    // [CCTextureCache startDisposalPoolNamed:@"title"]: no equivalent in Axmol.
    loadBackground();
    _spriteIndex = 1;
    schedule([this](float) { authenticate(); }, 3.0f, "authenticate");
    initialLoad();  // the one-time asset preload block of the original init
    gd->restorePartyBackup();
    gd->setPartyBackup(ValueVector());
    schedule([this](float) { waited6Seconds(); }, 6.0f, "waited6Seconds");
    return true;
}

// PORT: -[GameTitle bah]  @ 0x001518a0
void GameTitle::bah()
{
    auto* sprite = Sprite::create(nsformat("Q%d.png", _spriteIndex));
    Size size    = winSize();
    sprite->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    addChild(sprite, 100000);
    _spriteIndex = (2 < _spriteIndex) ? 1 : _spriteIndex + 1;
}

// PORT: -[GameTitle killNode:]  @ 0x001519d4
void GameTitle::killNode(ax::Object* node0)
{
    static_cast<Node*>(node0)->removeFromParentAndCleanup(true);
}

// PORT: -[GameTitle memoryUsage]  @ 0x001519e8
unsigned int GameTitle::memoryUsage()
{
    // The original returns the resident size in MB (mach task_info).
    unsigned int mb = 0;
    if (FILE* f = fopen("/proc/self/statm", "r"))
    {
        unsigned long size = 0, resident = 0;
        if (fscanf(f, "%lu %lu", &size, &resident) == 2)
            mb = (unsigned int)((resident * 4096UL) >> 20);
        fclose(f);
    }
    return mb;
}

// PORT: -[GameTitle loadParticles]  @ 0x00151a3c
void GameTitle::loadParticles()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("DigitalParticles.plist");
    _particlesBatch = SpriteBatchNode::create("DigitalParticles.png");
    _particlesBatch->setPosition(Vec2::ZERO);
    addChild(_particlesBatch, 100);
    for (int i = 100; i != 0; --i)
        spawnRandomParticle();
}

// PORT: -[GameTitle loadSocialButtons]  @ 0x00151b00
void GameTitle::loadSocialButtons()
{
    auto* like =
        MenuItemImage::create("GameTitleLike1.png", "GameTitleLike2.png", [this](ax::Object*) { likeButtonPressed(); });
    auto* rate =
        MenuItemImage::create("GameTitleRate1.png", "GameTitleRate2.png", [this](ax::Object*) { rateButtonPressed(); });
    like->setAnchorPoint(Vec2(0, 1));
    rate->setAnchorPoint(Vec2(1, 1));
    Size size = winSize();
    like->setPosition(Vec2(10.0f, size.height + -10.0f));
    rate->setPosition(Vec2(size.width + -10.0f, size.height + -10.0f));
    auto* menu = Menu::create(like, rate, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 1000);
}

// PORT: -[GameTitle likeButtonPressed]  @ 0x00151cfc
void GameTitle::likeButtonPressed()
{
    Audio::shared().playEffect("UI Select.wav");
    // openURL (facebook.com/micromonios): online, not implemented.
}

// PORT: -[GameTitle rateButtonPressed]  @ 0x00151d94
void GameTitle::rateButtonPressed()
{
    Audio::shared().playEffect("UI Select.wav");
    // openURL (App Store page): online, not implemented.
}

// PORT: -[GameTitle sound]
// PORT-AUTO
void GameTitle::sound()
{
    this->unschedule("sound");
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("AchievementSound.wav"));
    return;
}

// PORT: -[GameTitle authenticate]
// PORT-AUTO
void GameTitle::authenticate()
{
    this->unschedule("authenticate");
    auto IVar1 = GKNexus::sharedNexus();
    (IVar1)->authenticateLocalPlayer();
    return;
}

// PORT: -[GameTitle loadButtons]  @ 0x00151ed8
void GameTitle::loadButtons()
{
    auto* gd            = GameData::sharedData();
    _singleplayerButton = MenuItemImage::create("GameTitleSingleplayer01.png", "GameTitleSingleplayer02.png",
                                                [this](ax::Object* s) { singlePlayerPressed(s); });
    _multiplayerButton  = MenuItemImage::create("GameTitleMultiplayer01.png", "GameTitleMultiplayer02.png",
                                                [this](ax::Object* s) { multiplayerPressed(s); });
    _buttonsMenu        = Menu::create(_singleplayerButton, _multiplayerButton, nullptr);
    Size size           = winSize();
    _buttonsMenu->setPosition(Vec2(size.width * 0.5f, gd->ipad() ? 100.0f : 50.0f));
    _buttonsMenu->alignItemsHorizontallyWithPadding(gd->ipad() ? 30.0f : 15.0f);
    addChild(_buttonsMenu, 1000);
    _multiplayerButton->setOpacity(gd->savedGameExists() ? 0xff : 0x6e);
    _multiplayerButton->setEnabled(gd->savedGameExists());

    // Slide the buttons in from the sides.
    Vec2 sp = _singleplayerButton->getPosition();
    _singleplayerButton->setPosition(Vec2(sp.x - winSize().width, sp.y));
    Vec2 mp = _multiplayerButton->getPosition();
    _multiplayerButton->setPosition(Vec2(mp.x + winSize().width, mp.y));
    _singleplayerButton->runAction(
        Sequence::create(DelayTime::create(0.8f), MoveBy::create(0.3f, Vec2(winSize().width, 0)), nullptr));
    _multiplayerButton->runAction(
        Sequence::create(DelayTime::create(0.8f), MoveBy::create(0.3f, Vec2(-winSize().width, 0)), nullptr));
}

// PORT: -[GameTitle singlePlayerPressed:]  @ 0x001523f8
void GameTitle::singlePlayerPressed(ax::Object* pressed0)
{
    authenticate();
    auto* sprite = Sprite::create("GameTitleSingleplayer01.png");
    Vec2 menuPos = _newMenu ? _newMenu->getPosition() : Vec2::ZERO;
    Vec2 itemPos = pressed0 ? static_cast<Node*>(pressed0)->getPosition() : Vec2::ZERO;
    sprite->setPosition(Vec2(menuPos.x + itemPos.x, menuPos.y + itemPos.y));
    addChild(sprite, 1000000);
    sprite->runAction(FadeOut::create(0.3f));
    sprite->runAction(ScaleTo::create(0.3f, 1.85f));
    _singlePlayer->setEnabled(false);
    _multiPlayer->setEnabled(false);
    Audio::shared().playEffect("UI Select.wav");
    schedule([this](float) { goToSingleplayer(); }, 0.5f, "goToSingleplayer");
}

// PORT: -[GameTitle multiplayerPressed:]  @ 0x00152640
void GameTitle::multiplayerPressed(ax::Object* pressed0)
{
    // The Online Arena button is online-only: kept visually, the action is a no-op.
    constexpr bool kOnlineArenaAvailable = false;
    if (!kOnlineArenaAvailable)
        return;
    authenticate();
    auto* sprite = Sprite::create("GameTitleMultiplayer01.png");
    Vec2 menuPos = _newMenu ? _newMenu->getPosition() : Vec2::ZERO;
    Vec2 itemPos = pressed0 ? static_cast<Node*>(pressed0)->getPosition() : Vec2::ZERO;
    sprite->setPosition(Vec2(menuPos.x + itemPos.x, menuPos.y + itemPos.y));
    addChild(sprite, 1000000);
    sprite->runAction(FadeOut::create(0.3f));
    sprite->runAction(ScaleTo::create(0.3f, 1.85f));
    _singlePlayer->setEnabled(false);
    _multiPlayer->setEnabled(false);
    Audio::shared().playEffect("UI Select.wav");
    if (GameData::sharedData()->savedGameExists())
        GameData::sharedData()->loadGame();
    schedule([this](float) { goToMultiplayer(); }, 0.5f, "goToMultiplayer");
}

// PORT: -[GameTitle goToSingleplayer]  @ 0x001528d4
void GameTitle::goToSingleplayer()
{
    unschedule("goToSingleplayer");
    GameData::sharedData()->setTempScreenshot(takeScreenshotTexture());
    pause();  // pauseSchedulerAndActions
    // [CCTextureCache stopDisposalPoolNamed:@"title"] / [CCDirector drawScene]: no equivalent.
    Scene* next = DataScreen::scene();
    if (next)
        Director::getInstance()->replaceScene(next);
}

// PORT: -[GameTitle goToMultiplayer]  @ 0x001529fc
void GameTitle::goToMultiplayer()
{
    unschedule("goToMultiplayer");
    // Online Arena: not implemented (the stub returns no scene); keep the title usable.
    Scene* arena = OnlineArena::scene();
    if (!arena)
        return;
    pause();  // pauseSchedulerAndActions
    Director::getInstance()->pushScene(arena);
}

// PORT: -[GameTitle spawnRandomParticle]  @ 0x00152ad8
void GameTitle::spawnRandomParticle()
{
    auto* sprite = spriteWithFrameName("DigitalParticle.png");
    float x, y;
    if (randomUniform(100) < 0x55)
    {
        uint32_t rx, ry;
        if (!_iPad && !_iPadRetina)
        {
            rx = randomUniform(0x10c);
            ry = randomUniform(0xa0);
        }
        else
        {
            rx = randomUniform(0x2d4);
            ry = randomUniform(0x180);
        }
        x = (float)(rx + 100);
        y = (float)ry;
    }
    else
    {
        uint32_t rx, ry;
        if (!_iPad && !_iPadRetina)
        {
            rx = randomUniform(0x238);
            ry = randomUniform(0xa0);
        }
        else
        {
            rx = randomUniform(0x400);  // arc4random() & 0x3ff
            ry = randomUniform(0x180);
        }
        x = (float)rx;
        y = (float)ry;
    }
    sprite->setPosition(Vec2(x, y));
    _particlesBatch->addChild(sprite, 0);
    float fade     = (float)((double)randomUniform(0x2d) * 0.05 + 1.0);
    float duration = (float)((double)fade + 0.1);
    int dx         = (int)randomUniform(0x46) - 0x23;
    int dy         = (int)randomUniform(100) + 0x23;
    sprite->runAction(MoveBy::create(duration, Vec2((float)dx, (float)dy)));
    sprite->runAction(Sequence::create(FadeIn::create(0.1f), FadeOut::create(fade),
                                       CallFuncN::create([this](Node* n) { killParticle(n); }), nullptr));
}

// PORT: -[GameTitle killParticle:]  @ 0x00152e40
void GameTitle::killParticle(ax::Object* particle0)
{
    static_cast<Node*>(particle0)->removeFromParentAndCleanup(true);
    spawnRandomParticle();
}

// PORT: -[GameTitle loadDigiFlow]
// PORT-AUTO
void GameTitle::loadDigiFlow()
{
    return;
}

// PORT: -[GameTitle onEnter]  @ 0x00152e74
void GameTitle::onEnter()
{
    ax::Layer::onEnter();
    auto* gd = GameData::sharedData();
    gd->setGameState(0);
    gd->setTempScreenshot(takeScreenshotTexture());
    if (_iPadRetina)
    {
        for (auto* child : getChildren())
            child->setScale(2.0f);
    }
    playMusic();
    _singlePlayer->setEnabled(true);
    _multiPlayer->setEnabled(gd->savedGameExists());
}

// PORT: -[GameTitle loadBackground]  @ 0x00153068
void GameTitle::loadBackground()
{
    auto* gd  = GameData::sharedData();
    bool ipad = gd->ipad();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);  // format 1
    Size size = winSize();

    auto* bg = Sprite::create("TitleBG.png");
    bg->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    addChild(bg, 0);
    bg->setScale(ipad ? 1.4f : 1.0f);

    auto* copyright = Sprite::create("Copyright.png");
    copyright->setPosition(Vec2(size.width * 0.5f, 10.0f));
    addChild(copyright, 100000);
    copyright->setOpacity(0);
    copyright->runAction(Sequence::create(DelayTime::create(2.2f), FadeIn::create(0.5f), nullptr));

    auto* characters = Sprite::create("TitleCharacters.png");
    characters->setAnchorPoint(Vec2(1, 0));
    characters->setPosition(Vec2::ZERO);
    addChild(characters, 100);
    characters->runAction(Sequence::create(
        DelayTime::create(0.2f), MoveTo::create(0.3f, Vec2(size.width + (ipad ? 310.0f : 155.0f), 0)), nullptr));

    auto* banner = Sprite::create("TitleBanner.png");
    banner->setPosition(Vec2(size.width * 0.5f, ipad ? 530.0f : 220.0f));
    addChild(banner, 0x78);
    banner->setOpacity(0);
    banner->setScale(1.55f);
    banner->runAction(Sequence::create(DelayTime::create(0.62f), ScaleTo::create(0.15f, 1.0f),
                                       CallFunc::create([this] { sound(); }), nullptr));
    banner->runAction(Sequence::create(DelayTime::create(0.62f), FadeIn::create(0.1f), nullptr));

    auto* flash = Sprite::create("TitleBanner.png");
    flash->setPosition(banner->getPosition());
    addChild(flash, 0x78);
    flash->setOpacity(0);
    flash->runAction(
        Sequence::create(DelayTime::create(0.77f), FadeIn::create(0.001f), FadeOut::create(0.3f), nullptr));
    flash->runAction(Sequence::create(DelayTime::create(0.77f), ScaleTo::create(0.3f, 1.45f), nullptr));

    _singlePlayer = MenuItemImage::create("GameTitleSingleplayer01.png", "GameTitleSingleplayer02.png",
                                          [this](ax::Object* s) { singlePlayerPressed(s); });
    _multiPlayer  = MenuItemImage::create("GameTitleMultiplayer01.png", "GameTitleMultiplayer02.png",
                                          [this](ax::Object* s) { multiplayerPressed(s); });
    auto* like =
        MenuItemImage::create("TitleLike1.png", "TitleLike2.png", [this](ax::Object*) { likeButtonPressed(); });
    auto* rate =
        MenuItemImage::create("TitleRate1.png", "TitleRate2.png", [this](ax::Object*) { rateButtonPressed(); });
    _singlePlayer->setPosition(Vec2(ipad ? 216.0f : 108.0f, ipad ? 200.0f : 100.0f));
    _multiPlayer->setPosition(Vec2(ipad ? 216.0f : 108.0f, ipad ? 90.0f : 45.0f));
    like->setPosition(Vec2(ipad ? 64.0f : 32.0f, size.height - (ipad ? 64.0f : 32.0f)));
    rate->setPosition(Vec2(ipad ? 64.0f : 32.0f, size.height - (ipad ? 156.0f : 78.0f)));
    like->setOpacity(0);
    rate->setOpacity(0);
    _singlePlayer->setOpacity(0);
    _multiPlayer->setOpacity(0);
    like->setScale(0.01f);
    rate->setScale(0.01f);
    _singlePlayer->setScale(0.01f);
    _multiPlayer->setScale(0.01f);

    _multiPlayer->runAction(
        Sequence::create(DelayTime::create(1.2f), FadeTo::create(0.06f, gd->savedGameExists() ? 255 : 110), nullptr));
    _multiPlayer->runAction(Sequence::create(DelayTime::create(1.2f), ScaleTo::create(0.08f, 1.25f),
                                             ScaleTo::create(0.09f, 1.0f), nullptr));
    _singlePlayer->runAction(Sequence::create(DelayTime::create(1.2f), FadeIn::create(0.06f), nullptr));
    _singlePlayer->runAction(Sequence::create(DelayTime::create(1.2f), ScaleTo::create(0.08f, 1.25f),
                                              ScaleTo::create(0.09f, 1.0f), nullptr));
    rate->runAction(Sequence::create(DelayTime::create(1.2f), FadeIn::create(0.06f), nullptr));
    rate->runAction(Sequence::create(DelayTime::create(1.2f), ScaleTo::create(0.13f, 1.25f),
                                     ScaleTo::create(0.09f, 1.0f), nullptr));
    like->runAction(Sequence::create(DelayTime::create(1.2f), FadeIn::create(0.06f), nullptr));
    like->runAction(Sequence::create(DelayTime::create(1.2f), ScaleTo::create(0.13f, 1.25f),
                                     ScaleTo::create(0.09f, 1.0f), nullptr));

    // The original's argument list is cut in the lifted code; all four items are in this menu.
    _newMenu = Menu::create(_singlePlayer, _multiPlayer, like, rate, nullptr);
    _newMenu->setPosition(Vec2::ZERO);
    addChild(_newMenu, 100000);
    _multiPlayer->setEnabled(gd->savedGameExists());
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // format 7
}

// PORT: -[GameTitle scarGlow:]  @ 0x00153ee0
void GameTitle::scarGlow(ax::Object* glow0)
{
    static_cast<Node*>(glow0)->runAction(RepeatForever::create(
        Sequence::create(FadeTo::create(0.8f, 70), FadeTo::create(0.8f, 255), DelayTime::create(0.5f), nullptr)));
}

// PORT: -[GameTitle loadEye]  @ 0x00153fb4
void GameTitle::loadEye()
{
    Size size = winSize();
    auto* eye = Sprite::create("GameTitleEye.png");
    if (!_iPad && !_iPadRetina)
        eye->setPosition(Vec2(size.width * 0.5f + -80.0f, 274.0f));
    else
        eye->setPosition(Vec2(358.0f, 615.0f));
    addChild(eye, 1);
    eye->runAction(RepeatForever::create(
        Sequence::create(FadeTo::create(1.125f, 127), DelayTime::create(0.5f), FadeTo::create(1.125f, 255), nullptr)));
}

// PORT: -[GameTitle loadClaw]  @ 0x00154170
void GameTitle::loadClaw()
{
    Size size  = winSize();
    auto* claw = Sprite::create("GameTitleClaws.png");
    if (!_iPad && !_iPadRetina)
        claw->setPosition(Vec2(size.width * 0.5f + -15.0f, 160.0f));
    else
        claw->setPosition(Vec2(size.width * 0.5f + -15.0f, 385.0f));
    addChild(claw, 1);
    claw->runAction(RepeatForever::create(
        Sequence::create(FadeTo::create(1.125f, 127), DelayTime::create(0.5f), FadeTo::create(1.125f, 255), nullptr)));
}

// PORT: -[GameTitle loadTitle]  @ 0x0015433c
void GameTitle::loadTitle()
{
    Size size   = winSize();
    auto* title = Sprite::create("GameTitleLogo.png");
    title->setPosition(Vec2(size.width * 0.5f, (!_iPad && !_iPadRetina) ? 200.0f : 435.0f));
    addChild(title, 2);
}

// PORT: -[GameTitle loadCharacters]  @ 0x00154430
void GameTitle::loadCharacters()
{
    Size size        = winSize();
    auto* characters = Sprite::create("GameTitleCharacters.png");
    characters->setPosition(Vec2(size.width * 0.5f, 160.0f));
    addChild(characters, 3);
}

// PORT: -[GameTitle loadTap]  @ 0x001544dc
void GameTitle::loadTap()
{
    Size size = winSize();
    auto* tap = Sprite::create("GameTitleTapScreen.png");
    tap->setPosition(Vec2(size.width * 0.5f, (!_iPad && !_iPadRetina) ? 70.0f : 170.0f));
    addChild(tap, 3);
    tap->runAction(
        RepeatForever::create(Sequence::create(FadeTo::create(0.0f, 0), DelayTime::create(0.7f),
                                               FadeTo::create(0.0f, 255), DelayTime::create(0.7f), nullptr)));
}

// PORT: -[GameTitle playMusic]  @ 0x001546a8
void GameTitle::playMusic()
{
    Audio::shared().playBackgroundMusic("GameTitleBGM v2.mp3", true);
    GameData::sharedData()->setTempBGMBeingPlayed("GameTitleBGM v2.mp3");
}

// PORT: -[GameTitle ccTouchesEnded:withEvent:]  @ 0x00154718
void GameTitle::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    GameData::sharedData()->gameState();  // the original only reads the state
}

// PORT: +[GameTitle scene]  @ 0x00151098
ax::Scene* GameTitle::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<GameTitle>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
