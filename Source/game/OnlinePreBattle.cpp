#include "game/OnlinePreBattle.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GKNexus.h"
#include "game/OnlineBattleManager.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// A label for an alias or a team name: the game's font, or the system font for text it can't draw.
Label* aliasLabel(const std::string& text, bool normalText)
{
    if (normalText)
        return Label::createWithBMFont("KarnivoreBlack22.fnt", text);
    // PORT: the original uses the system font HiraKakuProN-W3 (11 pt) for text outside the game's own character
    // set; only the game's KKK.ttf is available.
    return Label::createWithTTF(text, "KKK.ttf", 11.0f);
}
}  // namespace

// PORT: -[OnlinePreBattle initWithType:]  @ 0x000dd7b8
bool OnlinePreBattle::initWithType(int type0)
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"onlineprebattle"]: Axmol has no disposal pools.
    _timer             = 10;
    _receivedEnemyData = false;
    auto* gd           = GameData::sharedData();
    _usingIPad         = gd->ipad();
    OnlineBattleManager::sharedManager()->reset();
    gd->setGameState(4);
    GKNexus::sharedNexus()->getVictoriesForLocalPlayer();
    GKNexus::sharedNexus()->getBattlesForLocalPlayer();
    gd->analyzeParty(asList(at(gd->playerData(), "PlayerMobimon")));
    loadBackground();
    loadBackgroundIcons();
    loadStatus();
    loadAliases();
    OnlineBattleManager::sharedManager()->setLocalPlayerData(gd->playerData());
    loadBars();
    schedule([this](float) { waitForPlayers(); }, 0.5f, "waitForPlayers");
    schedule([this](float) { checkForBattlePoints(); }, 0.5f, "checkForBattlePoints");
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    return true;
}

// PORT: -[OnlinePreBattle dealloc]  @ 0x000e1c80
OnlinePreBattle::~OnlinePreBattle()
{
    // [CCTextureCache stopDisposalPoolNamed:@"onlineprebattle"]: Axmol has no disposal pools.
    // GameKit does not keep a dangling delegate in the port.
    if (auto* match = GKNexus::sharedNexus()->currentMatch())
    {
        if (match->delegate() == this)
            match->setDelegate(nullptr);
    }
}

// PORT: -[OnlinePreBattle spawnDot]  @ 0x000dda60
void OnlinePreBattle::spawnDot()
{
    // A dot that runs along the top bar to the right edge.
    const bool ipad = GameData::sharedData()->ipad();
    auto* dot       = Sprite::create("ProfileCreationDot.png");
    dot->setPosition(Vec2(ipad ? 324.0f : 162.0f, winSize().height - (ipad ? 46.0f : 23.0f)));
    addChild(dot, 1000);
    const float endX = winSize().width + (ipad ? 20.0f : 10.0f);
    dot->runAction(Sequence::create(MoveTo::create(0.4f, Vec2(endX, dot->getPosition().y)),
                                    CallFuncN::create([this](Node* node) { killNode(node); }), nullptr));
    dot->setScale(1.3f);
}

// PORT: -[OnlinePreBattle killNode:]  @ 0x000ddccc
void OnlinePreBattle::killNode(ax::Node* node0)
{
    node0->removeFromParentAndCleanup(true);
}

// PORT: -[OnlinePreBattle onEnter]  @ 0x000ddce0
void OnlinePreBattle::onEnter()
{
    ax::Layer::onEnter();
}

// PORT: -[OnlinePreBattle loadBackgroundIcons]  @ 0x000ddd0c
void OnlinePreBattle::loadBackgroundIcons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    // A huge tiled copy of the texture that scrolls diagonally behind the screen.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[OnlinePreBattle repositionScrollingTexture]  @ 0x000ddf04
void OnlinePreBattle::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[OnlinePreBattle loadBackground]  @ 0x000ddfe0
void OnlinePreBattle::loadBackground()
{
    const Vec2 centre(winSize().width * 0.5f, winSize().height * 0.5f);
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setPosition(centre);
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.3f);

    // The spinning wheel that shows the screen is waiting; it goes away once the opponent answered.
    _preRotator = Sprite::create("OnlinePreBattleRotator.png");
    _preRotator->setPosition(centre);
    addChild(_preRotator, 1000);
    _preRotator->runAction(RepeatForever::create(RotateBy::create(0.5f, 360.0f)));
}

