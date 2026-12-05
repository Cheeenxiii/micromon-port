#include "game/OnlineArena.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/AuthenticationBox.h"
#include "game/FriendList.h"
#include "game/GKNexus.h"
#include "game/GameData.h"
#include "game/GameTitle.h"
#include "game/Guardian.h"
#include "game/Leaderboards.h"
#include "game/MatchMaker.h"
#include "game/MicroBoards.h"
#include "game/OnlinePreBattle.h"
#include "game/ShoppingBars.h"

using namespace ax;

namespace mm
{
namespace
{
// Tag of the party boxes, so a new sign-in can remove them.
constexpr int kPartyTag = 4455;
// The party boxes of one sign-in: at most six.
constexpr int kMaxPartyBoxes = 20;

const char* const kArenaMusic = "OnlineArenaBGM.mp3";
}  // namespace

// PORT: -[OnlineArena init]  @ 0x00130254
bool OnlineArena::init()
{
    if (!ax::Layer::init())
        return false;
    auto* gd        = GameData::sharedData();
    _generatedParty = false;
    _knownPlayerID  = "";
    gd->restorePartyBackup();
    gd->setPartyBackup({});
    gd->createPartyBackup();
    gd->analyzeParty(asList(at(gd->playerData(), "PlayerMobimon")));
    // [CCTextureCache startDisposalPoolNamed:@"onlinearena"]: Axmol has no disposal pools.
    _originalGameState = gd->gameState();
    gd->setMusicBeforeOnlineBattle(gd->tempBGMBeingPlayed());
    gd->setGameState(3);
    _usingIPad      = gd->ipad();
    _normalEntry    = true;
    _acceptedInvite = nullptr;
    _playersToInvite.clear();

    // Spins until the player's profile arrives.
    _rotator = Sprite::create("CPSceneRotator.png");
    _rotator->setScale(0.45f);
    _rotator->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 80.0f : 40.0f));
    addChild(_rotator, 1000);
    _rotator->runAction(RepeatForever::create(RotateBy::create(1.2f, 360.0f)));

    loadBackground();
    loadBars();
    loadBackIcons();
    loadMainMenu();
    loadAuthenticationLabel();
    checkForAuthentication();
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    schedule([this](float) { checkForAuthentication(); }, 1.0f, "checkForAuthentication");
    return true;
}

// PORT: -[OnlineArena initWithAcceptedInvite:orPlayersToInvite:]  @ 0x00130674
bool OnlineArena::initWithAcceptedInviteOrPlayersToInvite(gamekit::Invite* invite0, const ax::ValueVector& players1)
{
    if (!ax::Layer::init())
        return false;
    auto* gd        = GameData::sharedData();
    _generatedParty = false;
    _knownPlayerID  = "";
    gd->restorePartyBackup();
    gd->setPartyBackup({});
    gd->createPartyBackup();
    // [CCTextureCache startDisposalPoolNamed:@"onlinearena"]: Axmol has no disposal pools.
    _originalGameState = gd->gameState();
    gd->setMusicBeforeOnlineBattle(gd->tempBGMBeingPlayed());
    gd->setGameState(3);
    _usingIPad   = gd->ipad();
    _normalEntry = false;
    // An invite and a player list never arrive together; an empty list stands for nil.
    if (invite0)
    {
        _acceptedInvite = invite0;
        _acceptedInvite->retain();
    }
    _playersToInvite = players1;

    // This entry has no rotator and no scrolling background; the menus are shown at once.
    loadBackground();
    loadBars();
    loadMainMenu();
    loadAuthenticationLabel();
    checkForAuthentication();
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    // The game center and back menus are never loaded here, so only the main menu changes.
    if (_mainMenu)
        _mainMenu->setVisible(true);
    return true;
}

// PORT: -[OnlineArena dealloc]  @ 0x001336e8
OnlineArena::~OnlineArena()
{
    // [CCTextureCache stopDisposalPoolNamed:@"onlinearena"]: Axmol has no disposal pools.
    AX_SAFE_RELEASE(_acceptedInvite);
}

