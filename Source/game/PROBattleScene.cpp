#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

#include <algorithm>
#include <fstream>
#if defined(__linux__) || defined(__ANDROID__)
#    include <unistd.h>
#endif

using namespace ax;

namespace mm
{
// PORT: -[PROBattleScene setPassiveLabelTextTo:]
// PORT-AUTO
void PROBattleScene::setPassiveLabelTextTo(const std::string& to0)
{
    return;
}

// PORT: -[PROBattleScene init]  @ 0x000f0744
bool PROBattleScene::init()
{
    if (!ax::Layer::init())
        return false;

    auto gd = GameData::sharedData();
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    gd->reportMemoryUsage();

    setMultiplayerBattle(false);
    setIsMultiplayerHost(false);
    setLeavingBattle(false);
    gd->clearPartyStatusEffects();
    _tempDelayedCurrentStamina = -1;
    _tempDelayedMaxStamina     = -1;
    gd->setNumberOfHitEffects(1);
    gd->setKnownCaptureAttempts(0);
    _captureAttempts               = 0;
    _forcingMicromonChange         = false;
    _onlineBattleReadyMessagesSent = 0;
    _existingTimers.clear();
    _usingIPad   = gd->ipad();
    _enteredOnce = false;
    _testIndex   = -1;

    // The battle information is only loaded further down, so at this point the table is still empty and the
    // check never matches.
    if (objc::intValue(at(_battleInformation, "BattleType")) == 2)
        OnlineBattleManager::sharedManager()->setIsMultiplayerBattle(true);

    _runningFromBattle          = false;
    _alreadyAttemptedToCapture  = false;
    gd->switches()["WonBattle"] = ax::Value("NO");
    gd->tempPartyLevelUpInfo().clear();
    _tempInfo.clear();
    _tempItemUsageInfo.clear();
    _partyIndexesUsed.clear();
    _turn                           = 0;
    _timesUsedGreed                 = 0;
    _currentBackStaminaConsumed     = 0;
    _someoneLeveledUp               = false;
    _canExitFromCaughtMicromonScene = false;
    _canExitFromEvolutionScreen     = false;
    _capturedMicromonIsInParty      = false;
    _canExitFromLootScreen          = false;
    _captuedAMicromon               = false;
    _currentChanceForReboot         = 0;
    _lastTimerSubject               = -1;

    // [self setIsTouchEnabled:YES]; ccTouchesEnded does nothing in this scene.
    auto* touches           = ax::EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    loadBattleInformation();
    if (objc::intValue(at(_battleInformation, "BattleType")) == 1)
    {
        const std::string trainer = objc::str(at(_battleInformation, "TrainerName"));
        if (trainer == "Vaithe" || trainer == "ReVaithe")
            _vaitheBattle = true;
    }
    _pebbleMandrillBattle = gd->boolForSwitch("FightingPebbleMandrill");

    loadBGM();
    loadBackground();
    loadBase();
    loadEnemyAI();
    loadBuffers();

    if (objc::intValue(at(_battleInformation, "BattleType")) == 0)
    {
        if (objc::str(at(gd->temp_mob_data(), "Name")) == "B002")
        {
            // The scripted first battle counts as won from the start.
            gd->switches()["WonBattle"] = ax::Value("YES");
            loadTutorial();
        }
    }
    else if (objc::intValue(at(_battleInformation, "BattleType")) == 2)
    {
        OnlineBattleManager::sharedManager()->setIsMultiplayerBattle(true);
        OnlineBattleManager::sharedManager()->setScene(this);
        setMultiplayerBattle(true);
        gd->setGameState(2);
        if (OnlineBattleManager::sharedManager()->isMatchHost())
            setIsMultiplayerHost(true);
    }

    if (!_multiplayerBattle)
    {
        gd->setGameState(1);
        gd->setWasInSinglePlayerBattle(true);
        beginBattle();
        loadBattleMenu();
        loadStaminaBar();
    }
    loadCommentaryWithText("Prepare for battle!");

    if (objc::intValue(at(_battleInformation, "BattleType")) == 0 && !_vaitheBattle && !_pebbleMandrillBattle)
        loadCaptureButton();

    if ((_vaitheBattle || _pebbleMandrillBattle) && _frontPartyIndicator)
        _frontPartyIndicator->setVisible(false);

    if (!_tutorial)
    {
        // Everything stays hidden until the intro is over (showInterface brings it back).
        if (_captureBase)
            _captureBase->setVisible(false);
        if (_captureButton)
            _captureButton->setVisible(false);
        if (_battleMenu)
            _battleMenu->setVisible(false);
        if (_staminaLabel)
            _staminaLabel->setVisible(false);
        if (_staminaBarBackground)
            _staminaBarBackground->setVisible(false);
        if (_staminaBar)
            _staminaBar->setVisible(false);
    }
    else
    {
        if (_battleMenu)
            _battleMenu->disableAllButtonsExceptFor("");
        disableCaptureButton();
    }

    if (!_multiplayerBattle)
        gd->setComingFromBattle(true);
    _accumulatedLootReward = 0;

    int introType = 0;
    if (objc::str(at(_battleInformation, "Bumped")) == "YES")
        introType = 1;
    else if (objc::str(at(_battleInformation, "Sleeping")) == "YES")
        introType = 2;
    auto* intro = mm::create<PROBattleIntro>([&](PROBattleIntro* o) { return o->initWithType(introType); });
    intro->setPosition(Vec2::ZERO);
    if (!gd->iphone5() && !gd->ipad())
        intro->setPosition(Vec2(-10.0f, 0.0f));
    addChild(intro, 10000);
    intro->start();

    if (!_multiplayerBattle)
    {
        // Trainer battles have a longer intro.
        const float introTime = objc::intValue(at(_battleInformation, "BattleType")) == 1 ? 3.0f : 1.9f;
        schedule([this](float) { postIntro(); }, introTime, "postIntro");
        schedule([this](float) { showGoSprite(); }, 1.5f, "showGoSprite");
    }
    OnlineBattleManager::sharedManager()->setAmIReadyForBattle(true);

    if (_multiplayerBattle)
    {
        auto* sync = Sprite::create("PROBattleSync.png");
        sync->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
        addChild(sync, 10000);
        sync->setTag(0x852ae);
        sync->setOpacity(0);
        sync->runAction(Sequence::create(DelayTime::create(1.0f), FadeIn::create(0.5f), nullptr));
        schedule([this](float) { reportReadyForBattle(); }, 1.0f, "reportReadyForBattle");
        schedule([this](float) { enemyTakingTooLong(); }, 15.0f, "enemyTakingTooLong");
        if (_frontPartyIndicator)
            _frontPartyIndicator->setVisible(false);
    }

    zoom(0);
    return true;
}

// PORT: -[PROBattleScene showGoSprite]  @ 0x000f159c
void PROBattleScene::showGoSprite()
{
    unschedule("showGoSprite");
    const Vec2 center(winSize().width * 0.5f, winSize().height * 0.5f);

    // The word slams in from a large scale and fades out.
    auto* word = Sprite::create("BattleGoSprite.png");
    word->setPosition(center);
    word->setScale(3.5f);
    addChild(word, 1000);
    word->runAction(Sequence::create(ScaleTo::create(0.07f, 1.0f), DelayTime::create(0.85f), FadeOut::create(0.1f),
                                     CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));

    // A second copy behind it swells and fades as the sound plays.
    auto* echo = Sprite::create("BattleGoSprite.png");
    echo->setPosition(center);
    echo->setOpacity(0);
    addChild(echo, 999);
    echo->runAction(Sequence::create(DelayTime::create(0.07f), FadeIn::create(0.01f),
                                     CallFuncN::create([this](ax::Node*) { goSound(); }), ScaleTo::create(0.25f, 3.0f),
                                     nullptr));
    echo->runAction(Sequence::create(DelayTime::create(0.08f), FadeOut::create(0.25f),
                                     CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
}

// PORT: -[PROBattleScene goSound]
// PORT-AUTO
void PROBattleScene::goSound()
{
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("PROBattleIntroSound.wav"));
    return;
}

// PORT: -[PROBattleScene noBattleReadyMessageFromEnemy]
// PORT-AUTO
void PROBattleScene::noBattleReadyMessageFromEnemy()
{
    this->unschedule("noBattleReadyMessageFromEnemy");
    if (_multiplayerBattle == '\0')
    {
        return;
    }
    this->getChildByTag(0x852ae);
    return;
}

// PORT: -[PROBattleScene zoom:]  @ 0x000f1a40
void PROBattleScene::zoom(int zoom0)
{
    if (_background)
        _background->stopActionByTag(3000);
    if (_base)
        _base->stopActionByTag(3000);
    _currentZoom = zoom0;

    const bool wide = GameData::sharedData()->iphone5();
    float scale;
    Vec2 backgroundTarget;
    Vec2 baseTarget;
    if (zoom0 == 2)
    {
        scale            = 1.2f;
        backgroundTarget = Vec2(wide ? -110.0f : -65.0f, -45.0f);
        baseTarget       = Vec2(-10.0f, -15.0f);
    }
    else if (zoom0 == 1)
    {
        scale            = 1.2f;
        backgroundTarget = Vec2::ZERO;
        baseTarget       = Vec2(wide ? 120.0f : 60.0f, 25.0f);
    }
    else if (zoom0 == 0)
    {
        scale            = 1.0f;
        backgroundTarget = Vec2::ZERO;
        baseTarget       = wide ? Vec2(50.0f, 0.0f) : Vec2::ZERO;
    }
    else
    {
        return;
    }

    auto tagged = [](ax::FiniteTimeAction* a) {
        a->setTag(3000);
        return a;
    };
    if (_background)
    {
        _background->runAction(tagged(ScaleTo::create(0.2f, scale)));
        _background->runAction(tagged(MoveTo::create(0.2f, backgroundTarget)));
    }
    if (_base)
    {
        _base->runAction(tagged(ScaleTo::create(0.2f, scale)));
        _base->runAction(tagged(MoveTo::create(0.2f, baseTarget)));
    }
}

// PORT: -[PROBattleScene reportReadyForBattle]  @ 0x000f1f0c
void PROBattleScene::reportReadyForBattle()
{
    OnlineBattleManager::sharedManager()->sendMessage(ax::ValueMap{{"Type", ax::Value("BattleReady")}});
    // Ten attempts, one per second, then the scene stops asking.
    if (_onlineBattleReadyMessagesSent++ < 9)
        return;
    unschedule("reportReadyForBattle");
}

// PORT: -[PROBattleScene postIntro]
// PORT-AUTO
void PROBattleScene::postIntro()
{
    this->unschedule("postIntro");
    this->executeTurn();
    return;
}

// PORT: -[PROBattleScene onEnter]  @ 0x000f2018
void PROBattleScene::onEnter()
{
    // Back from a scene pushed over the battle: the battle stage applies again.
    setStageWidth(_onStage ? kStageWidth : 0.0f);
    ax::Layer::onEnter();
    auto gd = GameData::sharedData();
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    const std::string bgm = objc::str(at(_battleInformation, "BGM"));
    if (gd->tempBGMBeingPlayed() != bgm)
    {
        gd->setTempBGMBeingPlayed(bgm);
        Audio::shared().playBackgroundMusic(bgm, true);
    }
    if (!_enteredOnce)
        _enteredOnce = true;
}

// PORT: -[PROBattleScene loadBattleTester]  @ 0x000f21c4
void PROBattleScene::loadBattleTester()
{
    _testData.clear();
    _showingBattleTester = false;
    _testButton          = ax::MenuItemImage::create("BattleTesterButton1.png", "BattleTesterButton2.png",
                                                     [this](ax::Object*) { toggleBattleTester(); });
    _testButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _testButton->setPosition(Vec2(winSize().width, 100.0f));
    auto* menu = ax::Menu::create(_testButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100000);

    // The BattleTester panel (added at z 100000, anchor 0,0, at x = screen width) belongs to a debug-only class that
    // is not ported, so the panel is missing.
    TODO_PORT();

    _testData["Background"]      = ax::Value(0);
    _testData["Elements"]        = ax::Value(ax::ValueVector{
        ax::Value("Normal"), ax::Value("Normal"), ax::Value("Water"), ax::Value("Fire"), ax::Value("Wind"),
        ax::Value("Mineral"), ax::Value("Normal"), ax::Value("Normal"), ax::Value("Normal"), ax::Value("Normal")});
    _testData["BackgroundFiles"] = ax::Value(
        ax::ValueVector{ax::Value("BattleBackground_Route1.png"), ax::Value("BattleBackground_Route1.png"),
                        ax::Value("BattleBackground_Multiplayer.png"), ax::Value("BattleBackground_Route2.png"),
                        ax::Value("BattleBackground_Navia.png"), ax::Value("BattleBackground_Magma.png"),
                        ax::Value("BattleBackground_Aera.png"), ax::Value("BattleBackground_Mineralia.png"),
                        ax::Value("BattleBackground_Pixarahi.png"), ax::Value("BattleBackground_Dungeon.png"),
                        ax::Value("BattleBackground_DigitalRed.png"), ax::Value("BattleBackground_Multiplayer.png")});
    _testData["ActiveSkillIndex"]  = ax::Value(-4);
    _testData["PassiveSkillIndex"] = ax::Value(-1);
    _testData["BackMonsterIndex"]  = ax::Value(-1);
    _testData["FrontMonsterIndex"] = ax::Value(-1);
    _testButton->setVisible(false);
    _testButton->setOpacity(0);
}

// PORT: -[PROBattleScene toggleBattleTester]  @ 0x000f2628
void PROBattleScene::toggleBattleTester()
{
    if (!_showingBattleTester)
        Audio::shared().playEffect("UI Select Option.wav");
    else
        Audio::shared().playEffect("UI Back.wav");
    stopAllActions();
    runAction(MoveTo::create(0.25f, _showingBattleTester ? Vec2::ZERO : Vec2(-152.0f, 0.0f)));
    _showingBattleTester = !_showingBattleTester;
}

// PORT: -[PROBattleScene loadBattleInformation]  @ 0x000f2734
void PROBattleScene::loadBattleInformation()
{
    auto gd            = GameData::sharedData();
    _battleInformation = gd->tempBattleInformation();
    ax::Value& party   = gd->playerData()["PlayerMobimon"];
    if (party.getType() != ax::Value::Type::VECTOR)
        party = ax::Value(ax::ValueVector());
    if (_multiplayerBattle)
    {
        // Multiplayer works on a private copy so the save data stays untouched.
        _multiplayerPartyCopy = party.asValueVector();
        _localPlayerPartyData = &_multiplayerPartyCopy;
    }
    else
    {
        // Single player uses the save data's own party, so damage lands in it directly.
        _localPlayerPartyData = &party.asValueVector();
    }
    _lastAttackElementEfficiency = 1.0f;
    _queuedMonstersToEvolve.clear();
    _queuedMonstersToDistributeStats.clear();
}

// PORT: -[PROBattleScene loadBackground]  @ 0x000f288c
void PROBattleScene::loadBackground()
{
    _background = mm::create<PROBattleBackground>(
        [&](PROBattleBackground* o) { return o->initWithFile(objc::str(at(_battleInformation, "Background"))); });
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (!_vaitheBattle)
        return;
    // Vaithe's arena ripples.
    _background->runAction(RepeatForever::create(Liquid::create(8.0f, Size(70.0f, 70.0f), 10, 5.0f)));
}

// PORT: -[PROBattleScene loadBGM]  @ 0x000f29d4
void PROBattleScene::loadBGM()
{
    const std::string bgm = objc::str(at(_battleInformation, "BGM"));
    GameData::sharedData()->setTempBGMBeingPlayed(bgm);
    Audio::shared().playBackgroundMusic(bgm, true);
}

// PORT: -[PROBattleScene loadBase]  @ 0x000f2a88
void PROBattleScene::loadBase()
{
    // The 4-inch screen is wider than the art, so both layers are shifted to centre it.
    const Vec2 origin = GameData::sharedData()->iphone5() ? Vec2(50.0f, 0.0f) : Vec2::ZERO;
    _base             = ax::Layer::create();
    _base->setPosition(origin);
    addChild(_base, 1);
    _statusBase = ax::Layer::create();
    _statusBase->setPosition(origin);
    addChild(_statusBase, 2);
}

// PORT: -[PROBattleScene loadIslands]
// PORT-AUTO
void PROBattleScene::loadIslands()
{
    return;
}

// PORT: -[PROBattleScene loadEnemyAI]  @ 0x000f2bd4
void PROBattleScene::loadEnemyAI()
{
    const int type = objc::intValue(at(_battleInformation, "BattleType"));
    _enemyAI       = mm::create<PROBattleAI>(
        [&](PROBattleAI* o) { return o->initWithTypeAndBattleInformationAndScene(type, _battleInformation, this); });
    AX_SAFE_RETAIN(_enemyAI);
    if (type != 1 && type != 2)
        return;
    if (!_vaitheBattle)
        loadFrontPartyIndicator();
}

// PORT: -[PROBattleScene loadFrontPartyIndicator]  @ 0x000f2cc8
void PROBattleScene::loadFrontPartyIndicator()
{
    _frontPartyIndicator = mm::create<PROBattlePartyIndicator>();
    _frontPartyIndicator->refreshWithSlotsAndAlive(_enemyAI->partySize(), _enemyAI->livingPartySize());
    const float width = winSize().width;
    Vec2 start;
    if (_usingIPad)
        start = Vec2(width + 878.0f, 694.0f);
    else if (GameData::sharedData()->iphone5())
        start = Vec2(width + 490.0f, 307.0f);
    else
        start = Vec2(width + 440.0f, 307.0f);
    _frontPartyIndicator->setPosition(start);
    // Slides in from the right once the intro is under way.
    _frontPartyIndicator->runAction(
        Sequence::create(DelayTime::create(1.2f), MoveBy::create(0.35f, Vec2(-width, 0.0f)), nullptr));
    addChild(_frontPartyIndicator, 1000);
}

// PORT: -[PROBattleScene loadBattleMenu]  @ 0x000f2fb8
void PROBattleScene::loadBattleMenu()
{
    _battleMenu = mm::create<PROBattleMenu>();
    _battleMenu->setPosition(Vec2::ZERO);
    _battleMenu->loadSkillsMenuWithSkillsAndPassive(_backMonster->getActiveSkills(), _backMonster->getPassiveSkill());
    addChild(_battleMenu, 1000);
}

// PORT: -[PROBattleScene loadTurnManager]  @ 0x000f308c
void PROBattleScene::loadTurnManager()
{
    const bool sleeping = objc::str(at(_battleInformation, "Sleeping")) == "YES";
    const bool bumped   = objc::str(at(_battleInformation, "Bumped")) == "YES";
    if (_multiplayerBattle && _isMultiplayerHost)
    {
        // The host's monster moves first.
        _turnManager = mm::create<PROBattleTurnManager>(
            [&](PROBattleTurnManager* o) { return o->initWithSleepingOrBumpedAndBackFirst(sleeping, bumped, true); });
    }
    else
    {
        _turnManager = mm::create<PROBattleTurnManager>(
            [&](PROBattleTurnManager* o) { return o->initWithSleepingOrBumped(sleeping, bumped); });
    }
    _turnManager->setPosition(Vec2::ZERO);
    addChild(_turnManager, 10);
    _turnManager->loadWithBackMonsterDataAndFrontMonsterDataAndModifierAndExtras(
        _backMonster->getInstanceData(), _frontMonster->getInstanceData(), Vec2::ZERO, Vec2::ZERO);
}

// PORT: -[PROBattleScene loadStatus]  @ 0x000f32d0
void PROBattleScene::loadStatus()
{
    auto gd      = GameData::sharedData();
    _backStatus  = mm::create<PROBattleStatus>([](PROBattleStatus* o) { return o->initWithDirection("Back"); });
    _frontStatus = mm::create<PROBattleStatus>([](PROBattleStatus* o) { return o->initWithDirection("Front"); });

    // Both panels start off screen and slide in, with a small overshoot at the end.
    const float width = winSize().width;
    Vec2 backStart;
    if (gd->iphone5())
        backStart = Vec2(85.0f - width, 230.0f);
    else if (_usingIPad)
        backStart = Vec2(250.0f - width, 480.0f);
    else
        backStart = Vec2(130.0f - width, 230.0f);
    _backStatus->setPosition(backStart);
    _frontStatus->setPosition(_usingIPad ? Vec2(width + 740.0f, 650.0f) : Vec2(width + 370.0f, 285.0f));

    const float overshoot = _usingIPad ? 90.0f : 45.0f;
    _backStatus->runAction(
        Sequence::create(DelayTime::create(0.8f), MoveBy::create(0.65f, Vec2(width + overshoot, 0.0f)),
                         DelayTime::create(0.025f), MoveBy::create(0.12f, Vec2(-overshoot, 0.0f)), nullptr));
    _frontStatus->runAction(
        Sequence::create(DelayTime::create(0.8f), MoveBy::create(0.65f, Vec2(-width - overshoot, 0.0f)),
                         DelayTime::create(0.025f), MoveBy::create(0.12f, Vec2(overshoot, 0.0f)), nullptr));
    _statusBase->addChild(_backStatus, 1000);
    _statusBase->addChild(_frontStatus, 1000);
    _backStatus->loadWithData(_backMonster->getInstanceData());
    _frontStatus->loadWithData(_frontMonster->getInstanceData());

    if (!_multiplayerBattle)
        return;
    // The opponent's name goes on their panel.
    const std::string alias = OnlineBattleManager::sharedManager()->enemyAlias();
    if (alias.empty())
        return;
    const float u = _usingIPad ? 2.0f : 1.0f;
    if (!gd->isNormalText(alias))
    {
        // PORT: the original uses a system font (HiraKakuProN-W3) for names outside the game's own character set; only
        // the game's KKK.ttf is available.
        const float size = _usingIPad ? 22.0f : 11.0f;
        auto* name       = Label::createWithTTF(nsformat("%@", alias), "KKK.ttf", size);
        name->setColor(Color3B(255, 45, 45));
        name->setAnchorPoint(Vec2(1.0f, 0.0f));
        name->setPosition(Vec2(20.0f * u, 18.0f * u));
        _frontStatus->addChild(name, 1000);

        // Black copy one point lower as a drop shadow.
        auto* shadow = Label::createWithTTF(nsformat("%@", alias), "KKK.ttf", size);
        shadow->setColor(Color3B(0, 0, 0));
        shadow->setAnchorPoint(Vec2(1.0f, 0.0f));
        shadow->setPosition(Vec2(20.0f * u, 17.0f * u));
        _frontStatus->addChild(shadow, 999);
    }
    else
    {
        auto* name = Label::createWithBMFont("KarnivoreBlack30Double.fnt", alias);
        name->setColor(Color3B(255, 45, 45));
        name->setScale(0.75f);
        name->setAnchorPoint(Vec2(1.0f, 0.0f));
        name->setPosition(Vec2(20.0f * u, 16.0f * u));
        _frontStatus->addChild(name, 1000);
    }
}

// PORT: -[PROBattleScene loadDebugWindow]  @ 0x000f3b8c
void PROBattleScene::loadDebugWindow()
{
    // PRODebugWindow is a debug-only class that is not ported; it would be added hidden at z 1000.
    TODO_PORT();
}

// PORT: -[PROBattleScene loadStatScreen]  @ 0x000f3c34
void PROBattleScene::loadStatScreen()
{
    _statScreen = mm::create<PROBattleStatDistribution>();
    _statScreen->loadWithMonsters(_queuedMonstersToDistributeStats);
    _statScreen->setPosition(Vec2::ZERO);
    addChild(_statScreen, 99999);
    if (_battleMenu)
        _battleMenu->setVisible(false);
    if (_turnManager)
        _turnManager->setVisible(false);
}

// PORT: -[PROBattleScene loadScoreScreen]  @ 0x000f3d00
void PROBattleScene::loadScoreScreen()
{
    _scoreScreen = mm::create<PROBattleScore>();
    _scoreScreen->setPosition(Vec2::ZERO);
    addChild(_scoreScreen, 99999);
    if (_battleMenu)
        _battleMenu->setVisible(false);
    if (_turnManager)
        _turnManager->setVisible(false);
}

// PORT: -[PROBattleScene loadLootScreen]  @ 0x000f3dac
void PROBattleScene::loadLootScreen()
{
    _lootScreen = mm::create<PROBattleLoot>();
    _lootScreen->reportTimesUsedGreed(_timesUsedGreed);
    _lootScreen->loadItems(getBattleLoot());
    _lootScreen->setPosition(Vec2::ZERO);
    addChild(_lootScreen, 99999);
    if (_battleMenu)
        _battleMenu->setVisible(false);
    if (_turnManager)
        _turnManager->setVisible(false);
    schedule([this](float) { allowExitFromLootScene(); }, 2.0f, "allowExitFromLootScene");
}

// PORT: -[PROBattleScene loadStaminaBar]  @ 0x000f3ec0
void PROBattleScene::loadStaminaBar()
{
    if (_staminaBar)
    {
        _staminaBar->removeFromParentAndCleanup(true);
        _staminaBar = nullptr;
        _staminaBarBackground->removeFromParentAndCleanup(true);
        _staminaBarBackground = nullptr;
        _staminaLabel->removeFromParentAndCleanup(true);
        _staminaLabel = nullptr;
    }
    const float y         = _usingIPad ? 134.0f : 67.0f;
    _staminaBarBackground = Sprite::create("PROBattleStaminaBarBG.png");
    _staminaBarBackground->setAnchorPoint(Vec2(0.0f, 0.5f));
    _staminaBarBackground->setPosition(Vec2(0.0f, y));
    addChild(_staminaBarBackground, 15);

    const ax::ValueMap& stats = asMap(at(getMonsterInstanceDataForDirection("Back"), "Stats"));
    int current               = objc::intValue(at(stats, "EP"));
    int max                   = objc::intValue(at(stats, "MAXEP"));
    // Values stored earlier in the temp fields override the real ones once.
    if (_tempDelayedCurrentStamina >= 0)
        current = _tempDelayedCurrentStamina;
    if (_tempDelayedMaxStamina >= 0)
        max = _tempDelayedMaxStamina;
    _tempDelayedCurrentStamina = -1;
    _tempDelayedMaxStamina     = -1;

    _staminaBar = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("PROBattleStaminaBarSprite.png", static_cast<float>(max),
                                               static_cast<float>(current));
    });
    _staminaBar->setPosition(Vec2(0.0f, y));
    addChild(_staminaBar, 2000);