// PORT: -[OnlinePreBattle loadStatus]  @ 0x000de21c
void OnlinePreBattle::loadStatus()
{
    _statusBox = Sprite::create("MatchMakerStatusBox.png");
    _statusBox->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_statusBox, 2000);
    _statusBox->setOpacity(170);
    _statusLabel       = Label::createWithBMFont("KarnivoreBlack22.fnt", "Waiting for players...");
    const Size boxSize = _statusBox->getContentSize();
    _statusLabel->setPosition(Vec2(boxSize.width * 0.5f, boxSize.height * 0.5f));
    _statusBox->addChild(_statusLabel, 0);
}

// PORT: -[OnlinePreBattle loadAliases]  @ 0x000de410
void OnlinePreBattle::loadAliases()
{
    auto* gd                = GameData::sharedData();
    const std::string alias = GKNexus::sharedNexus()->getLocalPlayer()->alias();
    const float margin      = _usingIPad ? 20.0f : 10.0f;

    // The local player's alias at the top left, the opponent's at the top right.
    Label* mine;
    if (!gd->isNormalText(alias))
    {
        // PORT: the original uses the system font HiraKakuProN-W3 (11 pt); only the game's KKK.ttf is available.
        _playerAliasJapanese = Label::createWithTTF(alias, "KKK.ttf", 11.0f);
        mine                 = _playerAliasJapanese;
    }
    else
    {
        _playerAlias = Label::createWithBMFont("KarnivoreRegular42WhiteOutline.fnt", alias);
        mine         = _playerAlias;
    }
    mine->setAnchorPoint(Vec2(0.0f, 1.0f));
    mine->setPosition(Vec2(margin, winSize().height - margin));
    addChild(mine, 5);

    _enemyAlias = Label::createWithBMFont("KarnivoreRegular42WhiteOutline.fnt", "Connecting...");
    // PORT: system font HiraKakuProN-W3 in the original, see above.
    _enemyAliasJapanese = Label::createWithTTF("Connecting...", "KKK.ttf", 11.0f);
    _enemyAliasJapanese->setVisible(false);
    _enemyAlias->setAnchorPoint(Vec2(1.0f, 1.0f));
    _enemyAliasJapanese->setAnchorPoint(Vec2(1.0f, 1.0f));
    _enemyAlias->setPosition(Vec2(winSize().width - margin, winSize().height - margin));
    _enemyAliasJapanese->setPosition(Vec2(winSize().width - margin, winSize().height - margin));
    addChild(_enemyAlias, 5);
    addChild(_enemyAliasJapanese, 5);

    OnlineBattleManager::sharedManager()->setMyAlias(alias);
    GKNexus::sharedNexus()->getBattlePointsForLocalPlayer();
}

// PORT: -[OnlinePreBattle loadPoints]  @ 0x000de97c
void OnlinePreBattle::loadPoints()
{
    _playerPoints = Label::createWithBMFont("KarnivoreRegular42WhiteOutline.fnt", "0 BP");
    _enemyPoints  = Label::createWithBMFont("KarnivoreRegular42WhiteOutline.fnt", "0 BP");
    _playerPoints->setAnchorPoint(Vec2(0.0f, 1.0f));
    _enemyPoints->setAnchorPoint(Vec2(1.0f, 1.0f));
    const float margin = _usingIPad ? 20.0f : 10.0f;
    const float top    = winSize().height - (_usingIPad ? 100.0f : 50.0f);
    _playerPoints->setPosition(Vec2(margin, top));
    _enemyPoints->setPosition(Vec2(winSize().width - margin, top));
    addChild(_playerPoints, 5);
    addChild(_enemyPoints, 5);
}