// PORT: -[OnlineArena applicationEnteredForeground]  @ 0x00130950
void OnlineArena::applicationEnteredForeground()
{
    // Only while the arena is waiting for a sign-in (rotator showing).
    if (!_rotator || _rotator->isVisible())
        return;
    auto* nexus = GKNexus::sharedNexus();
    if (nexus->isLocalPlayerAuthenticated())
    {
        // The same player is still signed in: nothing to redo.
        if (objc::lowercaseString(nexus->getLocalPlayer()->playerID()) == objc::lowercaseString(_knownPlayerID))
            return;
    }
    // The player signed out or changed: start over with the new sign-in.
    _knownPlayerID  = "";
    _generatedParty = false;
    GameData::sharedData()->setLatestPlayerProfileData("");
    _rotator->setVisible(true);
    for (int i = 0; i < kMaxPartyBoxes; ++i)
    {
        auto* box = getChildByTag(kPartyTag);
        if (!box)
            break;
        box->removeFromParentAndCleanup(true);
    }
    _authenticationBox->reset();
    _rotator->setVisible(true);
    checkForAuthentication();
    schedule([this](float) { checkForAuthentication(); }, 1.0f, "checkForAuthentication");
}

// PORT: -[OnlineArena onEnter]  @ 0x00130b60
void OnlineArena::onEnter()
{
    ax::Layer::onEnter();
    applicationEnteredForeground();
    auto* gd = GameData::sharedData();
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    // Remembered so the music can come back if the arena is left through a cancelled invite.
    _savedMusicName = gd->tempBGMBeingPlayed();
    if (_savedMusicName != kArenaMusic)
    {
        Audio::shared().playBackgroundMusic(kArenaMusic);
        gd->setTempBGMBeingPlayed(kArenaMusic);
    }
    gd->setToOnlineArena(false);
    gd->setGameState(3);
    if (!_acceptedInvite)
    {
        if (!_playersToInvite.empty())
        {
            // GKMatchRequest for exactly 2 players with these players invited; the offline layer's matchmaker
            // screen takes no request.
            gamekit::presentMatchmakerViewController(this);
        }
    }
    else
    {
        if (auto* scene = MatchMaker::sceneWithAcceptedInvite(_acceptedInvite))
            Director::getInstance()->pushScene(scene);
        AX_SAFE_RELEASE_NULL(_acceptedInvite);
    }
    if (gd->willInvitePlayerAtOnlineArena())
    {
        // Set by the friend list; challenges that friend at once.
        if (!gd->playerToInvite().playerID.empty())
        {
            const gamekit::Player player = gd->playerToInvite();
            gd->setWillInvitePlayerAtOnlineArena(false);
            gd->setPlayerToInvite(gamekit::Player{});
            if (auto* scene = MatchMaker::sceneForFriendlyMatchAgainst(player))
                Director::getInstance()->pushScene(scene);
        }
    }
}

// PORT: -[OnlineArena onExit]  @ 0x00130f7c
void OnlineArena::onExit()
{
    // 1.3 also restores the party backup and clears it here. onExit runs when the arena pushes the battle
    // scene, so the party was restored before the battle had used it. 1.5.1 removed the restore; the port
    // follows 1.5.1. The arena's other exits still restore the backup.
    ax::Layer::onExit();
}

// PORT: -[OnlineArena loadBackground]  @ 0x00130ff0
void OnlineArena::loadBackground()
{
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(background, 0);
    background->setScale(_usingIPad ? 1.6f : 1.3f);

    // The characters slide in from the left after a short delay.
    _characters = Sprite::create("OnlineArenaCharacters.png");
    _characters->setAnchorPoint(Vec2::ZERO);
    _characters->setPosition(Vec2(-winSize().width, 0.0f));
    addChild(_characters, 0);
    _characters->runAction(
        Sequence::create(DelayTime::create(0.3f), MoveBy::create(0.2f, Vec2(winSize().width, 0.0f)), nullptr));
}

// PORT: -[OnlineArena loadBackIcons]  @ 0x0013128c
void OnlineArena::loadBackIcons()
{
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
}

// PORT: -[OnlineArena loadBars]  @ 0x001313f0
void OnlineArena::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
    _bars->hideBotBar();

    auto* tag = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[OnlineArena repositionScrollingTexture]  @ 0x0013157c
