#include "game/Game.h"

#include "core/Audio.h"
#include "core/Input.h"
#include "game/Apostoli.h"
#include "game/CanisterTracker.h"
#include "game/CircleBar.h"
#include "game/CurrencyView.h"
#include "game/Darkness.h"
#include "game/DialogManager.h"
#include "game/DigitalFloor.h"
#include "game/EagleView.h"
#include "game/EagleViewController.h"
#include "game/Event.h"
#include "game/FallingRocks.h"
#include "game/FogScreen.h"
#include "game/GameData.h"
#include "game/GameTitle.h"
#include "game/Grass.h"
#include "game/Guardian.h"
#include "game/InitialMicromonSelection.h"
#include "game/KeyItems.h"
#include "game/LoadingScreen.h"
#include "game/MapBanner.h"
#include "game/MatrixFragments.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/SafariTimer.h"
#include "game/SpriteCharacter.h"
#include "game/StoryTeller.h"
#include "stubs/OnlineArena.h"
#include "ui/VirtualJoystick.h"

#include <cmath>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;

// [[GameData switches] objectForKey:name] isEqualToString:value]
bool switchIs(const char* name, const char* value)
{
    return mm::at(mm::GameData::sharedData()->switches(), name).asString() == value;
}

// -[Game onEnter] fast travel destinations: static mapNames[] (read from the binary, 0x280a98).
const char* const kFastTravelMaps[5] = {"minisite_research", "town_navia_1", "town_magma_1", "town_aera_3",
                                        "town_mineralia_1"};
}  // namespace

using namespace ax;