    _staminaLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d/%d", current, max));
    _staminaLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    const int u = _usingIPad ? 2 : 1;
    _staminaLabel->setPosition(Vec2(static_cast<float>(u * 0xd6), static_cast<float>(u * 0x49)));
    _staminaLabel->setScale(0.7f);
    addChild(_staminaLabel, 0x7d1);
}

// PORT: -[PROBattleScene loadBuffers]  @ 0x000f4210
void PROBattleScene::loadBuffers()
{
    const int type = objc::intValue(at(_battleInformation, "BattleType"));
    if (type != 0 && type != 1 && type != 2)
        return;
    // The buffer table is keyed by the address of each monster's dictionary, so it gets the party's own entries.
    std::vector<ax::ValueMap*> back;
    for (ax::Value& monster : *_localPlayerPartyData)
        back.push_back(&monster.asValueMap());
    _buffers = mm::create<PROBattleBuffers>(
        [&](PROBattleBuffers* o) { return o->initWithBackPartyAndFrontParty(back, _enemyAI->getParty()); });
    AX_SAFE_RETAIN(_buffers);
}

// PORT: -[PROBattleScene loadCommentaryWithText:]  @ 0x000f4308
void PROBattleScene::loadCommentaryWithText(const std::string& text0)
{
    if (!_commentary)
    {
        _commentary = Sprite::create("PROBattleCommentaryBG.png");
        _commentary->setAnchorPoint(Vec2::ZERO);
        _commentary->setPosition(Vec2::ZERO);
        addChild(_commentary, 1000);
        auto* line = Label::createWithBMFont("KarnivoreBlack22WhiteOutline.fnt", "");
        line->setAnchorPoint(Vec2::ZERO);
        line->setPosition(Vec2(5.0f, 1.0f));
        _commentary->addChild(line, 0);
        line->setTag(100);
    }
    if (auto* line = dynamic_cast<ax::Label*>(_commentary->getChildByTag(100)))
        line->setString(text0);
}