// PORT: -[OnlinePreBattle loadTimerBox]  @ 0x000debb4
void OnlinePreBattle::loadTimerBox()
{
    // The status box gives way to the countdown box.
    if (_statusBox)
    {
        _statusBox->removeFromParentAndCleanup(true);
        _statusBox = nullptr;
    }
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _timerBox         = Sprite::create("OnlinePreBattleTimerBox.png");
    _timerBox->setPosition(Vec2(winSize().width - 55.0f * scale, 130.0f * scale));
    addChild(_timerBox, 0);

    _timerLabel        = Label::createWithTTF(nsformat("%d", _timer), "KKK.ttf", 30.0f);
    const Size boxSize = _timerBox->getContentSize();
    _timerLabel->setTextColor(Color4B::WHITE);
    _timerLabel->setPosition(Vec2(boxSize.width * 0.5f, boxSize.height * 0.5f));
    _timerBox->addChild(_timerLabel, 0);
    _timerBox->setScaleY(0.01f);
    _timerBox->runAction(ScaleTo::create(0.25f, 1.0f, 1.0f));
}

// PORT: -[OnlinePreBattle loadLocalParty]  @ 0x000dee50
void OnlinePreBattle::loadLocalParty()
{
    auto* gd                = GameData::sharedData();
    const ValueVector& team = asList(at(OnlineBattleManager::sharedManager()->localPlayerData(), "PlayerMobimon"));
    const double scale      = _usingIPad ? 2.0 : 1.0;
    for (size_t i = 0; i < team.size(); ++i)
    {
        const ValueMap& micromon = asMap(team[i]);
        const std::string name   = objc::str(at(micromon, "Name"));
        const int level          = objc::intValue(at(asMap(at(micromon, "Stats")), "LEVEL"));

        // The bar along the bottom left that names the team. The original makes one for every Micromon and
        // stacks them.
        auto* bar = Sprite::create("OnlinePreBattleLocalBar.png");
        bar->setAnchorPoint(Vec2::ZERO);
        bar->setPosition(Vec2(0.0f, _usingIPad ? 160.0f : 80.0f));
        addChild(bar, 1000000);
        const std::string alias = GKNexus::sharedNexus()->getLocalPlayer()->alias();
        const bool normal       = gd->isNormalText(alias);
        auto* teamLabel         = aliasLabel(nsformat("%@'s team", alias), normal);
        teamLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
        teamLabel->setPosition(Vec2(110.0f * scale, 18.0f * scale));
        if (normal)
            teamLabel->setScale(0.65f);
        bar->addChild(teamLabel, 100);

        // The Micromon's slot, on the bottom edge.
        auto* base = Sprite::create("OnlineArenaPartyBase.png");
        base->setAnchorPoint(Vec2::ZERO);
        const double startX = _usingIPad ? 6.0 : 3.0;
        base->setPosition(
            Vec2(static_cast<float>(startX + static_cast<double>(i) * (base->getContentSize().width + scale * 4.5)),
                 5.0f * static_cast<float>(scale)));
        addChild(base, 1);

        auto* portrait = Sprite::create(nsformat("WheelPortrait_%@.png", name));
        portrait->setPosition(Vec2(base->getContentSize().width * 0.5f,
                                   base->getContentSize().height * 0.5f - (_usingIPad ? 16.0f : 8.0f)));
        portrait->setScale(0.55f);
        base->addChild(portrait, 1);

        auto* levelLabel = Label::createWithBMFont("KarnivoreRegular9White.fnt", nsformat("lvl. %d", level));
        levelLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
        levelLabel->setPosition(Vec2(base->getContentSize().width - (_usingIPad ? 24.0f : 12.0f),
                                     base->getContentSize().height - (_usingIPad ? 40.0f : 20.0f)));
        base->addChild(levelLabel, 0);
    }
}

// PORT: -[OnlinePreBattle loadBars]  @ 0x000df4b0
void OnlinePreBattle::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
    _bars->hideBotBar();
    _bars->hideCloseButton();

    auto* tag = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[OnlinePreBattle loadVersus]  @ 0x000df650
void OnlinePreBattle::loadVersus()
{
    const Vec2 position(winSize().width * 0.5f, winSize().height * 0.5f - (_usingIPad ? 50.0f : 25.0f));
    _versus = Sprite::create("OnlinePreBattleVersus.png");
    _versus->setPosition(position);
    addChild(_versus, 10000);

    auto* rotator = Sprite::create("OnlinePreBattleRotator.png");
    rotator->setPosition(position);
    addChild(rotator, 9999);
    rotator->runAction(RepeatForever::create(RotateBy::create(0.5f, 360.0f)));
}

