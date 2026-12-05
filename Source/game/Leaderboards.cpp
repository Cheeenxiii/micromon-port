#include "game/Leaderboards.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GKNexus.h"
#include "game/MicroBoards.h"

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

// [lines objectAtIndex:i]. The original throws past the end; here a short reply reads as an empty field.
std::string lineAt(const std::vector<std::string>& lines, size_t index)
{
    return index < lines.size() ? lines[index] : std::string();
}
}  // namespace

// PORT: -[Leaderboards init]  @ 0x0004eafc
bool Leaderboards::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad              = GameData::sharedData()->ipad();
    _profiles               = ValueVector();
    _playerProfile          = ValueMap();
    _top100RequestComplete  = false;
    _profileRequestComplete = false;
    loadBackground();
    loadBackgroundIcons();
    loadBars();
    loadRotator();
    startRequests();
    return true;
}

// PORT: -[Leaderboards dealloc]  @ 0x0004fbe4
Leaderboards::~Leaderboards()
{
    if (_top100Request)
    {
        _top100Request->cancel();
        _top100Request->release();
    }
    if (_profileRequest)
    {
        _profileRequest->cancel();
        _profileRequest->release();
    }
    if (_profilePositionRequest)
    {
        _profilePositionRequest->cancel();
        _profilePositionRequest->release();
    }
}

// PORT: -[Leaderboards request:finishedWithData:]  @ 0x0004ec70
void Leaderboards::requestFinishedWithData(WebRequest* request0, const std::string& data1)
{
    if (_top100Request == request0)
    {
        // Seven lines per player: ID, alias, score, victories, defeats, then two the screen doesn't use.
        const std::vector<std::string> lines = split(data1, "\n");
        size_t index                         = 0;
        if (!lines.empty())
        {
            do
            {
                if (lines[index].empty())
                    break;
                ValueMap profile;
                profile["PlayerID"]  = Value(lineAt(lines, index));
                profile["Alias"]     = Value(lineAt(lines, index + 1));
                profile["Score"]     = Value(lineAt(lines, index + 2));
                profile["Victories"] = Value(lineAt(lines, index + 3));
                profile["Defeats"]   = Value(lineAt(lines, index + 4));
                _profiles.push_back(Value(profile));
                index += 7;
            } while (index < lines.size());
        }
        _top100RequestComplete = true;
        if (!_profileRequestComplete || !_profilePositionRequestComplete)
            return;
        _rotator->setVisible(false);
    }
    else if (_profileRequest == request0)
    {
        const std::vector<std::string> lines = split(data1, "\n");
        if (lines.size() > 4)
        {
            _playerProfile["PlayerID"]  = Value(lines[0]);
            _playerProfile["Alias"]     = Value(lines[1]);
            _playerProfile["Score"]     = Value(lines[2]);
            _playerProfile["Victories"] = Value(lines[3]);
            _playerProfile["Defeats"]   = Value(lines[4]);
        }
        _profileRequestComplete = true;
        if (!_top100RequestComplete || !_profilePositionRequestComplete)
            return;
        _rotator->setVisible(false);
    }
    else
    {
        if (_profilePositionRequest != request0)
            return;
        const std::vector<std::string> lines = split(data1, "\n");
        _playerProfile["Position"]           = Value(lineAt(lines, 0));
        _profilePositionRequestComplete      = true;
        if (!_top100RequestComplete || !_profileRequestComplete)
            return;
        _rotator->setVisible(false);
    }
    requestsFinished();
}

// PORT: -[Leaderboards request:failedWithError:]  @ 0x0004f160
void Leaderboards::requestFailedWithError(WebRequest* request0, offline::Error* error1)
{
    // Any failed request ends the screen: back to the previous scene with the error sound.
    _bars->disable();
    Audio::shared().playEffect("UI Error.wav");
    Director::getInstance()->popScene();
}

// PORT: -[Leaderboards startRequests]  @ 0x0004f1e8
void Leaderboards::startRequests()
{
    _top100Request = MicroBoards::getTopPlayersWithLimitAndDelegate(100, this);
    _top100Request->retain();
    if (GKNexus::sharedNexus()->isLocalPlayerAuthenticated())
    {
        const std::string playerID = GKNexus::sharedNexus()->getLocalPlayer()->playerID();
        _profileRequest            = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
        _profileRequest->retain();
        _profilePositionRequest = MicroBoards::getPositionForPlayerWithDelegate(playerID, this);
        _profilePositionRequest->retain();
    }
    else
    {
        // Without a signed-in player there is no own entry to wait for.
        _profileRequestComplete         = true;
        _profilePositionRequestComplete = true;
    }
}

// PORT: -[Leaderboards requestsFinished]  @ 0x0004f348
void Leaderboards::requestsFinished()
{
    // No keys: the player has no entry, and the menu gets nil.
    const ValueMap noProfile;
    const ValueMap& profile = _playerProfile.empty() ? noProfile : _playerProfile;
    _menu                   = mm::create<LeaderboardsMenu>(
        [&](LeaderboardsMenu* o) { return o->initWithPlayerProfileAndTop100Profiles(profile, _profiles); });
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 10);
}

// PORT: -[Leaderboards loadBackground]  @ 0x0004f420
void Leaderboards::loadBackground()
{
    _background = Sprite::create("OnlineArenaBG3.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (_usingIPad)
        _background->setScale(1.3f);

    _backgroundCharacters = Sprite::create("LeaderboardsCharacters.png");
    _backgroundCharacters->setAnchorPoint(Vec2(0.5f, 0.0f));
    _backgroundCharacters->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? -10.0f : -5.0f));
    addChild(_backgroundCharacters, 2);
}

// PORT: -[Leaderboards loadBackgroundIcons]  @ 0x0004f5a8
void Leaderboards::loadBackgroundIcons()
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

// PORT: -[Leaderboards loadBars]  @ 0x0004f7a0
void Leaderboards::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);

    auto* header = Sprite::create("LeaderboardsHeader.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));
    header->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    addChild(header, 2000);
    _bars->setBottomText("WILL YOU BE THE NEXT TOP TAMER?");
}

// PORT: -[Leaderboards loadRotator]  @ 0x0004f938
void Leaderboards::loadRotator()
{
    // Spins until the requests are done.
    _rotator = Sprite::create("CPSceneRotator.png");
    _rotator->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_rotator, 1000);
    _rotator->runAction(RepeatForever::create(RotateBy::create(1.2f, 360.0f)));
}

// PORT: -[Leaderboards repositionScrollingTexture]  @ 0x0004fa9c
void Leaderboards::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[Leaderboards barsCloseButtonPressed]  @ 0x0004fb78
void Leaderboards::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    Director::getInstance()->popScene();
}

// PORT: +[Leaderboards scene]  @ 0x0004eaac
ax::Scene* Leaderboards::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<Leaderboards>());
    return scene;
}

}  // namespace mm