void OnlineArena::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[OnlineArena loadMainMenu]  @ 0x00131658
void OnlineArena::loadMainMenu()
{
    if (_mainMenu)
    {
        _mainMenu->removeFromParentAndCleanup(true);
        _mainMenu = nullptr;
    }
    auto* casual = MenuItemImage::create("FriendlyMatch1.png", "FriendlyMatch2.png",
                                         [this](ax::Object*) { casualButtonPressed(); });
    auto* ranked =
        MenuItemImage::create("RankedMatch1.png", "RankedMatch2.png", [this](ax::Object*) { rankedButtonPressed(); });
    auto* boards =
        MenuItemImage::create("Leaderboards1.png", "Leaderboards2.png", [this](ax::Object*) { boardsButtonPressed(); });
    _mainMenu = Menu::create(casual, ranked, boards, nullptr);

    const int scale = _usingIPad ? 2 : 1;
    _mainMenu->alignItemsHorizontallyWithPadding(
        static_cast<float>(GameData::sharedData()->iphone5() ? scale * 40 : scale * 18));
    // The menu stands left of the middle, at the height of the characters' heads.
    const float x = winSize().width * 0.5f - (_usingIPad ? 26.0f : 13.0f);
    const float y = _usingIPad ? 400.0f : 190.0f;
    _mainMenu->setPosition(Vec2(x, y));
    addChild(_mainMenu, 2);
}

// PORT: -[OnlineArena loadParty]  @ 0x001319b0
void OnlineArena::loadParty()
{
    unschedule("loadParty");
    const ValueVector& party = asList(at(GameData::sharedData()->playerData(), "PlayerMobimon"));
    for (size_t i = 0; i < party.size(); ++i)
    {
        const ValueMap& member = asMap(party[i]);
        // One box per micromon, sliding in from the right one after another.
        auto* box = Sprite::create("OnlineArenaPartyBase.png");
        box->setAnchorPoint(Vec2::ZERO);
        const double left    = _usingIPad ? 6.0 : 3.0;
        const double spacing = _usingIPad ? 9.0 : 4.5;
        const double x       = left + static_cast<double>(i) * (box->getContentSize().width + spacing);
        box->setPosition(Vec2(static_cast<float>(x + winSize().width), _usingIPad ? 10.0f : 5.0f));
        addChild(box, 1);
        box->setTag(kPartyTag);

        const std::string name = objc::str(at(member, "Name"));
        const int level        = objc::intValue(at(asMap(at(member, "Stats")), "LEVEL"));
        auto* portrait         = Sprite::create(nsformat("WheelPortrait_%@.png", name));
        portrait->setPosition(Vec2(box->getContentSize().width * 0.5f,
                                   box->getContentSize().height * 0.5f - (_usingIPad ? 16.0f : 8.0f)));
        portrait->setScale(0.55f);
        box->addChild(portrait, 1);

        auto* levelLabel = Label::createWithBMFont("KarnivoreRegular9White.fnt", nsformat("lvl. %d", level));
        levelLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
        levelLabel->setPosition(Vec2(box->getContentSize().width - (_usingIPad ? 24.0f : 12.0f),
                                     box->getContentSize().height - (_usingIPad ? 40.0f : 20.0f)));
        box->addChild(levelLabel, 0);

        box->runAction(Sequence::create(DelayTime::create(static_cast<float>(static_cast<double>(i) * 0.2 + 0.5)),
                                        MoveBy::create(0.13f, Vec2(-winSize().width, 0.0f)), nullptr));
    }
}

// PORT: -[OnlineArena loadGameCenterMenu]  @ 0x00131f60
void OnlineArena::loadGameCenterMenu()
{
    if (_gameCenterMenu)
    {
        _gameCenterMenu->removeFromParentAndCleanup(true);
        _gameCenterMenu = nullptr;
    }
    auto* item = MenuItemImage::create("OnlineArenaGameCenterButton1.png", "OnlineArenaGameCenterButton2.png",
                                       [this](ax::Object*) { gameCenterButtonPressed(); });
    item->setAnchorPoint(Vec2(1.0f, 1.0f));
    const float margin = _usingIPad ? 10.0f : 5.0f;
    item->setPosition(Vec2(winSize().width - margin, winSize().height - margin));
    _gameCenterMenu = Menu::create(item, nullptr);
    _gameCenterMenu->setPosition(Vec2::ZERO);
    addChild(_gameCenterMenu, 4);
}

// PORT: -[OnlineArena loadBackMenu]  @ 0x00132138
void OnlineArena::loadBackMenu()
{
    if (_backMenu)
    {
        _backMenu->removeFromParentAndCleanup(true);
        _backMenu = nullptr;
    }
    auto* item =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { backButtonPressed(); });
    item->setAnchorPoint(Vec2(1.0f, 0.0f));
    item->setPosition(Vec2(winSize().width, 0.0f));
    _backMenu = Menu::create(item, nullptr);
    _backMenu->setPosition(Vec2::ZERO);
    addChild(_backMenu, 4);
}