// PORT: -[OnlinePreBattle loadCharacters]  @ 0x000df8c8
void OnlinePreBattle::loadCharacters()
{
    auto* gd           = GameData::sharedData();
    auto* manager      = OnlineBattleManager::sharedManager();
    const float scale  = _usingIPad ? 2.0f : 1.0f;
    const Size screen  = winSize();
    const float startY = screen.height * 0.5f - 40.0f * scale - screen.height;

    // The two platforms start below the screen and rise into it.
    auto* localPlatform = Sprite::create("OnlinePreBattlePlatform.png");
    auto* enemyPlatform = Sprite::create("OnlinePreBattlePlatform.png");
    localPlatform->setPosition(Vec2(screen.width * 0.5f - 90.0f * scale, startY));
    enemyPlatform->setPosition(Vec2(screen.width * 0.5f + 90.0f * scale, startY));
    addChild(localPlatform, 10000);
    addChild(enemyPlatform, 10000);

    const ValueMap& avatars = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));

    auto* localCharacter = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
        return o->initWithFileAndHorizontalMirrorAndDirection(
            objc::str(at(asMap(at(avatars, objc::str(at(gd->playerData(), "CurrentAvatar")))), "File")), true, "Down");
    });
    localCharacter->setPosition(Vec2(localPlatform->getContentSize().width * 0.5f, 60.0f * scale));
    localPlatform->addChild(localCharacter, 1);

    const std::string enemyAvatar = objc::str(at(manager->enemyPlayerData(), "CurrentAvatar"));
    auto* enemyCharacter          = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
        return o->initWithFileAndHorizontalMirrorAndDirection(objc::str(at(asMap(at(avatars, enemyAvatar)), "File")),
                                                                       true, "Down");
    });
    enemyCharacter->setPosition(Vec2(enemyPlatform->getContentSize().width * 0.5f, 60.0f * scale));
    enemyPlatform->addChild(enemyCharacter, 1);
    manager->setEnemyAvatarFile(objc::str(at(asMap(at(avatars, enemyAvatar)), "File")));

    // The battle points of each player, on a tag at the foot of the platform.
    auto* localTag = Sprite::create("OnlinePreBattleBP.png");
    localTag->setPosition(Vec2(localPlatform->getContentSize().width * 0.5f, 92.0f * scale));
    localPlatform->addChild(localTag, 1000);
    auto* enemyTag = Sprite::create("OnlinePreBattleBP.png");
    enemyTag->setPosition(Vec2(enemyPlatform->getContentSize().width * 0.5f, 92.0f * scale));
    enemyPlatform->addChild(enemyTag, 1000);

    _localBPLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d BP", manager->myBattlePoints()));
    _localBPLabel->setPosition(Vec2(localTag->getContentSize().width * 0.5f, localTag->getContentSize().height * 0.5f));
    localTag->addChild(_localBPLabel, 100);
    _enemyBPLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d BP", manager->enemyBattlePoints()));
    _enemyBPLabel->setPosition(Vec2(enemyTag->getContentSize().width * 0.5f, enemyTag->getContentSize().height * 0.5f));
    enemyTag->addChild(_enemyBPLabel, 100);
    _enemyBPLabel->setScale(0.65f);
    _localBPLabel->setScale(0.65f);

    localPlatform->runAction(
        Sequence::create(DelayTime::create(0.1f), MoveBy::create(1.2f, Vec2(0.0f, winSize().height)), nullptr));
    enemyPlatform->runAction(
        Sequence::create(DelayTime::create(0.1f), MoveBy::create(1.2f, Vec2(0.0f, winSize().height)), nullptr));
}