namespace mm
{
// PORT: -[Game init]  @ 0x0006729c
bool Game::init()
{
    if (!Layer::init())
        return false;
    auto* gd = GameData::sharedData();

    // Debug overlay showing the running event (hidden).
    if (auto* box = Sprite::create("RunningEventBox.png"))
    {
        box->setAnchorPoint(Vec2::ZERO);
        box->setPosition(Vec2(0.0f, 200.0f));
        addChild(box, 999999999);
        box->setVisible(false);
        _spawnCorrectionsDone = 0;
        // Arial is an iOS system font (not shipped with the game): use the platform font of that name.
        _runningEventLabel = Label::createWithSystemFont("", "Arial", 12.0f);
        _runningEventLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
        _runningEventLabel->setPosition(Vec2(5.0f, box->getContentSize().height * 0.5f));
        box->addChild(_runningEventLabel, 0);
    }
    gd->setWillGoToTitleScreen(false);
    gd->setGameState(1);
    setUsingHealingConsole(false);
    _madeRunningShoesErrorSound = false;
    _movementAllowed            = true;
    _thereWasAConfirmationBox   = false;
    _grassParticleCounter       = 0;
    _usingIPad                  = gd->ipad();
    _grassBattlesAllowed        = true;
    _canSpawnGrassEffect        = false;
    _preDealloced               = false;
    _autoStartupPositionHandled = false;
    _enteredOnce                = false;
    _cameraOffset               = Vec2::ZERO;
    _grassToBeUsedForBattleTrigger = nullptr;
    // PORT: [[CCTextureCache sharedTextureCache] startDisposalPoolNamed:@"game"] (custom disposal pool): not needed.
    _screenShaking = false;
    _bubblexes.clear();
    _queuedGrassRecoveries.clear();
    // -[Game init]: bubblexes are updated every 0.02 s (the dictionary lives in EventActions).
    schedule([this](float) { updateBubblexes(); }, 0.02f, "updateBubblexes");
    _keepInterfaceOnDialog     = false;
    _movieMode                 = false;
    _automaticEventsInterpreted = false;
    _displayTalkBubble         = true;
    _teleportInterfaceOpen     = false;
    gd->refreshMusicVolume();
    gd->refreshSoundVolume();
    _lastKnownJoystickDirection = 0;
    _cameraLocked               = false;
    // PORT: [TestFlight passCheckpoint:...] dropped.
    // PORT: [CCTextureCache removeTownAndWorldFiles] (custom category): the previous map's textures are
    // released by removeUnusedTextures below.
    Director::getInstance()->getTextureCache()->removeUnusedTextures();
    SpriteFrameCache::getInstance()->removeUnusedSpriteFrames();
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("GrassGlowTexture.plist");
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("GrassSleepingTexture.plist");
    _infiniteDessert = gd->mapName() == "pixarahi";
    _darknessMode    = gd->mapName() == "minisite_dungeon";
    if (_darknessMode)
    {
        _darkness = mm::create<Darkness>();
        _darkness->setPosition(Vec2::ZERO);
        addChild(_darkness, 9);
        updateDarknessDisplay();
        schedule([this](float) { updateDarknessDisplay(); }, 0.03f, "updateDarknessDisplay");
    }
    // [self setIsAccelerometerEnabled:YES]: the handler -[Game accelerometer:didAccelerate:] is empty.
    Device::setAccelerometerEnabled(true);
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(
        EventListenerAcceleration::create([this](Acceleration*, ax::Event*) { accelerometerDidAccelerate(nullptr, nullptr); }),
        this);
    _fallingFromFloorCrack   = false;
    _demoBlockScheduled      = false;
    _canShowDemoBlockMessage = true;
    _goToShopMessageScheduled = false;
    _canGoToShopMessage      = true;
    _petOnTop                = false;
    _toReVaitheBattle        = false;
    _bubble                  = nullptr;
    _usingJoystick           = false;
    _movingToMap             = false;
    _shownTalkingBubble      = false;
    enterMapBlackTransition();
    _steps             = 0;
    _puzzleModeActive  = false;
    _questSceneActive  = false;
    _mapName           = gd->mapName();
    _vehicleAllowedOnThisMap = true;
    {
        const auto& mapProps = asMap(at(gd->mapPropertyData(), _mapName));
        const Value& vehicle = at(mapProps, "Vehicle");
        if (!vehicle.isNull())
            _vehicleAllowedOnThisMap = vehicle.asBool();
    }
    if (!_vehicleAllowedOnThisMap)
        gd->playerData()["UsingVehicle"] = Value(0);

    const Vec2 tp = gd->playerPosition();
    _player       = mm::create<Player>();
    if (!gd->saveDataWasLoaded())
    {
        // iPhone: tile coordinates (1-based, Y from the bottom) -> points; iPad: 64 pt tiles.
        if (!gd->ipad())
            _player->setPosition(Vec2(tp.x * 32.0f - 16.0f + 5.0f, tp.y * 32.0f - 16.0f + 5.0f));
        else
            _player->setPosition(Vec2(tp.x * 64.0f - 32.0f + 10.0f, tp.y * 64.0f - 32.0f + 10.0f));
    }
    else
    {
        gd->setSaveDataWasLoaded(false);
        _player->setPosition(gd->playerPosition());
    }
    _player->changeDirection(gd->playerDirection());
    _savedPlayerPosition = _player->getPosition();
    // The original schedules checkJoystick: and updateCamera every 0.01 s; once per frame is equivalent.
    schedule([this](float dt) { checkJoystick(dt); updateCamera(); }, "checkJoystick");

    std::string file = at(asMap(at(gd->mapPropertyData(), _mapName)), "File").asString();
    if (file.empty())
        file = _mapName + ".tmx";
    _map = mm::create<OMap>([&](OMap* m) { return m->initWithMapFile(file); });
    if (!_map)
        return false;
    _map->setPosition(Vec2::ZERO);
    _map->setTag(10);
    addChild(_map, 0);
    loadSpawnPoints();
    createCollisions();
    hideMeta();

    // interactiveLayer: holds the player and events, at the "Player" layer depth.
    _interactiveLayer = Node::create();
    _interactiveLayer->setPosition(Vec2::ZERO);
    _interactiveLayer->setTag(0x19);
    _map->map()->addChild(_interactiveLayer, _map->playerZ());
    _interactiveLayer->addChild(_player, 2);
    createEvents();
    createMapSprites();
    gd->setGreenTransferAnimation(false);
    createIcons();
    schedule([this](float) { updateParticles(); }, 0.5f, "updateParticles");
    createQuestButton();
    createActionButton();
    _dialogManager = mm::create<DialogManager>();
    _dialogManager->setPosition(Vec2::ZERO);
    addChild(_dialogManager, 100001);

    // [self joystick]: creates the floating stick (VirtualJoystick, see GameMovement.cpp).
    joystick();
    registerWithTouchDispatcher();
    Input::shared().attachKeyboard(this);
    auto* keys         = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_F3)
            toggleDebugOverlay();
        // port: desktop input. Space acts as a finger on the action button
        // (held = run, released = talk/interact), like the touch button.
        if (code == EventKeyboard::KeyCode::KEY_SPACE && _actionButton && _actionButton->isEnabled())
            _actionButton->selected();
    };
    keys->onKeyReleased = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_SPACE && _actionButton && _actionButton->isSelected())
        {
            _actionButton->unselected();
            _actionButton->activate();
        }
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);
    if (const char* d = std::getenv("MICROMON_DEBUG"); d && *d == '1')
        toggleDebugOverlay();

    _dayTransitionActive = false;
    _puzzleModeActive    = false;
    _enteringBattle      = false;
    schedule([this](float) { checkPlayerCollisionWithGrass(); }, 0.05f, "checkPlayerCollisionWithGrass");
    schedule([this](float) { updateTimerForGrasses(); }, 1.0f, "updateTimerForGrasses");
    _footprints.clear();
    _footprintsSteps = 0;
    checkForFootprints();
    checkForFoam();
    checkForClouds();
    checkForCustoms();
    createParticles();
    checkForWind();
    loadRectCollisions();
    loadRegions();
    checkForAgujas();
    _player->setScale(0.95f);
    checkForSeagulls();
    checkAutoBGM();
    checkForIcebergs();
    checkForLavaGlow();
    checkForMagmaSparks();
    checkLavaBubbles();
    _tempPlayerBehindHUDPosition = Vec2::ZERO;
    schedule([this](float) { checkForPlayerBehindHUD(); }, 0.15f, "checkForPlayerBehindHUD");
    checkForSkyEmitter();
    loadTeleportButton();
    loadStaminaBar();
    _weakStamina   = false;
    _playerRunning = false;
    schedule([this](float) { recoverStamina(); }, 0.05f, "recoverStamina");
    _actionButtonState = "";
    _canInteract       = true;
    schedule([this](float) { followStaminaBar(); }, 0.005f, "followStaminaBar");
    schedule([this](float) { checkForPressedActionButton(); }, "checkForPressedActionButton");
    loadWalkSmokeEmitter();
    loadDexAndBackpackButtons();
    loadKeyItems();
    updateGrassZ();
    _runningSoundIndex = 1;
    schedule([this](float) { playRunningSound(); }, 0.26f, "playRunningSound");
    if (at(asMap(at(gd->mapPropertyData(), _mapName)), "Interior").asString() == "YES")
    {
        if (_backpackButton)
            _backpackButton->setVisible(false);
        if (_microDexButton)
            _microDexButton->setVisible(false);
        if (_questButtonMenu)
            _questButtonMenu->setVisible(false);
        if (_keyItems)
            _keyItems->setVisible(false);
    }
    // The player's extra offset (set by fast travel / transfers), x1 on iPhone, x2 on iPad.
    {
        const float k = _usingIPad ? 2.0f : 1.0f;
        _player->setPosition(_player->getPosition() + gd->extraPostion() * k);
    }
    _lastPushDirection     = "";
    _lastJoystickDirection = "";
    _balanceMode           = false;
    _balanceLost           = false;
    _choosingBalanceDirection = false;
    _balanceWind           = 0.0f;
    _ax                    = 0.0f;
    _ay                    = 0.0f;
    _balanceControl        = 0.0f;
    _floorCracks.clear();
    _lastFloorCrackTag       = 0;
    _floorCrackFallScheduled = false;
    _nextCrackVibrationValue = 0.0f;
    _crackVibrationRight     = false;
    createFloorCracks();
    loadWaterGlows();
    if (lowercase(at(gd->playerData(), "CurrentPet").asString()) == "b002")
        gd->playerData()["CurrentPet"] = Value("");
    _forcingB002Pet = lowercase(_mapName) == "minisite_dungeon";
    if (_forcingB002Pet)
        gd->playerData()["CurrentPet"] = Value("B002");
    if (!gd->usingVehicle())
    {
        if (!at(gd->playerData(), "CurrentPet").asString().empty())
            loadPet();
    }
    schedule([this](float) { updatePetZOrder(); }, 0.01f, "updatePetZOrder");
    loadEntradas();
    loadEagleMap();
    loadCurrencyView();

    // "New quest" button (selector -[Game e]) with the pencil icon.
    auto* questMenu = Menu::create();
    questMenu->setPosition(Vec2::ZERO);
    addChild(questMenu, 100);
    _newQuestButton = MenuItemImage::create("71.png", "72.png", [this](ax::Object*) { e(); });
    questMenu->addChild(_newQuestButton, 0);
    _newQuestButton->setPosition(Vec2(winSize().width - _newQuestButton->getContentSize().width * 0.5f, 175.0f));
    if (gd->ipad())
        _newQuestButton->setPosition(Vec2(_newQuestButton->getPosition().x, _newQuestButton->getPosition().y + 275.0f));
    questMenu->setTag(0x77f);
    auto* pencil = Sprite::create("QuestPencil.png");
    pencil->setPosition(Vec2(27.0f, 64.0f));
    if (gd->ipad())
        pencil->setPosition(pencil->getPosition() + Vec2(30.0f, 65.0f));
    _newQuestButton->addChild(pencil, 10);
    pencil->runAction(RepeatForever::create(Sequence::create(RotateBy::create(0.4f, 12.0f),
                                                             RotateBy::create(0.8f, -24.0f),
                                                             RotateBy::create(0.4f, 12.0f), nullptr)));
    loadStairs();
    _stairY = 0;
    _usingCanisterSystem = false;
    if (gd->usingCanisterSystem())
        loadCanisterSystem();
    loadGrasses();
    if (_eagleMap && _eagleMap->map())
        _eagleMap->map()->updateQuestSignals();
    loadNotifications();
    if (_infiniteDessert)
    {
        auto* fog = mm::create<FogScreen>();
        setFogScreen(fog);
        addChild(fog, 10);
    }
    checkForEventZPosition();
    _foughtWithB002             = false;
    _canKillBlackScreenOnEnter  = true;

    // Fixed player start positions for some story moments (absolute points, x2 on iPad).
    {
        const float k      = _usingIPad ? 2.0f : 1.0f;
        const std::string m = lowercase(gd->mapName());
        auto place = [&](float x, float y, const char* direction, bool handled) {
            _player->setPosition(Vec2(x * k, y * k));
            if (direction)
                _player->sprite()->changeDirection(direction);
            if (handled)
                _autoStartupPositionHandled = true;
        };
        if (m == "world_navia_4")
        {
            if (switchIs("TalkedWithZeth", "NO"))
                place(1032, 512, nullptr, true);
        }
        else if (m == "world_magma_1")
        {
            if (switchIs("LookingForLethar", "YES") && switchIs("FoundCyborg", "NO"))
                place(928, 1216, "Left", true);
        }
        else if (m == "town_navia_1")
        {
            if (switchIs("TalkedWithMalkNavia", "NO"))
                place(450, 544, nullptr, true);
        }
        else if (m == "extra_aera_2")
        {
            if (switchIs("Fragment3", "NO"))
                place(240, 144, "Up", true);
        }
        else if (m == "route_3")
        {
            if (switchIs("SeenAaron", "NO"))
                place(400, 96, nullptr, false);
        }
        else if (m == "world_magma_3")
        {
            if (switchIs("BlackRootMember", "NO"))
                place(128, 192, "Right", true);
        }
        else if (m == "extra_magma_1")
        {
            if (switchIs("BeatLethar", "YES") && switchIs("AfterLetharBattle", "NO"))
                place(241, 175, "Up", false);
        }
        else if (m == "world_aera_4")
        {
            // nothing
        }
        else if (m == "world_aera_2")
        {
            if (switchIs("MetTornadoes", "NO"))
                place(776, 320, "Down", true);
        }
        else if (m == "interior_mineralia_1")
        {
            if (switchIs("BeatEvan", "YES") && switchIs("MetLincoln", "NO"))
                place(286, 110, "Up", false);
            if (switchIs("GotPebbles", "YES") && switchIs("LincolnHasPebbles", "NO"))
                place(286, 110, "Up", false);
        }
        else if (m == "world_mineralia_4")
        {
            if (switchIs("LincolnHasPebbles", "YES") && switchIs("BeatDiggers", "NO"))
                place(874, 378, "Down", false);
        }
        else if (m == "world_mineralia_1")
        {
            if (switchIs("BeatDiggers", "YES") && switchIs("RescuedJade", "NO"))
                place(576, 318, "Up", true);
        }
    }
    perfectCamera();
    setViewpointCenter(_player->getPosition());
    updateCamera();

    // Map banner (shown when entering a map whose banner differs from the previous map's).
    {
        const std::string banner = at(asMap(at(gd->mapPropertyData(), gd->mapName())), "Banner").asString();
        bool showBanner          = !banner.empty();
        if (showBanner && !gd->lastMapName().empty() &&
            at(asMap(at(gd->mapPropertyData(), gd->lastMapName())), "Banner").asString() == banner)
            showBanner = false;
        if (showBanner)
        {
            auto* mapBanner = mm::create<MapBanner>([](MapBanner* b) { return b->initWithFile("MapBannerNew.png"); });
            mapBanner->setPosition(Vec2::ZERO);
            addChild(mapBanner, 999999);
            const Value& title = at(asMap(at(gd->mapPropertyData(), _mapName)), "Title");
            if (!title.isNull())
            {
                auto* bannerSprite = dynamic_cast<Node*>(mapBanner->getSprite());
                auto* label        = Label::createWithBMFont("BannerFont.fnt", uppercase(title.asString()));
                label->setAnchorPoint(Vec2(0.5f, 0.5f));
                if (bannerSprite)
                {
                    const Size cs = bannerSprite->getContentSize();
                    label->setPosition(Vec2(cs.width * 0.5f - (_usingIPad ? 24.0f : 12.0f), cs.height * 0.5f));
                    bannerSprite->addChild(label, 0);
                }
                else
                {
                    label->setPosition(Vec2(_usingIPad ? -24.0f : -12.0f, 0.0f));
                }
                label->setScale(0.95f);
            }
        }
    }
    gd->setLastMapName(gd->mapName());
    loadVehicleMenu();
    {
        const std::string m = lowercase(_mapName);
        _randomBattlesActive = m == "minisite_dungeon" || m == "route_5" || m == "pixarahi" || m == "route_6_1" ||
                               m == "route_6_2";
        _randomBattleSteps = 0;
        if (m == "minisite_growtown")
        {
            _digitalFloor = mm::create<DigitalFloor>();
            _digitalFloor->setPosition(Vec2::ZERO);
            addChild(_digitalFloor, -1);
        }
        if (m == "route_6_3")
        {
            _matrixFragments = mm::create<MatrixFragments>();
            _matrixFragments->setPosition(Vec2::ZERO);
            addChild(_matrixFragments, 100);
            // CCLiquid(waves 22, amplitude 6, grid 45x45, duration 24) on the tiled map, forever.
            _map->map()->runAction(RepeatForever::create(Liquid::create(24.0f, Size(45.0f, 45.0f), 22, 6.0f)));
        }
    }
    _safariMap = false;
    {
        // [mapName componentsSeparatedByString:@"."]: first component.
        auto parts = split(_mapName, ".");
        if (!parts.empty() && lowercase(parts[0]) == "safari")
        {
            _safariMap = true;
            if (!(lowercase(_mapName) == "safari_navia" && switchIs("EnteredSafariNavia", "NO")))
            {
                _safariTimer = mm::create<SafariTimer>();
                _safariTimer->setPosition(Vec2::ZERO);
                addChild(_safariTimer, 1000000);
                schedule([this](float) { checkSafariTimerFinished(); }, 1.0f, "checkSafariTimerFinished");
            }
        }
    }
    loadFlorcitas();
    loadHypnos();
    loadLeaves();
    loadPopupManager();
    Director::getInstance()->getTextureCache()->removeUnusedTextures();
    schedule([this](float) { checkForAutoFootprintsAndSmoke(); }, 0.01f, "checkForAutoFootprintsAndSmoke");
    _pointsForFrenzy.clear();
    _frenzyMode          = false;
    _infiniteShakeActive = false;
    if (lowercase(gd->mapName()) == "route_5" && gd->boolForSwitch("MalkBurgle") && !gd->boolForSwitch("BeatVaithe"))
    {
        startInfiniteShake();
        _fallingRocks = mm::create<FallingRocks>();
        _fallingRocks->setPosition(Vec2::ZERO);
        addChild(_fallingRocks, 100);
    }
    if (lowercase(gd->mapName()) == "minisite_root" && gd->boolForSwitch("BeatLeah") && !gd->boolForSwitch("BeatVaithe"))
        startEmergencyRedLight();
    _foughtVaithe = false;
    gd->reportMemoryUsage();
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
    if (lowercase(_mapName) == "route_2" && !at(gd->playerData(), "RequestedReview").asBool())
        schedule([this](float) { requestReview(); }, 2.0f, "requestReview");
    schedule([this](float) { startCheckingForPlayerStuck(); }, 3.0f, "startCheckingForPlayerStuck");
    schedule([this](float) { checkForQueuedSupportData(); }, 3.0f, "checkForQueuedSupportData");
    if (gd->iapProducts().empty() && !gd->requestingIAPProducts())
        gd->loadIAPProducts();  // online: stub
    return true;
}