// PORT: -[PROBattleScene loadPostScreenWithMode:]  @ 0x000f4458
void PROBattleScene::loadPostScreenWithMode(const std::string& mode0)
{
    hideInterface();
    if (_tutorial || _vaitheBattle || lowercase(mode0) == "captured")
    {
        _postScreen = mm::create<PROBattlePostScreen>([&](PROBattlePostScreen* o) { return o->initWithMode(mode0); });
        _postScreen->setPosition(Vec2::ZERO);
        addChild(_postScreen, 999999999);
        return;
    }

    // Other fights end with a loot layer on the player's side instead of the post screen.
    int reward = _accumulatedLootReward;
    if (_timesUsedGreed > 0)
    {
        if (_timesUsedGreed > 3)
            _timesUsedGreed = 3;
        const double base = reward;
        reward            = static_cast<int>(base + (base / 100.0) * static_cast<double>(_timesUsedGreed * 15));
    }
    const int frontMaxHP = objc::intValue(at(asMap(at(_frontMonster->getInstanceData(), "Stats")), "MAXHP"));
    _backStatus->loadWithData(_backMonster->getInstanceData());
    _backStatus->setVisible(true);
    _lootLayer = mm::create<LootLayer>([&](LootLayer* o) {
        return o->initWithRewardWithHPValueAndStaminaValue(reward, static_cast<int>(frontMaxHP * 0.5),
                                                           static_cast<int>(_currentBackStaminaConsumed * 0.5 + 30.0));
    });
    // The loot layer is a child of the base layer, so it cancels the base layer's offset.
    const Vec2 basePos = _base->getPosition();
    _lootLayer->setPosition(Vec2(-basePos.x, -basePos.y));
    _base->addChild(_lootLayer, 0);
    _frontMonster->toggleTurnRing(false);
    _backMonster->toggleTurnRing(false);
    if (_captureButton)
        _captureButton->setVisible(false);
    if (_captureBase)
        _captureBase->setVisible(false);
    _battleMenu->setVisible(true);
    _staminaLabel->setVisible(true);
    _staminaBar->setVisible(true);
    _staminaBarBackground->setVisible(true);
    loadStaminaBar();
    if (auto* node = _battleMenu->getChildByTag(0x19))
        node->setVisible(false);
    if (auto* primary = _battleMenu->getPrimaryMenu())
        primary->setVisible(false);
}