// PORT: -[OnlinePreBattle loadEnemyParty]  @ 0x000e0318
void OnlinePreBattle::loadEnemyParty()
{
    auto* gd                = GameData::sharedData();
    auto* manager           = OnlineBattleManager::sharedManager();
    const ValueVector& team = asList(at(manager->enemyPlayerData(), "PlayerMobimon"));
    const double scale      = _usingIPad ? 2.0 : 1.0;
    for (size_t i = 0; i < team.size(); ++i)
    {
        const ValueMap& micromon = asMap(team[i]);
        const std::string name   = objc::str(at(micromon, "Name"));
        const int level          = objc::intValue(at(asMap(at(micromon, "Stats")), "LEVEL"));

        // The bar at the top right that names the team. Like the local one, it is made for every Micromon.
        auto* bar = Sprite::create("OnlinePreBattleEnemyBar.png");
        bar->setAnchorPoint(Vec2(1.0f, 0.0f));
        bar->setPosition(Vec2(winSize().width, winSize().height - (_usingIPad ? 310.0f : 155.0f)));
        addChild(bar, 1000000);
        const std::string& alias = manager->enemyAlias();
        const bool normal        = gd->isNormalText(alias);
        auto* teamLabel          = aliasLabel(nsformat("%@'s team", alias), normal);
        teamLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
        teamLabel->setPosition(Vec2(bar->getContentSize().width - 10.0f * static_cast<float>(scale),
                                    static_cast<float>(scale * (normal ? 7.5 : 6.5))));
        if (normal)
            teamLabel->setScale(0.65f);
        bar->addChild(teamLabel, 100);

        // The Micromon's slot, along the right of the opponent's bar. The iPhone 5 screen is wider.
        auto* base = Sprite::create("OnlineArenaPartyBase.png");
        base->setAnchorPoint(Vec2::ZERO);
        int startX = _usingIPad ? 6 : 3;
        if (gd->iphone5())
            startX += 95;
        base->setPosition(Vec2(static_cast<float>(startX + static_cast<double>(i) * (base->getContentSize().width +
                                                                                     (_usingIPad ? 9.0 : 4.5))),
                               winSize().height - (_usingIPad ? 240.0f : 120.0f)));
        addChild(base, 1);

        auto* portrait = Sprite::create(nsformat("WheelPortrait_%@.png", name));
        portrait->setPosition(Vec2(base->getContentSize().width * 0.5f,
                                   base->getContentSize().height * 0.5f - (_usingIPad ? 16.0f : 8.0f)));
        portrait->setScale(0.55f);
        base->addChild(portrait, 1);

        auto* levelLabel = Label::createWithBMFont("KarnivoreRegular9White.fnt", nsformat("lvl. %d", level));
        levelLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
        levelLabel->setPosition(Vec2(base->getContentSize().width - (_usingIPad ? 24.0f : 12.0f),
                                     base->getContentSize().height - (_usingIPad ? 40.0f : 20.0f)));
        base->addChild(levelLabel, 0);
    }
}

// PORT: -[OnlinePreBattle timerTick]  @ 0x000e0a80
void OnlinePreBattle::timerTick()
{
    Audio::shared().playEffect("UI Back.wav");
    const int before = _timer;
    _timer           = before - 1;
    if (before < 1)
    {
        unschedule("timerTick");
        enterBattle();
        return;
    }
    _timerLabel->setString(nsformat("%d", _timer));
}

// PORT: -[OnlinePreBattle enterBattle]  @ 0x000e0b54
void OnlinePreBattle::enterBattle()
{
    auto* manager = OnlineBattleManager::sharedManager();
    manager->recoverPartyFor(0);
    manager->recoverPartyFor(1);
    manager->setIsLocalPlayerDisconnected(false);
    manager->setIsEnemyPlayerDisconnected(false);
    manager->setCameFromBackground(false);

    ValueMap& battle         = GameData::sharedData()->tempBattleInformation();
    battle["Shiny"]          = Value("NO");
    battle["Sleeping"]       = Value("NO");
    battle["Bumped"]         = Value("NO");
    battle["BattleType"]     = Value(2);
    battle["Background"]     = Value("BattleBackground_Multiplayer.png");
    battle["BGM"]            = Value("BattleBGM_Multiplayer.mp3");
    battle["TerrainElement"] = Value("Normal");

    if (auto* match = GKNexus::sharedNexus()->currentMatch())
        match->setDelegate(manager);
    Director::getInstance()->replaceScene(TransitionProgressRadialCCW::create(0.6f, PROBattleScene::scene()));
}

