#include "game/MatchMaker.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GKNexus.h"
#include "game/MicroBoards.h"
#include "game/OnlinePreBattle.h"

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

// What the three inits share before they start their own search.
void setUpScreen(MatchMaker* self)
{
    self->loadBackground();
    self->loadBackgroundIcons();
    self->loadBars();
    self->loadStatusBox();
}
}  // namespace

// PORT: -[MatchMaker initForRankedMatch]  @ 0x001908c8
bool MatchMaker::initForRankedMatch()
{
    if (!ax::Layer::init())
        return false;
    GameData::sharedData()->setGameState(4);
    _canceled = false;
    setUpScreen(this);
    startRankedSearch();
    _matchMakerType = 0;
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    return true;
}

// PORT: -[MatchMaker initForFriendlyMatchAgainst:]  @ 0x001909c8
bool MatchMaker::initForFriendlyMatchAgainst(const gamekit::Player& player)
{
    if (!ax::Layer::init())
        return false;
    GameData::sharedData()->setGameState(4);
    _canceled = false;
    setUpScreen(this);
    _statusLabel->setString("Waiting for player to accept invite...");
    _matchMakerType = 1;
    _playerToInvite = player;
    startFriendlyWait();
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    return true;
}

// PORT: -[MatchMaker initWithAcceptedInvite:]  @ 0x00190b38
bool MatchMaker::initWithAcceptedInvite(gamekit::Invite* invite)
{
    if (!ax::Layer::init())
        return false;
    GameData::sharedData()->setGameState(4);
    _canceled = false;
    setUpScreen(this);
    _statusLabel->setString("Please wait...");
    _matchMakerType = 1;
    _acceptedInvite = invite;
    AX_SAFE_RETAIN(_acceptedInvite);
    startWithInvite();
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    return true;
}

// PORT: -[MatchMaker dealloc]  @ 0x001921c8
MatchMaker::~MatchMaker()
{
    AX_SAFE_RELEASE(_savedMatch);
    AX_SAFE_RELEASE(_acceptedInvite);
}

// PORT: -[MatchMaker spawnDot]  @ 0x00190ca8
void MatchMaker::spawnDot()
{
    // A dot that runs along the top bar to the right edge, every 0.65 s.
    const bool ipad = GameData::sharedData()->ipad();
    auto* dot       = Sprite::create("ProfileCreationDot.png");
    dot->setPosition(Vec2(ipad ? 324.0f : 162.0f, winSize().height - (ipad ? 46.0f : 23.0f)));
    addChild(dot, 1000);
    const float endX = winSize().width + (ipad ? 20.0f : 10.0f);
    dot->runAction(Sequence::create(MoveTo::create(0.4f, Vec2(endX, dot->getPosition().y)),
                                    CallFuncN::create([this](Node* node) { killNode(node); }), nullptr));
    dot->setScale(1.3f);
}

// PORT: -[MatchMaker killNode:]  @ 0x00190f14
void MatchMaker::killNode(ax::Node* node)
{
    node->removeFromParentAndCleanup(true);
}

// PORT: -[MatchMaker loadBackgroundIcons]  @ 0x00190f28
void MatchMaker::loadBackgroundIcons()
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