// PORT: -[PROBattleScene loadTutorial]  @ 0x000f48b0
void PROBattleScene::loadTutorial()
{
    auto* tutorial = mm::create<PROBattleTutorial>();
    setTutorial(tutorial);
    tutorial->setPosition(Vec2::ZERO);
    addChild(tutorial, 0x2711);
    tutorial->nextStep();
}

// PORT: -[PROBattleScene loadSpawnEffect]  @ 0x000f4cb0
void PROBattleScene::loadSpawnEffect()
{
    auto gd = GameData::sharedData();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    ax::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("SpawnEffect.plist");
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// PORT: -[PROBattleScene spawnEffectForDirection:withDelay:]  @ 0x000f4d78
void PROBattleScene::spawnEffectForDirectionWithDelay(const std::string& direction0, float delay1)
{
    if (lowercase(direction0) == "back")
    {
        if (!_backMonster)
            return;
        if (_multiplayerBattle && _startingBattle)
        {
            _backMonster->spawnAnimationWithDelayAndWholeDelay(delay1, 1.1f);
            return;
        }
        _backMonster->spawnAnimationWithDelay(delay1);
        return;
    }
    if (!_frontMonster)
        return;
    if (delay1 >= 1.0f)
    {
        // Trainer and online opponents come in later than the player's monster.
        const int type = objc::intValue(at(_battleInformation, "BattleType"));
        if (type == 1)
            _frontMonster->spawnAnimationWithDelayAndWholeDelay(static_cast<float>(static_cast<double>(delay1) + 1.3),
                                                                1.3f);
        else if (type == 2)
            _frontMonster->spawnAnimationWithDelayAndWholeDelay(static_cast<float>(static_cast<double>(delay1) + 0.1),
                                                                0.1f);
        return;
    }
    _frontMonster->spawnAnimationWithDelay(delay1);
}

// PORT: -[PROBattleScene updateDebugWindow]  @ 0x000f535c
void PROBattleScene::updateDebugWindow()
{
    // PRODebugWindow is a debug-only class that is not ported; this would pass it the turn manager's current turn and
    // refresh it.
    TODO_PORT();
}

// PORT: -[PROBattleScene killTimer:]  @ 0x000f53b8
void PROBattleScene::killTimer(ax::Node* timer0)
{
    // Keep the timer alive across the list removal, which may drop the last reference.
    timer0->retain();
    _existingTimers.eraseObject(timer0);
    timer0->removeFromParentAndCleanup(true);
    timer0->release();
}

// PORT: -[PROBattleScene showOnlineTimerForSubject:]  @ 0x000f53f8
void PROBattleScene::showOnlineTimerForSubject(int subject0)
{
    if (!_existingTimers.empty())
    {
        // Timers already showing the same subject are removed, unless the current one is it.
        ax::Vector<OnlineTimer*> stale;
        for (ax::Node* node : _existingTimers)
        {
            auto* timer = static_cast<OnlineTimer*>(node);
            if (timer == _onlineTimer && timer->getSubject() == subject0)
                return;
            if (timer->getSubject() == subject0)
                stale.pushBack(timer);
        }
        for (OnlineTimer* timer : stale)
            timer->suicide();
    }
    if (_onlineTimer)
    {
        if (_onlineTimer->getSubject() == subject0)
            return;
        removeOnlineTimer();
    }
    const bool instant = _lastTimerSubject == subject0 && _lastTimerFullyAnimated;
    _onlineTimer       = mm::create<OnlineTimer>(
        [&](OnlineTimer* o) { return o->initWithTimeAndSubjectInstant(12.0f, subject0, instant); });
    if (!_onlineTimer)
        return;
    _existingTimers.pushBack(_onlineTimer);
    addChild(_onlineTimer, 1000000);
    _shouldBegoneInstantly = false;
    // Subject 1 is the opponent.
    if (subject0 == 1)
        schedule([this](float) { enemyTakingTooLong(); }, 20.0f, "enemyTakingTooLong");
    unschedule("lastTimerFullyAnimated");
    if (_lastTimerSubject != subject0)
    {
        _lastTimerFullyAnimated = false;
        schedule([this](float) { lastTimerFullyAnimated(); }, 0.2f, "lastTimerFullyAnimated");
    }
    _lastTimerSubject = subject0;
}

// PORT: -[PROBattleScene lastTimerFullyAnimated]
// PORT-AUTO
void PROBattleScene::lastTimerFullyAnimated()
{
    this->unschedule("lastTimerFullyAnimated");
    _lastTimerFullyAnimated = 1;
    return;
}

// PORT: -[PROBattleScene enemyTakingTooLong]  @ 0x000f57ec
void PROBattleScene::enemyTakingTooLong()
{
    unschedule("enemyTakingTooLong");
    OnlineBattleManager::sharedManager()->sendMessage(ax::ValueMap{{"Type", ax::Value("TimeOut")}});
    onlineTimeOut();
}

// PORT: -[PROBattleScene onlineTimeOut]  @ 0x000f58b4
void PROBattleScene::onlineTimeOut()
{
    if (leavingBattle())
        return;
    setLeavingBattle(true);
    if (auto* next = dynamic_cast<ax::Scene*>(OnlinePostBattle::sceneWithStatus(4)))
        ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(3.0f, next));
}