// PORT: -[Game checkForQueuedSupportData]  @ 0x0006a7c8
void Game::checkForQueuedSupportData()
{
    auto* gd = GameData::sharedData();
    // queuedSupportData is filled by the online "support" feature (not implemented): the
    // queue stays empty, but the original logic is kept.
    auto& queued = gd->queuedSupportData();
    if (queued.empty() || _movieMode || _movingToMap)
        return;
    auto& used = gd->playerData()["UsedSupportIDs"];
    if (used.getType() != Value::Type::VECTOR)
        used = Value(ValueVector());
    for (const auto& entry : queued)
    {
        const ValueMap item = asMap(entry);
        const Value& sec = at(item, "Seconds");
        bool already     = false;
        for (const auto& u : used.asValueVector())
            if (u.asString() == sec.asString())
                already = true;
        if (already)
            continue;
        used.asValueVector().push_back(sec);
        if (!at(item, "Diamonds").isNull() && at(item, "Diamonds").asInt() > 0)
            gd->addDiamonds(at(item, "Diamonds").asInt());
        if (!at(item, "Gold").isNull() && at(item, "Gold").asInt() > 0)
            gd->addGold(at(item, "Gold").asInt());
        if (!at(item, "Reposition").isNull() && at(item, "Reposition").asInt() > 0 && !_spawnPoints.empty())
        {
            // Move the player to the closest spawn point.
            const Vec2 pos = _player->getPosition();
            Vec2 best      = Vec2(at(asMap(_spawnPoints[0]), "x").asFloat(), at(asMap(_spawnPoints[0]), "y").asFloat());
            for (const auto& sp : _spawnPoints)
            {
                const Vec2 c(at(asMap(sp), "x").asFloat(), at(asMap(sp), "y").asFloat());
                if (pos.distance(c) < pos.distance(best))
                    best = c;
            }
            _player->setPosition(best);
            savePlayerPosition();
        }
        if (!at(item, "Heal").isNull() && at(item, "Heal").asInt() > 0)
        {
            auto it = gd->playerData().find("PlayerMobimon");
            if (it != gd->playerData().end() && it->second.getType() == Value::Type::VECTOR)
                for (auto& m : it->second.asValueVector())
                    if (m.getType() == Value::Type::MAP)
                        gd->healMicromon(m.asValueMap());
        }
        queued.clear();
        gd->saveGame();
        gd->showNowSaving();
        unschedule("checkForQueuedSupportData");
        break;
    }
}