// PORT: -[OnlineArena loadAuthenticationLabel]  @ 0x00132280
void OnlineArena::loadAuthenticationLabel()
{
    // The sign-in box sits on the characters' picture, near its right edge.
    const float scale = _usingIPad ? 2.0f : 1.0f;
    const Vec2 spot(_characters->getContentSize().width - 15.0f * scale, 90.0f * scale);

    _authenticationBox = AuthenticationBox::create();
    _authenticationBox->setPosition(spot);
    _characters->addChild(_authenticationBox, 1000);

    // Both labels stay hidden: the sign-in box shows the name.
    _authenticationLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _authenticationLabel->setPosition(spot);
    _authenticationLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
    _authenticationLabel->setOpacity(255);
    _characters->addChild(_authenticationLabel, 4);

    // HiraKakuProN-W3 is an iOS system font; only the game's KKK.ttf is available.
    _japaneseAuthenticationLabel = Label::createWithTTF("-", "KKK.ttf", GameData::sharedData()->ipad() ? 22.0f : 11.0f);
    _japaneseAuthenticationLabel->setPosition(spot);
    _japaneseAuthenticationLabel->setAnchorPoint(Vec2(1.0f, 0.0f));
    _japaneseAuthenticationLabel->setOpacity(255);
    _characters->addChild(_japaneseAuthenticationLabel, 4);
    _japaneseAuthenticationLabel->setVisible(false);
    _authenticationLabel->setVisible(false);
}

// PORT: -[OnlineArena loadFriendlyLabel]  @ 0x001325c4
void OnlineArena::loadFriendlyLabel()
{
    _friendlyLabel =
        Label::createWithBMFont("KarnivoreRegular9White.fnt", "If you duel a friend, the match won't count as ranked.");
    _friendlyLabel->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 200.0f : 100.0f));
    _friendlyLabel->setOpacity(180);
    addChild(_friendlyLabel, 4);
}

// PORT: -[OnlineArena rankedButtonPressed]  @ 0x001326b8
void OnlineArena::rankedButtonPressed()
{
    if (!_rotator || !_rotator->isVisible())
    {
        GameData::sharedData()->setFriendlyMatch(false);
        Audio::shared().playEffect("UI Select Option.wav");
        Director::getInstance()->pushScene(MatchMaker::sceneForRankedMatch());
        return;
    }
    // Still waiting for the sign-in.
    Audio::shared().playEffect("UI Error.wav");
    showWaitingAlert();
}

// PORT: -[OnlineArena alertView:clickedButtonAtIndex:]  @ 0x001328b0
void OnlineArena::alertViewClickedButtonAtIndex(int index1)
{
    dismissWaitingAlert();
    auto* gd = GameData::sharedData();
    if (!gd->directorAnimationRunning())
    {
        Director::getInstance()->startAnimation();
        gd->setDirectorAnimationRunning(true);
    }
}

// PORT: -[OnlineArena casualButtonPressed]  @ 0x00132934
void OnlineArena::casualButtonPressed()
{
    if (!_rotator || !_rotator->isVisible())
    {
        GameData::sharedData()->setFriendlyMatch(true);
        Audio::shared().playEffect("UI Select Option.wav");
        Director::getInstance()->pushScene(FriendList::scene());
        return;
    }
    // Still waiting for the sign-in.
    Audio::shared().playEffect("UI Error.wav");
    showWaitingAlert();
}

// PORT: -[OnlineArena boardsButtonPressed]  @ 0x00132b2c
void OnlineArena::boardsButtonPressed()
{
    // Works without a sign-in: the leaderboards screen reports its own failure.
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(Leaderboards::scene());
}

// PORT: -[OnlineArena gameCenterButtonPressed]  @ 0x00132bb8
void OnlineArena::gameCenterButtonPressed()
{
    if (!_rotator || !_rotator->isVisible())
    {
        Audio::shared().playEffect("UI Select Option.wav");
        GKNexus::sharedNexus()->showGameCenterWithDelegate(this);
        return;
    }
    Audio::shared().playEffect("UI Error.wav");
}

// PORT: -[OnlineArena backButtonPressed]  @ 0x00132c88
void OnlineArena::backButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    if (_backMenu)
        _backMenu->setVisible(false);
    if (_gameCenterMenu)
        _gameCenterMenu->setVisible(false);
    if (_mainMenu)
        _mainMenu->setVisible(false);
    Director::getInstance()->popScene();
}