// PORT: -[PROBattleScene removeOnlineTimer]  @ 0x000f5964
void PROBattleScene::removeOnlineTimer()
{
    if (!_onlineTimer)
        return;
    _onlineTimer->begoneInstant(false);
    _onlineTimer           = nullptr;
    _shouldBegoneInstantly = true;
}

// PORT: -[PROBattleScene onlineTimerIsOverForSubject:]  @ 0x000f59a8
void PROBattleScene::onlineTimerIsOverForSubject(int subject0)
{
    removeOnlineTimer();
    if (subject0 != 0)
        return;
    Audio::shared().playEffect("AchievementSound.wav");
    if (!_forcingMicromonChange)
    {
        // The local player ran out of time: the turn is spent and the opponent is told.
        unschedule("enemyTakingTooLong");
        _turnManager->schedule([tm = _turnManager](float) { tm->spendTurn(); }, 0.6f, "spendTurn");
        schedule([this](float) { executeTurn(); }, 1.1f, "executeTurn");
        _battleMenu->runFailed();
        _battleMenu->closePartySelector();
        _battleMenu->setVisible(false);
        _staminaLabel->setVisible(false);
        _staminaBar->setVisible(false);
        _staminaBarBackground->setVisible(false);
        OnlineBattleManager::sharedManager()->sendMessage(ax::ValueMap{{"Type", ax::Value("SpendTurn")}});
    }
    else
    {
        // Out of time while a replacement was due: the first living monster is sent in.
        _battleMenu->monsterChosen(indexOfFirstAliveMicromonInPlayerParty());
        _battleMenu->runFailed();
        _battleMenu->closePartySelector();
        _battleMenu->setVisible(false);
        _staminaLabel->setVisible(false);
        _staminaBar->setVisible(false);
        _staminaBarBackground->setVisible(false);
    }
}