// PORT: -[OnlinePreBattle waitForPlayers]  @ 0x000e0e28
// Runs twice a second until the opponent's profile is known. After 12 seconds the match is given up.
void OnlinePreBattle::waitForPlayers()
{
    _playerWaitingTimer += 0.5f;
    if (_playerWaitingTimer >= 4.0f)
    {
        gamekit::Match* match = GKNexus::sharedNexus()->currentMatch();
        if (!match || match->expectedPlayerCount() < 2)
        {
            // Everyone is connected: look the opponent up.
            const std::vector<std::string> playerIDs = match ? match->playerIDs() : std::vector<std::string>();
            gamekit::loadPlayersForIdentifiers(
                playerIDs, [self = RefPtr<OnlinePreBattle>(this)](const std::vector<gamekit::Player>* players,
                                                                  offline::Error* error) {
                if (!players || players->empty())
                    return;
                const gamekit::Player& enemy = players->front();
                auto* gd                     = GameData::sharedData();
                if (gd->isNormalText(enemy.alias))
                {
                    self->_enemyAlias->setString(enemy.alias);
                    self->_enemyAlias->setVisible(true);
                    self->_enemyAliasJapanese->setVisible(false);
                }
                else
                {
                    self->_enemyAliasJapanese->setString(enemy.alias);
                    self->_enemyAlias->setVisible(false);
                    self->_enemyAliasJapanese->setVisible(true);
                }
                auto* manager = OnlineBattleManager::sharedManager();
                manager->setEnemyAlias(enemy.alias);
                manager->setEnemyPlayerID(enemy.playerID);
                self->unschedule("waitForPlayers");
                Audio::shared().playEffect("UI Select Option.wav");
                self->_statusLabel->setString("Retrieving enemy party data...");
                GKNexus::sharedNexus()->getBattlePointsForEnemyPlayerWithID(enemy.playerID);
                GKNexus::sharedNexus()->determineIfEnemyPlayerIsFriendWithID(enemy.playerID);

                // Sends the local player's data to the opponent.
                const std::string data = OnlineBattleManager::archiveObject(Value(gd->playerData()), "EnemyPlayerData");
                gamekit::Match* current   = GKNexus::sharedNexus()->currentMatch();
                offline::Error* sendError = current ? current->sendDataToAllPlayers(data, 0) : nullptr;
                if (current)
                    current->setDelegate(self.get());
                if (sendError)
                {
                    // (TFLog "Sending data error: %@" dropped)
                    return;
                }
                self->_dataWaitingTimer = 0.0f;
                self->schedule([screen = self.get()](float) { screen->waitForData(); }, 0.5f, "waitForData");
                const std::string enemyID = enemy.playerID;
                self->tryToLoadPhotosWithEnemyID(enemyID);
                // The player with the greater ID hosts the match.
                const std::string localID = GKNexus::sharedNexus()->getLocalPlayer()->playerID();
                manager->setIsMatchHost(localID.compare(enemyID) > 0);
                // (TFLog "I AM THE HOST: %d BECAUSE %@ < %@" dropped)
            });
        }
        else
        {
            // (TFLog "Waiting for players... Expected players to join: %d" dropped)
            if (_playerWaitingTimer >= 10.0f)
                waitingTimeOut();
        }
    }
    if (_playerWaitingTimer >= 12.0f)
        waitingTimeOut();
}

// PORT: -[OnlinePreBattle waitForData]  @ 0x000e14cc
void OnlinePreBattle::waitForData()
{
    if (_receivedEnemyData)
        return;
    _dataWaitingTimer += 0.5f;
    if (_dataWaitingTimer >= 10.0f)
    {
        Audio::shared().playEffect("UI Error.wav");
        _statusLabel->setString("Error: Did not receive enemy data.");
        schedule([this](float) { abort(); }, 4.0f, "abort");
        unschedule("waitForData");
        if (_preRotator)
        {
            _preRotator->removeFromParentAndCleanup(true);
            _preRotator = nullptr;
        }
    }
}