// PORT: -[OnlineArena barsCloseButtonPressed]  @ 0x00132d50
void OnlineArena::barsCloseButtonPressed()
{
    // (TFLog "UUUUUUUAAAA" dropped)
    auto* gd = GameData::sharedData();
    gd->restorePartyBackup();
    gd->setPartyBackup({});
    Audio::shared().playEffect("UI Back.wav");
    if (_mainMenu)
        _mainMenu->setVisible(false);
    if (_gameCenterMenu)
        _gameCenterMenu->setVisible(false);
    if (_backMenu)
        _backMenu->setVisible(false);
    Director::getInstance()->popScene();
}

// PORT: -[OnlineArena checkForAuthentication]  @ 0x00132e88
void OnlineArena::checkForAuthentication()
{
    _authenticationBox->check();
    if (_generatedParty)
        return;
    auto* gd = GameData::sharedData();
    if (gd->latestPlayerProfileData().empty())
    {
        // No profile yet. (The original asks the nexus whether the player is signed in and ignores the answer.)
        GKNexus::sharedNexus()->isLocalPlayerAuthenticated();
        return;
    }
    // The profile arrived: show the player's party, levelled to their league for the online battles.
    _knownPlayerID        = MicroBoards::parseForPlayerID(gd->latestPlayerProfileData());
    const int score       = MicroBoards::parseProfileForScore(gd->latestPlayerProfileData());
    const ValueMap league = gd->leagueForScore(score);
    const int level       = objc::intValue(at(league, "Level"));
    const ValueVector multiplayerParty =
        gd->partyForMultiplayerWithLevel(asList(at(gd->playerData(), "PlayerMobimon")), level);
    gd->playerData()["PlayerMobimon"] = Value(multiplayerParty);
    _generatedParty                   = true;
    loadParty();
    if (_rotator)
        _rotator->setVisible(false);
}

// PORT: -[OnlineArena spawnDot]  @ 0x00133104
void OnlineArena::spawnDot()
{
    // A dot that runs along the top bar to the right edge, every 0.65 s.
    auto* dot = Sprite::create("ProfileCreationDot.png");
    dot->setPosition(Vec2(_usingIPad ? 324.0f : 162.0f, winSize().height - (_usingIPad ? 46.0f : 23.0f)));
    addChild(dot, 1000);
    const float endX = winSize().width + (_usingIPad ? 20.0f : 10.0f);
    dot->runAction(Sequence::create(MoveTo::create(0.4f, Vec2(endX, dot->getPosition().y)),
                                    CallFuncN::create([this](Node* node) { killNode(node); }), nullptr));
    dot->setScale(1.3f);
}

// PORT: -[OnlineArena killNode:]  @ 0x00133318
void OnlineArena::killNode(ax::Node* node0)
{
    node0->removeFromParentAndCleanup(true);
}

// PORT: -[OnlineArena gameCenterViewControllerDidFinish:]  @ 0x0013332c
void OnlineArena::gameCenterViewControllerDidFinish()
{
    // (The original also dismisses the view controller.)
    Director::getInstance()->startAnimation();
}

// PORT: -[OnlineArena matchmakerViewController:didFindMatch:]  @ 0x00133378
void OnlineArena::matchmakerViewControllerDidFindMatch(gamekit::Match* match)
{
    GKNexus::sharedNexus()->setCurrentMatch(match);
    if (_mainMenu)
        _mainMenu->setVisible(true);
    if (_gameCenterMenu)
        _gameCenterMenu->setVisible(false);
    if (_backMenu)
        _backMenu->setVisible(false);
    if (_authenticationLabel)
        _authenticationLabel->setVisible(false);
    if (_japaneseAuthenticationLabel)
        _japaneseAuthenticationLabel->setVisible(false);
    unschedule("checkForAuthentication");
    // OnlinePreBattle isn't translated yet and gives no scene.
    if (auto* scene = OnlinePreBattle::sceneWithType(1))
        Director::getInstance()->replaceScene(TransitionFade::create(1.2f, scene));
}

// The matchmaker view controller's didFindPlayers: and didReceiveAcceptFromHostedPlayer: only dismissed the view
// controller (-[OnlineArena matchmakerViewController:didFindPlayers:] @ 0x001334d8 and
// -[OnlineArena matchmakerViewController:didReceiveAcceptFromHostedPlayer:] @ 0x001334f0). The offline
// matchmaker never calls them.