// PORT: -[PROBattleScene animateFrontIsland]
// PORT-AUTO
void PROBattleScene::animateFrontIsland()
{
    this->unschedule("animateFrontIsland");
    return;
}

// PORT: -[PROBattleScene beginCaughtMonsterSequence]  @ 0x001055b0
void PROBattleScene::beginCaughtMonsterSequence()
{
    unschedule("beginCaughtMonsterSequence");
    Audio::shared().playBackgroundMusic("CaptureMusic.mp3");
    _backMonster->sprite()->runAction(FadeOut::create(1.5f));
    loadCommentaryWithText("Capture successful!");
    loadPostScreenWithMode("captured");
}

// PORT: -[PROBattleScene allowTouchOnEvolutionScreen]
// PORT-AUTO
void PROBattleScene::allowTouchOnEvolutionScreen()
{
    this->unschedule("allowTouchOnEvolutionScreen");
    _canExitFromEvolutionScreen = 1;
    return;
}

// PORT: -[PROBattleScene showInterface]  @ 0x00107abc
void PROBattleScene::showInterface()
{
    auto setShown = [](ax::Node* node) {
        if (node)
            node->setVisible(true);
    };
    setShown(_battleMenu);
    setShown(_turnManager);
    setShown(_backStatus);
    setShown(_frontStatus);
    setShown(_staminaBar);
    setShown(_staminaLabel);
    setShown(_staminaBarBackground);
    setShown(_commentary);
    if (_frontPartyIndicator && !_vaitheBattle)
        _frontPartyIndicator->setVisible(true);
}

// PORT: -[PROBattleScene hideInterface]  @ 0x00107c38
void PROBattleScene::hideInterface()
{
    auto setHidden = [](ax::Node* node) {
        if (node)
            node->setVisible(false);
    };
    setHidden(_battleMenu);
    setHidden(_turnManager);
    setHidden(_backStatus);
    setHidden(_frontStatus);
    setHidden(_staminaBar);
    setHidden(_staminaLabel);
    setHidden(_staminaBarBackground);
    if (_frontPartyIndicator && !_vaitheBattle)
        _frontPartyIndicator->setVisible(false);
}

// PORT: -[PROBattleScene allowExitFromCaughtMicromonScene]
// PORT-AUTO
void PROBattleScene::allowExitFromCaughtMicromonScene()
{
    this->unschedule("allowExitFromCaughtMicromonScene");
    _canExitFromCaughtMicromonScene = 1;
    return;
}

// PORT: -[PROBattleScene allowExitFromLootScene]
// PORT-AUTO
void PROBattleScene::allowExitFromLootScene()
{
    this->unschedule("allowExitFromLootScene");
    _canExitFromLootScreen = 1;
    return;
}

// PORT: -[PROBattleScene getBattleLoot]
// PORT-AUTO
ax::ValueVector PROBattleScene::getBattleLoot()
{
    auto IVar1 = (_enemyAI)->getBattleLoot();
    return IVar1;
}

// PORT: -[PROBattleScene getPartyMonsterIndex]
// PORT-AUTO
int PROBattleScene::getPartyMonsterIndex()
{
    return _partyMonsterIndex;
}

// PORT: -[PROBattleScene setPartyMonsterIndex:]
// PORT-AUTO
void PROBattleScene::setPartyMonsterIndex(int index0)
{
    _partyMonsterIndex = index0;
    return;
}

// PORT: -[PROBattleScene ccTouchesEnded:withEvent:]
// PORT-AUTO
void PROBattleScene::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    return;
}

// PORT: -[PROBattleScene updateHatchingEggs]
// PORT-AUTO
void PROBattleScene::updateHatchingEggs()
{
    auto IVar1 = GameData::sharedData();
    (IVar1)->updateEggHatchingCounters();
    return;
}

// PORT: -[PROBattleScene getCapturedMonsterData]
ax::ValueMap* PROBattleScene::getCapturedMonsterData()
{
    return _capturedMonsterData;
}

// PORT: -[PROBattleScene getTimesUsedGreed]
// PORT-AUTO
int PROBattleScene::getTimesUsedGreed()
{
    return _timesUsedGreed;
}

// PORT: -[PROBattleScene disableAllInteractions]  @ 0x00109e74
void PROBattleScene::disableAllInteractions()
{
    _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getPrimaryMenu(), false);
    _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getSkillsMenu(), false);
    _battleMenu->setMenuActive(false);
    disableCaptureButton();
    unschedule("disableAllInteractions");
}