// PORT: -[Game gah]  @ 0x0006b758
void Game::gah()
{
    unschedule("gah");
}

// PORT: -[Game checkOrientation]  @ 0x0006e1d0
void Game::checkOrientation()
{
    // The original stores UIDevice.orientation (3 or 4 = landscape right/left) in
    // lastKnownLandscapeOrientation. A desktop window has no device orientation, so the
    // value is left unchanged.
    if (!_balanceMode)
    {
        // PORT: no UIDevice orientation on this platform.
    }
}

// PORT: -[Game e]  @ 0x0006eb30
void Game::e()
{
    if (_movieMode || _interfaceTutorial || popupManagerActive())
        return;
    if (switchIs("TrainWithBot", "YES") && switchIs("PostTraining", "NO") &&
        switchIs("TeleportedToPostTraining", "NO"))
        return;
    saveMapData();
    hideInterface();
    auto* gd = GameData::sharedData();
    gd->setExtraPostion(Vec2::ZERO);
    gd->setTempScreenshot(nullptr);
    // PORT: [gd setTempScreenshot:[AWScreenshot takeAsTexture]] not done: no synchronous screen
    // capture helper exists in the port yet (tempScreenshot stays nil).
    TODO_PORT();
    _questView = mm::create<Apostoli>();
    _questView->setPosition(Vec2::ZERO);
    addChild(_questView, 99999999);
    Audio::shared().playEffect("UI Open Menu.wav");
    // [joystick setIsActive:NO] + joystickbase off screen: the touch stick is replaced by mm::Input.
    Input::shared().setTouchStick(false, 0);
    // PORT: joystickbase off screen / scale 0.01 skipped: the VirtualJoystick shows itself on touch.
}