// PORT: -[OnlineArena matchmakerViewController:didFailWithError:]  @ 0x00133508
void OnlineArena::matchmakerViewControllerDidFailWithError(offline::Error* error)
{
    // (The original dismisses the view controller; TFLog "Matchmaking error: %@" dropped)
}

// PORT: -[OnlineArena matchmakerViewControllerWasCancelled:]  @ 0x00133544
void OnlineArena::matchmakerViewControllerWasCancelled()
{
    // (The original dismisses the view controller.)
    if (!_acceptedInvite && _playersToInvite.empty())
        return;
    // Left through an invite: back to the music of the screen the invite came from.
    if (!_savedMusicName.empty())
    {
        Audio::shared().playBackgroundMusic(_savedMusicName);
        GameData::sharedData()->setTempBGMBeingPlayed(_savedMusicName);
    }
    if (GKNexus::sharedNexus()->isInvitationHanderPushed())
    {
        Director::getInstance()->popScene();
        return;
    }
    Director::getInstance()->replaceScene(GameTitle::scene());
}

// PORT: -[OnlineArena leaderboardViewControllerDidFinish:]  @ 0x001336d0
void OnlineArena::leaderboardViewControllerDidFinish()
{
    // Only dismissed the view controller.
}

// UIAlertView "Waiting" with an OK button. The original stopped the director while the alert was up; the port
// keeps the director running to draw the message and swallows the touches instead.
void OnlineArena::showWaitingAlert()
{
    if (_waitingAlert)
        return;
    _waitingAlert = Node::create();
    addChild(_waitingAlert, 100000);

    auto* dark = Sprite::create("General_BlackScreen.png");
    dark->setAnchorPoint(Vec2::ZERO);
    dark->setScale(2.0f);
    _waitingAlert->addChild(dark, 0);
    auto* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [](ax::Touch*, ax::Event*) { return true; };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, dark);

    const Vec2 center(winSize().width * 0.5f, winSize().height * 0.5f);
    auto* panel = Sprite::create("MicroWheelPromptBG.png");
    panel->setPosition(center);
    panel->setScaleX(300.0f / panel->getContentSize().width);
    panel->setScaleY(130.0f / panel->getContentSize().height);
    _waitingAlert->addChild(panel, 1);

    auto* title = Label::createWithBMFont("KarnivoreBlack22.fnt", "Waiting");
    title->setScale(0.8f);
    title->setPosition(center + Vec2(0.0f, 45.0f));
    _waitingAlert->addChild(title, 2);

    auto* message = Label::createWithBMFont("KarnivoreRegular9White.fnt",
                                            "Connecting to server. Please try again soon.\n\n"
                                            "Are you logged in to Game Center?",
                                            TextHAlignment::CENTER);
    message->setPosition(center + Vec2(0.0f, 5.0f));
    _waitingAlert->addChild(message, 2);

    auto* okLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "OK");
    okLabel->setScale(0.8f);
    auto* ok   = MenuItemLabel::create(okLabel, [this](ax::Object*) { alertViewClickedButtonAtIndex(0); });
    auto* menu = Menu::create(ok, nullptr);
    menu->setPosition(center + Vec2(0.0f, -42.0f));
    _waitingAlert->addChild(menu, 3);
}

void OnlineArena::dismissWaitingAlert()
{
    if (!_waitingAlert)
        return;
    // The OK button that called this is still being handled: keep the alert alive until the frame ends.
    _waitingAlert->retain();
    _waitingAlert->removeFromParentAndCleanup(true);
    _waitingAlert->autorelease();
    _waitingAlert = nullptr;
}

// PORT: +[OnlineArena scene]  @ 0x00130180
ax::Scene* OnlineArena::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<OnlineArena>());
    return scene;
}

// PORT: +[OnlineArena sceneWithAcceptedInvite:orPlayersToInvite:]  @ 0x001301d0
ax::Scene* OnlineArena::sceneWithAcceptedInviteOrPlayersToInvite(gamekit::Invite* acceptedInvite,
                                                                 const ax::ValueVector& playersToInvite)
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<OnlineArena>(
        [&](OnlineArena* o) { return o->initWithAcceptedInviteOrPlayersToInvite(acceptedInvite, playersToInvite); }));
    return scene;
}

}  // namespace mm