// PORT: -[PROBattleScene enableAllInteractions]  @ 0x00109fb8
void PROBattleScene::enableAllInteractions()
{
    _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getPrimaryMenu(), true);
    _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getSkillsMenu(), true);
    _battleMenu->setMenuActive(true);
    enableCaptureButton();
    if (getChildByTag(0x1e1b9))
        removeChildByTag(0x1e1b9, true);
    unschedule("enableAllInteractions");
}

// PORT: -[PROBattleScene getBattleMenu]
// PORT-AUTO
PROBattleMenu* PROBattleScene::getBattleMenu()
{
    return _battleMenu;
}

// PORT: -[PROBattleScene getBattleBuffers]
// PORT-AUTO
PROBattleBuffers* PROBattleScene::getBattleBuffers()
{
    return _buffers;
}

// PORT: -[PROBattleScene respondToBattleTesterButtonTag:]  @ 0x0010a510
void PROBattleScene::respondToBattleTesterButtonTag(int tag0)
{
    auto gd      = GameData::sharedData();
    auto levelOf = [](PROBattleMonster* monster) {
        return objc::intValue(at(asMap(at(monster->getInstanceData(), "Stats")), "LEVEL"));
    };
    // Rebuilds a monster at another level and refreshes its status panel.
    auto regenerate = [&](PROBattleMonster* monster, PROBattleStatus* status, int level) {
        monster->overwriteInstanceData(gd->generateDataForMicromonWithLevelAndGrowthRate(
            objc::str(at(monster->getInstanceData(), "Name")), level, 10));
        status->loadWithData(monster->getInstanceData());
    };
    switch (tag0)
    {
    case 0:
    {
        // Next background of the tester's list (the list wraps after index 9, the elements list has no index 10).
        int next = objc::intValue(at(_testData, "Background")) + 1;
        if (objc::intValue(at(_testData, "Background")) > 9)
            next = 0;
        const ax::Value& element             = at(asList(at(_testData, "Elements")), next);
        const ax::Value& file                = at(asList(at(_testData, "BackgroundFiles")), next);
        _battleInformation["TerrainElement"] = element;
        _battleInformation["Background"]     = file;
        _background->loadSpriteWithFile(objc::str(file));
        _testData["Background"] = ax::Value(next);
        applyTerrainElementOnMonster("Back");
        applyTerrainElementOnMonster("Front");
        _frontStatus->loadWithData(_frontMonster->getInstanceData());
        _backStatus->loadWithData(_backMonster->getInstanceData());
        break;
    }
    case 1:
        regenerate(_backMonster, _backStatus, std::min(levelOf(_backMonster) + 1, 99));
        loadStaminaBar();
        break;
    case 2:
        regenerate(_backMonster, _backStatus, std::max(levelOf(_backMonster) - 1, 1));
        loadStaminaBar();
        break;
    case 3:
        regenerate(_frontMonster, _frontStatus, std::min(levelOf(_frontMonster) + 1, 99));
        break;
    case 4:
        regenerate(_frontMonster, _frontStatus, std::max(levelOf(_frontMonster) - 1, 1));
        break;
    case 5:
    {
        // Steps through the skill table four skills at a time.
        std::vector<std::string> names;
        for (const auto& entry : gd->skillsData())
            names.push_back(entry.first);
        std::sort(names.begin(), names.end(),
                  [](const std::string& a, const std::string& b) { return lowercase(a) < lowercase(b); });
        const int count = static_cast<int>(names.size());
        int start       = objc::intValue(at(_testData, "ActiveSkillIndex")) + 4;
        int n           = std::min(count - start, 4);
        if (n < 1)
        {
            start = 0;
            n     = 4;
        }
        ax::ValueVector skills;
        for (int i = start; i < start + n; ++i)
            skills.push_back(ax::Value(i >= 0 && i < count ? names[i] : std::string()));
        _battleMenu->loadSkillsMenuWithSkillsAndPassive(skills, _backMonster->getPassiveSkill());
        _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getSkillsMenu(), true);
        _backMonster->getInstanceData()["Skills"] = ax::Value(skills);
        _testData["ActiveSkillIndex"]             = ax::Value(start >= count ? -4 : start);
        break;
    }
    case 6:
    {
        std::vector<std::string> names;
        for (const auto& entry : gd->passiveSkillsData())
            names.push_back(entry.first);
        int next = objc::intValue(at(_testData, "PassiveSkillIndex")) + 1;
        if (static_cast<int>(names.size()) <= next)
            next = -1;
        const std::string passive = next < 0 ? std::string() : names[next];
        _battleMenu->loadSkillsMenuWithSkillsAndPassive(asList(at(_backMonster->getInstanceData(), "Skills")), passive);
        _backMonster->getInstanceData()["PassiveSkill"] = ax::Value(passive);
        _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getSkillsMenu(), true);
        _testData["PassiveSkillIndex"] = ax::Value(next);
        setPassiveLabelTextTo(passive);
        break;
    }
    case 7:
    {
        const int maxStamina = objc::intValue(at(asMap(at(_backMonster->getInstanceData(), "Stats")), "MAXEP"));
        _backMonster->getInstanceData()["Stats"].asValueMap()["EP"] = ax::Value(maxStamina);
        loadStaminaBar();
        break;
    }
    case 8:
    {
        static const char* const kMonsters[] = {"Mandrill", "Diroaster", "Tailgust", "Gurgita", "Vidri", "Bleefly"};
        const int count                      = static_cast<int>(sizeof(kMonsters) / sizeof(kMonsters[0]));
        int index                            = 0;
        if (objc::intValue(at(_testData, "BackMonsterIndex")) + 1 < count)
            index = objc::intValue(at(_testData, "BackMonsterIndex")) + 1;
        const int level              = levelOf(_backMonster);
        const ax::ValueVector skills = asList(at(_backMonster->getInstanceData(), "Skills"));
        const ax::Value passive      = at(_backMonster->getInstanceData(), "PassiveSkill");
        ax::ValueMap data            = gd->generateDataForMicromonWithLevelAndGrowthRate(kMonsters[index], level, 10);
        replaceMonsterAtDirectionWithData("Back", data);
        _backMonster->getInstanceData()["Skills"]       = ax::Value(skills);
        _backMonster->getInstanceData()["PassiveSkill"] = passive;
        _battleMenu->loadSkillsMenuWithSkillsAndPassive(skills, objc::str(passive));
        _battleMenu->modifyMenuWithEnabledValue(_battleMenu->getSkillsMenu(), true);
        _testData["BackMonsterIndex"] = ax::Value(index);
        _buffers->loadBuffersForBackMonsters({&_backMonster->getInstanceData()});
        break;
    }
    case 9:
    {
        static const char* const kMonsters[] = {"Findore", "Vigler", "Caterpot"};
        const int count                      = static_cast<int>(sizeof(kMonsters) / sizeof(kMonsters[0]));
        int index                            = 0;
        if (objc::intValue(at(_testData, "FrontMonsterIndex")) + 1 < count)
            index = objc::intValue(at(_testData, "FrontMonsterIndex")) + 1;
        const int level              = levelOf(_frontMonster);
        const ax::ValueVector skills = asList(at(_frontMonster->getInstanceData(), "Skills"));
        const ax::Value passive      = at(_frontMonster->getInstanceData(), "PassiveSkill");
        ax::ValueMap data            = gd->generateDataForMicromonWithLevelAndGrowthRate(kMonsters[index], level, 10);
        replaceMonsterAtDirectionWithData("Front", data);
        _frontMonster->getInstanceData()["Skills"]       = ax::Value(skills);
        _frontMonster->getInstanceData()["PassiveSkill"] = passive;
        _testData["FrontMonsterIndex"]                   = ax::Value(index);
        _buffers->loadBuffersForFrontMonsters({&_frontMonster->getInstanceData()});
        // Each stand-in gets one fixed skill.
        const char* skill = nullptr;
        switch (index)
        {
        case 1:
            skill = "Splash";
            break;
        case 2:
            skill = "Flame";
            break;
        case 3:
            skill = "Air Pellet";
            break;
        case 4:
            skill = "Rock Smash";
            break;
        default:
            break;
        }
        if (skill)
            _enemyAI->currentMicromon()["Skills"] = ax::Value(ax::ValueVector{ax::Value(skill)});
        break;
    }
    default:
        break;
    }
}