// PORT: -[Game onEnter]
void Game::onEnter()
{
    ax::Layer::onEnter();
    auto* gd = GameData::sharedData();
    gd->restorePartyBackup();
    gd->setPartyBackup(ValueVector());
    if (gd->shouldShowNowSavingOnMapStart())
    {
        gd->setShouldShowNowSavingOnMapStart(false);
        schedule([this](float) { showNowSavingForAutoSave(); }, 1.0f, "showNowSavingForAutoSave");
    }
    gd->setTransitioningMaps(false);
    unschedule("allowGrassBattles");
    schedule([this](float) { allowGrassBattles(); }, 2.5f, "allowGrassBattles");
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    for (auto* g : _grasses)
        g->fix();

    if (gd->fastTraveling())
    {
        // Fast travel: shrink and fly the player off, then transfer to the destination map.
        const int idx = gd->fastTravelIndex();
        hideInterface();
        static const float kPositions[5][2] = {{19, 4}, {17, 8}, {22, 11}, {23, 5}, {9, 10}};
        static const float kExtras[5][2]    = {{-5, 0}, {-8, 0}, {4, 4}, {8, 2}, {6, 0}};
        if (idx >= 0 && idx < 5)
        {
            _player->runAction(Sequence::create(ScaleTo::create(0.1f, 0.07f, 1.0f), DelayTime::create(0.02f),
                                                MoveBy::create(0.35f, Vec2(0.0f, _usingIPad ? 800.0f : 400.0f)),
                                                nullptr));
            gd->setExtraPostion(Vec2(kExtras[idx][0], kExtras[idx][1]));
            transferToMapWithPositionAndDirection(kFastTravelMaps[idx], Vec2(kPositions[idx][0], kPositions[idx][1]),
                                                  "Down");
        }
        gd->setFastTraveling(false);
        return;
    }
    if (_usingCanisterSystem && _canisterTracker)
    {
        _canisterTracker->refresh();
        _canisterTracker->emptyBasicBar();
    }
    _forcingB002Pet = lowercase(_mapName) == "minisite_dungeon";
    if (_forcingB002Pet)
        gd->playerData()["CurrentPet"] = Value("B002");
    _toReVaitheBattle = false;
    gd->setGameState(1);
    gd->setWillFightReVaithe(false);

    // Replaces the current scene (original: [[CCDirector sharedDirector] replaceScene:[X scene]]).
    // A scene class that is still a stub may return nullptr: Director::replaceScene asserts on it.
    auto replaceWith = [](Scene* scene) {
        if (scene)
            Director::getInstance()->replaceScene(scene);
    };
    auto fadeToTitle = [&]() {
        if (auto* title = GameTitle::scene())
            Director::getInstance()->replaceScene(TransitionFade::create(2.0f, title));
    };

    if (gd->ToOnlineArena())
    {
        _movingToMap    = true;
        _enteringBattle = true;
        _movieMode      = true;
        pause();
        if (auto* arena = OnlineArena::scene())
            Director::getInstance()->replaceScene(TransitionSlideInB::create(0.25f, arena));
        return;
    }

    if (getChildByTag(0xaf173))
    {
        // Close the debug teleport interface.
        for (int i = 5; i > 0; --i)
            if (auto* n = getChildByTag(0xaf173))
                n->removeFromParentAndCleanup(true);
        _teleportInterfaceOpen = false;
        if (_teleportButton)
        {
            _teleportButton->setEnabled(true);
            _teleportButton->setVisible(true);
        }
        for (Node* n : std::initializer_list<Node*>{_actionButton, _vehicleMenu, _newQuestButton, _currencyView,
                                                    _eagleMap, _keyItems, _backpackButton, _microDexButton})
            if (n)
                n->setVisible(true);
    }
    if (!switchIs("SelectingInitialMicromon", "NO"))
    {
        // Back from the initial Micromon selection screen.
        _dialogManager->clearExistingDialogs();
        const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
        Event* ev        = eventCollidesWith(front);
        if (!ev)
        {
            if (_eventAfterBattle)
                interpretEvent(_eventAfterBattle);
        }
        else if (at(ev->eventData(), "_trigger").asString() == "ACTION")
        {
            if ((_canInteract || !_playerRunning) && _canTalkToEvent)
                interpretEvent(ev);
        }
    }
    else
    {
        if (!_movieMode)
        {
            showInterface();
            if (!_movieMode)
            {
                if (_enteredOnce)
                    reloadAvatarSprite();
                const bool hasPetName = !at(gd->playerData(), "CurrentPet").asString().empty();
                if (!_pet)
                {
                    if (!gd->usingVehicle() && hasPetName)
                        loadPet();
                }
                else if (!hasPetName)
                {
                    _pet->removeFromParentAndCleanup(true);
                    setPet(nullptr);
                }
                else
                {
                    reloadPetSprite();
                }
            }
        }
        // Quirk kept: the original removes the black screen whether or not canKillBlackScreenOnEnter is set.
        if (_blackScreen)
        {
            _blackScreen->removeFromParentAndCleanup(true);
            _blackScreen = nullptr;
        }
        if (_loading)
        {
            _loading->removeFromParentAndCleanup(true);
            _loading = nullptr;
        }
        setRotation(0.0f);
        if (!gd->comingFromShop())
        {
            for (Node* n : std::initializer_list<Node*>{_vehicleMenu, _microDexButton, _backpackButton, _keyItems,
                                                        _actionButton})
                if (n)
                    n->setVisible(true);
        }
        setScaleX(1.0f);
        setScaleY(1.0f);
        if (_bubble)
            removeBubble();
        _enteringBattle = false;
        checkAutoBGM();
        const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
        if (Event* ev = eventOverlapsWith(front))
            if (at(ev->eventData(), "_trigger").asString() == "OVERLAP")
                interpretEvent(ev);
        for (auto* ev : _eventNodes)
            ev->refreshQuestSignal();
        if (!_automaticEventsInterpreted)
            interpretAutomaticEvents();
        checkForEventZPosition();
        if (_foughtWithB002 && switchIs("PostTraining", "NO"))
        {
            gd->switches()["TeleportedToPostTraining"] = Value("YES");
            gd->switches()["BotWaitingInGrass"]        = Value("NO");
            for (auto* ev : _eventNodes)
            {
                if (at(ev->eventData(), "_actions").asString() == "BotAfterTutorial")
                {
                    interpretEvent(ev);
                    break;
                }
            }
            for (auto* g : _grasses)
            {
                g->still();
                g->setVibrating(false);
            }
        }
        if (_actionButton)
            _actionButton->setEnabled(true);
    }
    gd->switches()["SelectingInitialMicromon"] = Value("NO");

    // The player is invisible at the start of some cutscenes.
    const std::string lmap = lowercase(gd->mapName());
    auto hidePlayer        = [&]() {
        if (_player && _player->sprite() && _player->sprite()->sprite())
            _player->sprite()->sprite()->setOpacity(0);
    };
    if (lmap == "interior_research" && switchIs("IntroWithMalk", "NO"))
        hidePlayer();
    if (lmap == "minisite_research" && switchIs("IntroWithBot", "NO"))
        hidePlayer();
    if (lmap == "minisite_root" && switchIs("BeatLeah", "NO") && !_handledInvisibilityLethar)
    {
        hidePlayer();
        _handledInvisibilityLethar = true;
    }
    if (lmap == "extra_magma_3" && switchIs("BeatLethar", "NO") && !_handledInvisibilityLethar)
    {
        hidePlayer();
        _handledInvisibilityLethar = true;
    }
    if (lmap == "route_3" && switchIs("SeenAaron", "NO") && !_handledInvisibilityLethar)
    {
        hidePlayer();
        _handledInvisibilityLethar = true;
    }

    if (!gd->comingFromBattle())
    {
        if (gd->comingFromShop() && _eventAfterBattle)
            interpretEvent(_eventAfterBattle);
    }
    else
    {
        for (auto* g : _grasses)
            g->resetSkew();
        if (_blackScreen && _canKillBlackScreenOnEnter && !_foughtWithB002)
        {
            _blackScreen->removeFromParentAndCleanup(true);
            _blackScreen = nullptr;
        }
        const bool won = isYes(at(gd->switches(), "WonBattle"));
        if (!won)
            createBubblexOnTargetOfType("Player", "defeat");
        else if (!_foughtVaithe)
            createBubblexOnTargetOfType("Player", "victory");
        if (!won)
        {
            if (!_eventAfterBattle)
            {
                fadeToTitle();
                _enteringBattle = true;
            }
            else if (at(_eventAfterBattle->eventData(), "_actions").asString() == "BlockZethMiddleway")
            {
                interpretEvent(_eventAfterBattle);
            }
            else
            {
                fadeToTitle();
            }
        }
        else if (_eventAfterBattle)
        {
            interpretEvent(_eventAfterBattle);
        }
        gd->switches()["LostWildBattle"] = Value("NO");
    }
    gd->setComingFromShop(false);
    gd->setComingFromBattle(false);
    if (gd->hasVehicle() && _vehicleMenu)
    {
        auto& kids = _vehicleMenu->getChildren();
        if (!kids.empty())
        {
            if (_vehicleAllowedOnThisMap)
                kids.at(0)->setOpacity(0xff);
            kids.at(0)->setVisible(true);
        }
        _vehicleMenu->setVisible(true);
    }
    if (_movieMode)
    {
        for (Node* n : std::initializer_list<Node*>{_microDexButton, _backpackButton, _actionButton, _vehicleMenu})
            if (n)
                n->setVisible(false);
    }
    if (!_autoStartupPositionHandled)
    {
        if (_player && _player->sprite())
            _player->sprite()->playAnimationAndForced("Idle", true);
    }
    else
    {
        _autoStartupPositionHandled = false;
    }
    // PORT: MemoryChecker (iOS memory profiler overlay, hidden) is not ported.

    if (gd->willLoadSavedData())
    {
        preDealloc();
        replaceWith(LoadingScreen::scene());
        return;
    }
    if (gd->willStartNewGame())
    {
        preDealloc();
        replaceWith(StoryTeller::scene());
        return;
    }
    if (gd->willGoToTitleScreen())
    {
        gd->setWillGoToTitleScreen(false);
        preDealloc();
        replaceWith(GameTitle::scene());
        return;
    }
    // [joystick setIsActive:NO], joystickbase off screen: the touch stick is replaced by mm::Input.
    Input::shared().setTouchStick(false, 0);
    // PORT: joystickbase off screen / scale 0.01 skipped: the VirtualJoystick shows itself on touch.
    if (gd->shoppingTutorialStage() > 0)
    {
        killShoppingArrow();
        if (gd->shoppingTutorialStage() == 0x10 || gd->shoppingTutorialStage() == 0x22)
            closeMessageBox();
        if (gd->shoppingTutorialStage() == 0x22 && _currencyView)
            _currencyView->setVisible(false);
    }
    removeChildByTag(0x5dc, true);
    if (_blackOverlay)
    {
        _blackOverlay->removeFromParentAndCleanup(true);
        _blackOverlay = nullptr;  // the original leaves the pointer dangling
    }
    if (!_enteredOnce)
    {
        if (lowercase(_mapName) == "world_mineralia_1" && gd->boolForSwitch("BeatDiggers") &&
            !gd->boolForSwitch("RescuedJade"))
        {
            _blackOverlay = Sprite::create("BlackScreen.png");
            _blackOverlay->setAnchorPoint(Vec2::ZERO);
            _blackOverlay->setPosition(Vec2(0.0f, 0.0f));
            addChild(_blackOverlay, 1000);
        }
    }
    _enteredOnce = true;
    createIcons();
    gd->reportMemoryUsage();
    // PORT: TestFlight "Memory Report" checkpoint dropped.
}

// PORT: -[Game onExit]  @ 0x00071624
void Game::onExit()
{
    ax::Layer::onExit();
    auto* gd = GameData::sharedData();
    if (lowercase(at(gd->playerData(), "CurrentPet").asString()) == "b002")
        gd->playerData()["CurrentPet"] = Value("");
}