// PORT: -[OnlinePreBattle match:didReceiveData:fromPlayer:]  @ 0x000e15dc
// The opponent's data arrived: show both parties and start the countdown.
void OnlinePreBattle::matchDidReceiveDataFromPlayer(gamekit::Match* match0,
                                                    const std::string& data1,
                                                    const std::string& player2)
{
    if (_receivedEnemyData)
        return;
    _receivedEnemyData = true;
    Value enemyData;
    OnlineBattleManager::unarchiveObject(data1, "EnemyPlayerData", enemyData);
    OnlineBattleManager::sharedManager()->setEnemyPlayerData(asMap(enemyData));
    loadLocalParty();
    loadEnemyParty();
    loadVersus();
    loadCharacters();
    _timer = 10;
    Audio::shared().playEffect("UI Select Option.wav");
    loadTimerBox();
    unschedule("waitForData");
    schedule([this](float) { timerTick(); }, 1.0f, "timerTick");
    if (_preRotator)
    {
        _preRotator->removeFromParentAndCleanup(true);
        _preRotator = nullptr;
    }
}

// PORT: -[OnlinePreBattle match:didFailWithError:]  @ 0x000e17c8
void OnlinePreBattle::matchDidFailWithError(gamekit::Match* match0, offline::Error* error1) {}

// PORT: -[OnlinePreBattle match:player:didChangeState:]  @ 0x000e17cc
void OnlinePreBattle::matchPlayerDidChangeState(gamekit::Match* match0, const std::string& player1, int state2) {}

// PORT: -[OnlinePreBattle waitingTimeOut]  @ 0x000e17d0
void OnlinePreBattle::waitingTimeOut()
{
    _playerWaitingTimer = 0.0f;
    unschedule("waitForPlayers");
    Audio::shared().playEffect("UI Error.wav");
    _statusLabel->setString("Match timed out. It will be aborted.");
    schedule([this](float) { abort(); }, 4.0f, "abort");
    if (_preRotator)
    {
        _preRotator->removeFromParentAndCleanup(true);
        _preRotator = nullptr;
    }
}

// PORT: -[OnlinePreBattle abort]  @ 0x000e18b0
void OnlinePreBattle::abort()
{
    unschedule("abort");
    Director::getInstance()->replaceScene(TransitionFade::create(2.0f, OnlineArena::scene()));
}

// PORT: -[OnlinePreBattle spawnWaitingCircle]  @ 0x000e1948
void OnlinePreBattle::spawnWaitingCircle()
{
    auto* circle = Sprite::create("OnlineArenaWaitingCircle.png");
    circle->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 160.0f : 80.0f));
    circle->setScale(0.01f);
    circle->runAction(ScaleTo::create(0.6f, 1.0f));
    circle->runAction(
        Sequence::create(FadeOut::create(0.6f), CallFuncN::create([this](Node* node) { killNode(node); }), nullptr));
    addChild(circle, 5);
}

// PORT: -[OnlinePreBattle tryToLoadPhotosWithEnemyID:]  @ 0x000e1aec
void OnlinePreBattle::tryToLoadPhotosWithEnemyID(const std::string& id0) {}

// PORT: -[OnlinePreBattle checkForBattlePoints]  @ 0x000e1af0
// Keeps the labels in step with the battle points the profile requests bring in. The labels that the screen
// has not built yet are nil in the original and ignore the message.
void OnlinePreBattle::checkForBattlePoints()
{
    auto* manager = OnlineBattleManager::sharedManager();
    if (_playerPoints)
        _playerPoints->setString(nsformat("%d BP", manager->myBattlePoints()));
    if (_enemyPoints)
        _enemyPoints->setString(nsformat("%d BP", manager->enemyBattlePoints()));
    if (_localBPLabel)
        _localBPLabel->setString(nsformat("%d BP", manager->myBattlePoints()));
    if (_enemyBPLabel)
        _enemyBPLabel->setString(nsformat("%d BP", manager->enemyBattlePoints()));
}

// PORT: +[OnlinePreBattle sceneWithType:]  @ 0x000dd738
ax::Scene* OnlinePreBattle::sceneWithType(int type0)
{
    auto* scene = Scene::create();
    auto* layer = mm::create<OnlinePreBattle>([&](OnlinePreBattle* o) { return o->initWithType(type0); });
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