// PORT: -[MatchMaker repositionScrollingTexture]  @ 0x00191120
void MatchMaker::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[MatchMaker loadBackground]  @ 0x001911fc
void MatchMaker::loadBackground()
{
    _background = Sprite::create("OnlineArenaBG3.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);

    const bool ipad = GameData::sharedData()->ipad();
    auto* tag       = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(ipad ? 10.0f : 5.0f, winSize().height - (ipad ? 10.0f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[MatchMaker loadBars]  @ 0x0019138c
void MatchMaker::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
    _bars->setBottomText("Please wait...");
}

// PORT: -[MatchMaker loadStatusBox]  @ 0x0019143c
void MatchMaker::loadStatusBox()
{
    const Vec2 centre(winSize().width * 0.5f, winSize().height * 0.5f);
    auto* rotator = Sprite::create("OnlinePreBattleRotator.png");
    rotator->setPosition(centre);
    addChild(rotator, 50);
    rotator->runAction(RepeatForever::create(RotateBy::create(0.5f, 360.0f)));

    _statusBox = Sprite::create("MatchMakerStatusBox.png");
    _statusBox->setPosition(centre);
    addChild(_statusBox, 100);
    _statusLabel       = Label::createWithBMFont("KarnivoreBlack22.fnt", "---");
    const Size boxSize = _statusBox->getContentSize();
    _statusLabel->setPosition(Vec2(boxSize.width * 0.5f, boxSize.height * 0.5f));
    _statusBox->addChild(_statusLabel, 0);
    _statusBox->setOpacity(180);
}

// PORT: -[MatchMaker startRankedSearch]  @ 0x00191734
void MatchMaker::startRankedSearch()
{
    _statusLabel->setString("Searching for players...");
    gamekit::MatchRequest request;
    request.minPlayers = 2;
    request.maxPlayers = 2;
    // Players are matched within their league; -1 when no profile was downloaded yet.
    auto* gd = GameData::sharedData();
    if (gd->latestPlayerProfileData().empty())
        request.playerGroup = -1;
    else
        request.playerGroup =
            at(gd->leagueForScore(MicroBoards::parseProfileForScore(gd->latestPlayerProfileData())), "Level").asInt();
    // The block keeps the screen alive until it runs.
    gamekit::Matchmaker::sharedMatchmaker()->findMatchForRequest(
        request, [self = RefPtr<MatchMaker>(this)](gamekit::Match* match, offline::Error* error) {
        if (error)
        {
            Audio::shared().playEffect("UI Error.wav");
            self->_statusLabel->setColor(Color3B(255, 0, 0));
            self->_statusLabel->setString("Failed searching for players!");
            // (TFLog "ERROR: %@" with the error's description dropped)
        }
        if (!match)
            return;
        self->_statusLabel->setString("Connecting to player...");
        match->retain();
        self->_savedMatch = match;
        self->_savedMatch->setDelegate(self.get());
    });
}

// PORT: -[MatchMaker startFriendlyWait]  @ 0x00191a30
void MatchMaker::startFriendlyWait()
{
    gamekit::MatchRequest request;
    request.minPlayers             = 2;
    request.maxPlayers             = 2;
    request.playersToInvite        = {_playerToInvite.playerID};
    request.inviteMessage          = "I challenge you to a Micromon duel!";
    request.inviteeResponseHandler = [](const std::string&, int) {
        // (TFLog of the invitee's response dropped)
    };
    gamekit::Matchmaker::sharedMatchmaker()->findMatchForRequest(
        request, [self = RefPtr<MatchMaker>(this)](gamekit::Match* match, offline::Error* error) {
        if (error)
        {
            if (!self->_canceled)
                Audio::shared().playEffect("UI Error.wav");
            self->_statusLabel->setColor(Color3B(255, 0, 0));
            self->_statusLabel->setString("Failed!");
            // (TFLog "ERROR: %@" with the error's description dropped)
        }
        if (!match)
            return;
        self->_statusLabel->setString("Waiting for players...");
        match->retain();
        self->_savedMatch = match;
        self->_savedMatch->setDelegate(self.get());
    });
}

// PORT: -[MatchMaker startWithInvite]  @ 0x00191cec
void MatchMaker::startWithInvite()
{
    gamekit::Matchmaker::sharedMatchmaker()->matchForInvite(
        _acceptedInvite, [self = RefPtr<MatchMaker>(this)](gamekit::Match* match, offline::Error* error) {
        if (error)
        {
            if (!self->_canceled)
                Audio::shared().playEffect("UI Error.wav");
            self->_statusLabel->setColor(Color3B(255, 0, 0));
            self->_statusLabel->setString("Failed!");
            // (TFLog "ERROR: %@" with the error's description dropped)
        }
        if (!match)
            return;
        self->_statusLabel->setString("Waiting for players...");
        match->retain();
        self->_savedMatch = match;
        self->_savedMatch->setDelegate(self.get());
    });
}

// PORT: -[MatchMaker match:player:didChangeState:]  @ 0x00191eb0
void MatchMaker::matchPlayerDidChangeState(gamekit::Match* match, const std::string& playerID, int state)
{
    // (TFLog "pppppp3" dropped)
    if (GKNexus::sharedNexus()->getLocalPlayer()->playerID() == playerID || state != 1)
        return;
    // (TFLog "COUNT: %d" dropped)
    if (match->expectedPlayerCount() != 0)
        return;
    // The opponent is connected: download both profiles and go to the pre-battle screen.
    Audio::shared().playEffect("UI Select Option.wav");
    GKNexus::sharedNexus()->setCurrentMatch(match);
    GameData::sharedData()->requestEnemyProfileData(playerID);
    GameData::sharedData()->requestPlayerProfileData(GKNexus::sharedNexus()->getLocalPlayer()->playerID());
    Director::getInstance()->replaceScene(TransitionFade::create(1.2f, OnlinePreBattle::sceneWithType(1)));
    if (_savedMatch)
        _savedMatch->setDelegate(nullptr);
}

// PORT: -[MatchMaker match:didFailWithError:]  @ 0x001920f0
void MatchMaker::matchDidFailWithError(gamekit::Match* match, offline::Error* error)
{
    // (TFLog "pppppp1" dropped)
}

// PORT: -[MatchMaker match:didReceiveData:fromPlayer:]  @ 0x00192110
void MatchMaker::matchDidReceiveDataFromPlayer(gamekit::Match* match,
                                               const std::string& data,
                                               const std::string& playerID)
{
    // (TFLog "pppppp2" dropped)
}

// PORT: -[MatchMaker barsCloseButtonPressed]  @ 0x00192130
void MatchMaker::barsCloseButtonPressed()
{
    AX_SAFE_RELEASE_NULL(_savedMatch);
    _canceled = true;
    gamekit::Matchmaker::sharedMatchmaker()->cancel();
    Director::getInstance()->popScene();
}

// PORT: +[MatchMaker sceneForRankedMatch]  @ 0x0019074c
ax::Scene* MatchMaker::sceneForRankedMatch()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<MatchMaker>([](MatchMaker* o) { return o->initForRankedMatch(); }));
    return scene;
}

// PORT: +[MatchMaker sceneForFriendlyMatchAgainst:]  @ 0x001907c8
ax::Scene* MatchMaker::sceneForFriendlyMatchAgainst(const gamekit::Player& player)
{
    auto* scene = Scene::create();
    scene->addChild(
        mm::create<MatchMaker>([&player](MatchMaker* o) { return o->initForFriendlyMatchAgainst(player); }));
    return scene;
}

// PORT: +[MatchMaker sceneWithAcceptedInvite:]  @ 0x00190848
ax::Scene* MatchMaker::sceneWithAcceptedInvite(gamekit::Invite* invite)
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<MatchMaker>([invite](MatchMaker* o) { return o->initWithAcceptedInvite(invite); }));
    return scene;
}

}  // namespace mm