// PORT: -[Game checkAutoBGM]  @ 0x00072550
void Game::checkAutoBGM()
{
    auto* gd          = GameData::sharedData();
    const auto& props = asMap(at(gd->mapPropertyData(), _mapName));
    const Value& auto_ = at(props, "AutoBGM");
    if (auto_.isNull())
    {
        Audio::shared().stopBackgroundMusic();
        return;
    }
    std::string bgm = auto_.asString();
    if (bgm.empty())
    {
        Audio::shared().stopBackgroundMusic();
        gd->setTempBGMBeingPlayed("");
        return;
    }
    if (lowercase(_mapName) == "route_5" && gd->boolForSwitch("MalkBurgle") && !gd->boolForSwitch("BeatVaithe"))
        bgm = "EarthquakeLoop.wav";
    if (gd->tempBGMBeingPlayed() != bgm)
    {
        Audio::shared().playBackgroundMusic(bgm, true);
        Audio::shared().resumeBackgroundMusic();
        gd->setTempBGMBeingPlayed(bgm);
    }
}

// PORT: -[Game checkForCPAd]  @ 0x000727fc
void Game::checkForCPAd()
{
    // CP ads (Chartboost-style cross promotion) are not part of the port: no-op.
}

// PORT: -[Game loadRectCollisions]
void Game::loadRectCollisions()
{
    // RECTCOLLISIONS are loaded together with the rest in Collisions::build().
}

// PORT: -[Game hideMeta]  @ 0x00077254
void Game::hideMeta()
{
    if (auto* l = _map->map()->getLayer("META_COLLISIONS"))
        l->setVisible(false);
    if (auto* l = _map->map()->getLayer("META_BOXTRACKS"))
        l->setVisible(false);
}

// PORT: -[Game createCollisions]  @ 0x000772dc
void Game::createCollisions()
{
    // Tile collisions, box tracks and transfers (see world/Collisions.cpp for the table).
    _collisions.build(_map->map());
}