// PORT: -[PROBattleScene memoryUsage]  @ 0x0010b944
unsigned int PROBattleScene::memoryUsage()
{
    // Resident memory of the process in megabytes.
#if defined(__linux__) || defined(__ANDROID__)
    std::ifstream statm("/proc/self/statm");
    unsigned long long size     = 0;
    unsigned long long resident = 0;
    if (statm >> size >> resident)
        return static_cast<unsigned int>((resident * static_cast<unsigned long long>(sysconf(_SC_PAGESIZE))) >> 20);
#endif
    return 0;
}

// PORT: -[PROBattleScene changeStaminaZOrderTo:]
// PORT-AUTO
void PROBattleScene::changeStaminaZOrderTo(int to0)
{
    this->reorderChild(_staminaBarBackground, to0 - 1);
    this->reorderChild(_staminaBar, to0);
    this->reorderChild(_staminaLabel, to0);
    return;
}

// PORT: -[PROBattleScene changeStaminaOpacityTo:]  @ 0x0010b9f8
void PROBattleScene::changeStaminaOpacityTo(int to0)
{
    const auto opacity = static_cast<uint8_t>(to0 & 0xff);
    if (_staminaLabel)
        _staminaLabel->setOpacity(opacity);
    if (_staminaBar && _staminaBar->bar())
        _staminaBar->bar()->setOpacity(opacity);
}

// PORT: -[PROBattleScene hideStamina]  @ 0x0010ba5c
void PROBattleScene::hideStamina()
{
    if (_staminaLabel)
        _staminaLabel->setVisible(false);
    if (_staminaBarBackground)
        _staminaBarBackground->setVisible(false);
    if (_staminaBar)
        _staminaBar->setVisible(false);
}

// PORT: -[PROBattleScene showStamina]  @ 0x0010bab8
void PROBattleScene::showStamina()
{
    if (_staminaLabel)
        _staminaLabel->setVisible(true);
    if (_staminaBarBackground)
        _staminaBarBackground->setVisible(true);
    if (_staminaBar)
        _staminaBar->setVisible(true);
}

// PORT: -[PROBattleScene updateChanceToReboot:]
// PORT-AUTO
void PROBattleScene::updateChanceToReboot(int reboot0)
{
    _currentChanceForReboot = reboot0;
    return;
}

// PORT: -[PROBattleScene getTurnManager]
// PORT-AUTO
PROBattleTurnManager* PROBattleScene::getTurnManager()
{
    return _turnManager;
}

// PORT: -[PROBattleScene multiplayerLocalPlayerDisconnected]  @ 0x0010be30
void PROBattleScene::multiplayerLocalPlayerDisconnected()
{
    if (leavingBattle())
        return;
    setLeavingBattle(true);
    if (auto* next = dynamic_cast<ax::Scene*>(OnlinePostBattle::sceneWithStatus(3)))
        ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(3.0f, next));
}

// PORT: -[PROBattleScene multiplayerEnemyPlayerDisconnected]  @ 0x0010bee0
void PROBattleScene::multiplayerEnemyPlayerDisconnected()
{
    if (leavingBattle())
        return;
    setLeavingBattle(true);
    // The status shown on the post-battle screen depends on whether the second turn was reached.
    const int status = _turn < 2 ? 4 : 2;
    if (auto* next = dynamic_cast<ax::Scene*>(OnlinePostBattle::sceneWithStatus(status)))
        ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(3.0f, next));
}

// PORT: -[PROBattleScene zoomToEnemy]
// PORT-AUTO
void PROBattleScene::zoomToEnemy()
{
    this->zoom(2);
    return;
}

// PORT: -[PROBattleScene zoomToLocal]
// PORT-AUTO
void PROBattleScene::zoomToLocal()
{
    this->zoom(1);
    return;
}

// PORT: -[PROBattleScene playTurnSound]
// PORT-AUTO
void PROBattleScene::playTurnSound()
{
    this->unschedule("playTurnSound");
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("AchievementSound.wav"));
    return;
}

// The AI and the buffer table are not children of the scene: they are retained when loaded.
PROBattleScene::~PROBattleScene()
{
    AX_SAFE_RELEASE(_enemyAI);
    AX_SAFE_RELEASE(_buffers);
}

// PORT: +[PROBattleScene scene]  @ 0x000f06f0
ax::Scene* PROBattleScene::scene()
{
    // On windows wider than the 4-inch iPhone, the battle is laid out as on that phone (its background,
    // zoom shots and panels were made for 568 pt) and centred, with black bands on both sides.
    const float window = Director::getInstance()->getVisibleSize().width;
    const bool onStage = window > kStageWidth;
    setStageWidth(onStage ? kStageWidth : 0.0f);

    auto* scene  = ax::Scene::create();
    auto* battle = mm::create<PROBattleScene>();
    if (!battle)
    {
        setStageWidth(0.0f);
        return scene;
    }
    battle->_onStage = onStage;
    scene->addChild(battle);
    if (onStage)
    {
        const float side   = (window - kStageWidth) * 0.5f;
        const float height = winSize().height;
        battle->setPosition(Vec2(side, 0.0f));
        // Above everything the battle draws, so zoomed backgrounds and slide-ins stop at the stage edge.
        auto* left = LayerColor::create(Color4B::BLACK, side, height);
        left->setPosition(Vec2::ZERO);
        scene->addChild(left, 100000);
        auto* right = LayerColor::create(Color4B::BLACK, window - side - kStageWidth, height);
        right->setPosition(Vec2(side + kStageWidth, 0.0f));
        scene->addChild(right, 100000);
    }
    return scene;
}

void PROBattleScene::onExit()
{
    // Other scenes use the whole window.
    setStageWidth(0.0f);
    ax::Layer::onExit();
}

}  // namespace mm