// PORT: -[Game removeFromParent:]  @ 0x0008a294
void Game::removeFromParent(ax::Object* parent0)
{
    if (auto* n = dynamic_cast<ax::Node*>(parent0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game registerWithTouchDispatcher]  @ 0x0008b490
void Game::registerWithTouchDispatcher()
{
    // Original: addStandardDelegate:self priority:0, i.e. raw touches go to
    // ccTouchesBegan/Moved/Ended:withEvent:. The translated handlers take (Object*, ValueVector), so the
    // first touch is passed as the object and the event vector is empty.
    auto* l            = EventListenerTouchAllAtOnce::create();
    l->onTouchesBegan  = [this](const std::vector<Touch*>& t, ax::Event*) {
        if (!t.empty())
            ccTouchesBeganWithEvent(t[0], ValueVector());
    };
    l->onTouchesMoved  = [this](const std::vector<Touch*>& t, ax::Event*) {
        if (!t.empty())
            ccTouchesMovedWithEvent(t[0], ValueVector());
    };
    l->onTouchesEnded  = [this](const std::vector<Touch*>& t, ax::Event*) {
        if (!t.empty())
            ccTouchesEndedWithEvent(t[0], ValueVector());
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(l, this);
}

// PORT: -[Game badgeExplosionSound]  @ 0x0008be94
void Game::badgeExplosionSound()
{
    Audio::shared().playEffect("Explosion1.wav");
    auto* gd = GameData::sharedData();
    if (!gd->ultraLowQualityMode())
    {
        auto* hit = Sprite::createWithSpriteFrameName("HitEffect1.png");
        _interactiveLayer->addChild(hit, 10000);
        auto* anim = Animation::createWithSpriteFrames(gd->getHitAnimationFrames(), 0.04f);
        anim->setRestoreOriginalFrame(false);
        hit->runAction(Sequence::create(Animate::create(anim),
                                        CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
        hit->setScale(2.0f);
        hit->setPosition(_badgeExplosionPosition);
    }
    else
    {
        doFlash(Color3B(0xff, 0xff, 0xff));
    }
    Audio::shared().playEffect("Damage.wav");
}

ax::Rect Game::playerCollisionRect(const Vec2& pos) const
{
    // Visible character ~53x60 pt drawn ~2.5 pt below the node centre: feet ~32 pt below.
    return Rect(pos.x - kFeetWidth * 0.5f, pos.y - 32.0f, kFeetWidth, kFeetHeight);
}

void Game::toggleDebugOverlay()
{
    if (_debugOverlay)
    {
        _debugOverlay->removeFromParent();
        _debugOverlay = nullptr;
        return;
    }
    _debugOverlay = DrawNode::create();
    _map->map()->addChild(_debugOverlay, 1000);
    drawDebugOverlay();
}

void Game::drawDebugOverlay()
{
    _debugOverlay->clear();
    auto box = [&](const Rect& r, const Color4F& c) {
        _debugOverlay->drawRect(r.origin, Vec2(r.getMaxX(), r.getMaxY()), c);
    };
    for (const auto& r : _collisions.tileRects())
        box(r, Color4F::RED);
    for (const auto& r : _collisions.rectCollisions())
        box(r, Color4F::ORANGE);
    for (const auto& r : _collisions.boxTrackRects())
        box(r, Color4F::MAGENTA);
    for (const auto& t : _collisions.transfers())
        box(t.rect, Color4F::BLUE);
    if (_player)
        box(playerCollisionRect(_player->getPosition()), Color4F::GREEN);
}

// PORT: -[Game killNode:]  @ 0x0008fb98
void Game::killNode(ax::Object* node0)
{
    if (auto* n = dynamic_cast<ax::Node*>(node0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game createEvents]  @ 0x00092c9c
void Game::createEvents()
{
    auto* gd = GameData::sharedData();
    // On "pixarahi", before ReVaithe, the Vaithe/chip-fragment events only appear
    // 49% of the time (arc4random_uniform(100) < 51 hides them).
    bool hideVaithe = lowercase(_mapName) == "pixarahi" && !gd->boolForSwitch("ReVaithe") && randomUniform(100) < 51;
    _events.clear();
    auto* group = _map->map()->getObjectGroup("EVENTS");
    if (group)
    {
        for (const auto& obj : group->getObjects())
        {
            const auto& data = obj.asValueMap();
            if (!canCreateEventWithData(data))
                continue;
            if (hideVaithe)
            {
                std::string a = lowercase(at(data, "_actions").asString());
                if (a == "blockrevaithe" || a == "vaithe" || a == "whitevaithe" || a == "chipfragment1" ||
                    a == "chipfragment2" || a == "chipfragment3" || a == "chipfragment4")
                    continue;
            }
            auto* ev = mm::create<Event>([&](Event* e) { return e->initWithInfo(data); });
            if (!ev)
                continue;
            _eventNodes.pushBack(ev);
            int z = data.count("_z") ? at(data, "_z").asInt() : 5;
            _interactiveLayer->addChild(ev, z);
            ev->refreshQuestSignal();
        }
    }
    schedule([this](float) { checkForEventZPosition(); }, 0.1f, "checkForEventZPosition");
}

// PORT: -[Game canCreateEventWithData:]  @ 0x00093080
bool Game::canCreateEventWithData(const ax::ValueMap& data0)
{
    auto* gd           = GameData::sharedData();
    std::string action = lowercase(at(data0, "_actions").asString());
    bool ok            = true;
    for (const auto& killed : asList(at(gd->playerData(), "KilledEvents")))
        if (killed.asString() == action)
            ok = false;
    auto switchIsNo = [&](const char* name) { return lowercase(at(gd->switches(), name).asString()) == "no"; };
    if (action == "autobot")
        ok = switchIsNo("IntroWithBot");
    if (action == "auto1")
        ok = switchIsNo("IntroWithMalk");
    if (action == "malk")
        ok = switchIsNo("IntroWithMalk");
    if (action == "bot")
        ok = switchIsNo("IntroWithMalk");
    if (data0.count("_switches") && data0.count("_switchValues"))
    {
        auto names  = split(at(data0, "_switches").asString(), ",");
        auto values = split(at(data0, "_switchValues").asString(), ",");
        for (size_t i = 0; i < names.size(); ++i)
            if (lowercase(at(gd->switches(), names[i]).asString()) != lowercase(i < values.size() ? values[i] : ""))
                return false;
    }
    return ok;
}

// PORT: -[Game createIcons]  @ 0x00096cc8
void Game::createIcons()
{
    auto* group = _map->map()->getObjectGroup("ICONS");
    if (!group)
        return;
    // Remove the icons of a previous call (tag 0x23a3).
    for (int i = 0; i < 52; ++i)
    {
        auto* old = _map->map()->getChildByTag(0x23a3);
        if (!old)
            break;
        old->removeFromParentAndCleanup(true);
    }
    auto* gd = GameData::sharedData();
    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        auto sw       = [&](const char* key) -> const Value& { return at(o, key); };
        if (!sw("_switchOFF").isNull() && gd->boolForSwitch(sw("_switchOFF").asString()))
            continue;
        if (!sw("_switchON").isNull() && !gd->boolForSwitch(sw("_switchON").asString()))
            continue;
        if (sw("_file").isNull())
            continue;
        auto* icon = Sprite::create(sw("_file").asString());
        if (!icon)
            continue;
        // Original: (int)(x * 0.5) + 16 on the raw TMX pixels (x2 again on iPad). Axmol already
        // delivers the object coordinates in points, bottom-left origin (see Event::loadPosition).
        icon->setPosition(Vec2(static_cast<float>(static_cast<int>(sw("x").asFloat())) + 16.0f,
                               static_cast<float>(static_cast<int>(sw("y").asFloat())) + 16.0f));
        _map->map()->addChild(icon, 1000);
        icon->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(0.6f, Vec2(0.0f, 7.0f)), MoveBy::create(0.6f, Vec2(0.0f, -7.0f)), nullptr)));
        icon->setTag(0x23a3);
    }
}

// PORT: -[Game killSprite:]  @ 0x00097aac
void Game::killSprite(ax::Object* sprite0)
{
    if (auto* n = dynamic_cast<ax::Node*>(sprite0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game removeSpriteFromParent:]  @ 0x0009e31c
void Game::removeSpriteFromParent(ax::Object* parent0)
{
    if (auto* n = dynamic_cast<ax::Node*>(parent0))
        n->removeFromParentAndCleanup(true);
}

// PORT: -[Game isPointInsideScreen:]  @ 0x0009ef18
bool Game::isPointInsideScreen(const ax::Vec2& screen0)
{
    // Is the map point within the window, with a margin of 30 (iPhone) / 60 (iPad) pt below/left
    // and 60 / 120 pt above/right?
    const Vec2 m   = _map ? _map->getPosition() : Vec2::ZERO;
    const float lo = _usingIPad ? -60.0f : -30.0f;
    const float hi = _usingIPad ? 120.0f : 60.0f;
    const Size ws  = winSize();
    const float x  = screen0.x + m.x;
    const float y  = screen0.y + m.y;
    return lo <= x && x <= ws.width + hi && lo <= y && y <= ws.height + hi;
}

// PORT: -[Game checkForPlayerBehindHUD]  @ 0x000a2930
void Game::checkForPlayerBehindHUD()
{
    const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    if (_tempPlayerBehindHUDPosition.x == pp.x && _tempPlayerBehindHUDPosition.y == pp.y)
        return;
    _tempPlayerBehindHUDPosition = pp;
    const Vec2 mp = _map ? _map->getPosition() : Vec2::ZERO;
    // 50x50 box around the player's position on screen.
    const Rect box(mp.x + pp.x - 25.0f, mp.y + pp.y - 25.0f, 50.0f, 50.0f);
    auto* gd = GameData::sharedData();
    if (_actionButton)
    {
        uint8_t op;
        if (box.intersectsRect(_actionButton->getBoundingBox()))
            op = 0x6e;
        else if (lowercase(_actionButtonState) == "run" && !gd->boolForSwitch("CanLeaveResearch"))
            op = 0x78;
        else
            op = 0xff;
        _actionButton->setOpacity(op);
    }
    if (_backpackButton)
    {
        uint8_t op;
        if (box.intersectsRect(_backpackButton->getBoundingBox()))
            op = 0x6e;
        else
            op = switchIs("HaveBackpack", "YES") ? 0xff : 0x78;
        _backpackButton->setOpacity(op);
    }
    if (_microDexButton)
    {
        uint8_t op;
        if (box.intersectsRect(_microDexButton->getBoundingBox()))
            op = 0x6e;
        else
            op = switchIs("HaveMLinker", "YES") ? 0xff : 0x78;
        _microDexButton->setOpacity(op);
    }
    if (_newQuestButton)
        _newQuestButton->setOpacity(box.intersectsRect(_newQuestButton->getBoundingBox()) ? 0x6e : 0xff);
}

// PORT: -[Game teleportInterface]  @ 0x000a3030
void Game::teleportInterface()
{
    // Debug teleport menu (the original's debug buttons; the selection is handled by buttonPressed:).
    if (_movieMode)
        return;
    _teleportInterfaceOpen = true;
    if (_teleportButton)
        _teleportButton->setEnabled(false);
    // Original: CCMenuItemFont, font "Arial", size 17 (iOS system font, see Dialog::loadLines).
    auto makeItem = [this](const char* text, int tag) {
        auto* label = Label::createWithSystemFont(text, "Arial", 17.0f);
        auto* item  = MenuItemLabel::create(label, [this](ax::Object* sender) { buttonPressed(sender); });
        item->setTag(tag);
        return item;
    };
    // The original also creates "Root" (tag 0x18) and "Ending" (tag 0x19) but never adds them to a menu.
    Vector<MenuItem*> left;
    left.pushBack(makeItem("Navia", 1));
    left.pushBack(makeItem("Magma", 2));
    left.pushBack(makeItem("Thundara", 3));
    left.pushBack(makeItem("Aera", 4));
    left.pushBack(makeItem("Militia", 5));
    left.pushBack(makeItem("Mineralia", 6));
    left.pushBack(makeItem("Encounter", 7));
    left.pushBack(makeItem("Minisite: Research", 9));
    left.pushBack(makeItem("Route 3", 10));
    left.pushBack(makeItem("Route 5", 0xb));
    left.pushBack(makeItem("Clone World", 0xc));
    left.pushBack(makeItem("Hallway", 0xd));
    Vector<MenuItem*> right;
    right.pushBack(makeItem("Safari Navia", 0xe));
    right.pushBack(makeItem("Safari Magma", 0xf));
    right.pushBack(makeItem("Safari Aera", 0x10));
    right.pushBack(makeItem("Safari Mineralia", 0x11));
    right.pushBack(makeItem("Clone World", 0x12));
    right.pushBack(makeItem("WTF", 0x13));
    right.pushBack(makeItem("Temp", 0x14));
    right.pushBack(makeItem("Route 6_1", 0x15));
    right.pushBack(makeItem("Battle", 0x16));
    right.pushBack(makeItem("Growtown", 0x17));
    auto* menu1 = Menu::createWithArray(left);
    menu1->alignItemsVertically();
    menu1->setPosition(Vec2(120.0f, 160.0f));
    auto* menu2 = Menu::createWithArray(right);
    menu2->alignItemsVertically();
    menu2->setPosition(Vec2(360.0f, 160.0f));
    addChild(menu1, 0x7d1);
    addChild(menu2, 0x7d1);
    auto* shade = Sprite::create("BlackScreen.png");
    shade->setPosition(Vec2(240.0f, 160.0f));
    addChild(shade, 2000);
    shade->setOpacity(0);
    shade->runAction(FadeIn::create(0.1f));
    shade->setTag(0xaf173);
    menu1->setTag(0xaf173);
    menu2->setTag(0xaf173);
    for (Node* n : std::initializer_list<Node*>{_teleportButton, _actionButton, _vehicleMenu, _newQuestButton,
                                                _currencyView, _eagleMap, _keyItems, _backpackButton, _microDexButton})
        if (n)
            n->setVisible(false);
}

// PORT: -[Game cleanCache]  @ 0x000a5af8
void Game::cleanCache()
{
    // Empty in the original.
}

// PORT: -[Game hideInterface]  @ 0x000a5b3c
void Game::hideInterface()
{
    for (Node* n : std::initializer_list<Node*>{_vehicleMenu, _actionButton, _keyItems, _backpackButton,
                                                _microDexButton, _questButtonMenu})
        if (n)
            n->setVisible(false);
    if (_teleportMenu)
        _teleportMenu->setVisible(false);
    if (auto* questMenu = getChildByTag(0x77f))
        questMenu->setVisible(false);
    hideStaminaBar();
    if (_newQuestButton)
        _newQuestButton->setVisible(false);
    if (_eagleMap)
        _eagleMap->setVisible(false);
    if (!_forcingCurrencyView && _currencyView)
        _currencyView->setVisible(false);
}

// PORT: -[Game showInterface]  @ 0x000a5c74
void Game::showInterface()
{
    for (Node* n : std::initializer_list<Node*>{_vehicleMenu, _actionButton, _keyItems, _backpackButton,
                                                _microDexButton})
        if (n)
            n->setVisible(true);
    // Quirk kept: the quest button menu is hidden, not shown.
    if (_questButtonMenu)
        _questButtonMenu->setVisible(false);
    if (_teleportMenu)
        _teleportMenu->setVisible(true);
    if (auto* questMenu = getChildByTag(0x77f))
        questMenu->setVisible(true);
    if (_eagleMap)
        _eagleMap->setVisible(true);
    if (_currencyView)
        _currencyView->setVisible(true);
    if (_newQuestButton)
        _newQuestButton->setVisible(true);
}

// PORT: -[Game fadeOut]  @ 0x000a5d88
void Game::fadeOut()
{
    unschedule("fadeOut");
    auto* black = Sprite::create("BlackPixel.png");
    const Size ws = winSize();
    black->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    black->setScaleX(1136.0f);
    black->setScaleY(640.0f);
    black->setOpacity(0);
    addChild(black, 999999999, 0x5dc);
    black->runAction(FadeIn::create(1.0f));
}

// PORT: -[Game fadeIn]  @ 0x000a5f18
void Game::fadeIn()
{
    unschedule("fadeIn");
    if (auto* black = getChildByTag(0x5dc))
        black->runAction(Sequence::create(FadeOut::create(1.0f),
                                          CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
}

// PORT: -[Game amountForCategory:]  @ 0x000a76b4
int Game::amountForCategory(int category0)
{
    static const char* const kCategories[4] = {"Key", "Consumable", "Chip", "Loot"};
    if (category0 < 0 || category0 > 3)
        return 0;  // the original's objectAtIndex: would throw
    int total = 0;
    for (const auto& kv : GameData::sharedData()->itemsData())
    {
        const auto& item = asMap(kv.second);
        if (at(item, "Category").asString() == kCategories[category0])
            total += at(item, "Amount").asInt();
    }
    return total;
}

// PORT: -[Game cocos2DScreenShot]  @ 0x000a7aa0
ax::Object* Game::cocos2DScreenShot()
{
    // Original: [AWScreenshot takeAsTexture]. No synchronous screen capture helper exists in the port yet.
    TODO_PORT();
    return nullptr;
}

// PORT: -[Game killBlackScreen]  @ 0x000a8b6c
void Game::killBlackScreen()
{
    if (!_blackScreen)
        return;
    _blackScreen->removeFromParentAndCleanup(true);
    _blackScreen = nullptr;
}

// PORT: -[Game goToInitialMicromonSelection]  @ 0x000aa15c
void Game::goToInitialMicromonSelection()
{
    unschedule("goToInitialMicromonSelection");
    Audio::shared().playEffect("UI Open Menu.wav");
    hideInterface();
    saveMapData();
    auto* gd = GameData::sharedData();
    gd->setTempScreenshot(nullptr);
    // PORT: [director drawScene] + [gd setTempScreenshot:[AWScreenshot takeAsTexture]] not done: no
    // synchronous screen capture helper exists in the port yet (tempScreenshot stays nil).
    TODO_PORT();
    if (auto* scene = InitialMicromonSelection::scene())
        Director::getInstance()->pushScene(scene);
}

// PORT: -[Game applicationEnteredForeground]  @ 0x000aef84
void Game::applicationEnteredForeground()
{
    if (!_preDealloced)
    {
        for (auto* g : _grasses)
        {
            g->resetSkew();
            g->fix();
        }
    }
}

// PORT: -[Game preDealloc]  @ 0x000af714
void Game::preDealloc()
{
    if (_preDealloced)
        return;
    if (_staminaBar)
        _staminaBar->setVisible(false);
    for (const char* key : {"updateBubblexes", "spawnSeagull", "updateDarknessDisplay", "checkJoystick",
                            "checkPlayerCollisionWithGrass", "updateTimerForGrasses", "checkForPlayerBehindHUD",
                            "recoverStamina", "followStaminaBar", "checkForPressedActionButton", "playRunningSound",
                            "updatePetZOrder"})
        unschedule(key);
    pause();
    // [joystickbase.joystick release]: the touch stick is a plain child here (removed below).
    removeAllChildrenWithCleanup(true);
    if (_fallingRocks)
    {
        _fallingRocks->pause();
        _fallingRocks->removeFromParentAndCleanup(true);
        _fallingRocks = nullptr;
    }
    if (_pet)
        setPet(nullptr);
    _lastPushDirection.clear();
    _lastJoystickDirection.clear();
    _player = nullptr;
    // The children above are gone; drop the raw pointers so nothing (e.g. the keyboard handler)
    // touches them before the scene is replaced (the original leaves them dangling).
    _map              = nullptr;
    _interactiveLayer = nullptr;
    _dialogManager    = nullptr;
    _actionButton     = nullptr;
    _debugOverlay     = nullptr;
    _crackCheckpoints.clear();
    _floorCracks.clear();
    _grassBlocks.clear();
    _grassGroups.clear();
    _lastVisibles.clear();
    _lastInvisibles.clear();
    _spawnPoints.clear();
    _waterGlows.clear();
    _queuedPetSteps.clear();
    _stairs.clear();
    _entradas.clear();
    _encounterPatches.clear();
    _grassesBatchBottom = nullptr;
    _grassesBatchTop    = nullptr;
    _patchRecoveries.clear();
    _particles.clear();
    _footprintAreas.clear();
    _foams.clear();
    _encounterLeaves.clear();
    _rectCollisions.clear();
    _regionRects.clear();
    _tileCollisions.clear();
    _boxTrackCollisions.clear();
    _transferCollisions.clear();
    _grasses.clear();
    _events.clear();
    _eventNodes.clear();
    _agujas.clear();
    _agujaCollisions.clear();
    _encounterLeavesBlocks.clear();
    _hypnoData.clear();
    _bubblexes.clear();
    _pointsForFrenzy.clear();
    _queuedGrassRecoveries.clear();
    SpriteFrameCache::getInstance()->removeSpriteFramesFromFile("Hypno.plist");
    _preDealloced = true;
    // PORT: [CCTextureCache stopDisposalPoolNamed:@"game"] (custom pool) and glColor4f(1,1,1,1) dropped.
}

// PORT: +[Game scene]
ax::Scene* Game::scene()
{
    auto* scene = Scene::create();
    if (auto* layer = mm::create<Game>())
        scene->addChild(layer);
    return scene;
}

}  // namespace mm
