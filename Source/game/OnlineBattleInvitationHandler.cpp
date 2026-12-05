#include "game/OnlineBattleInvitationHandler.h"

#include "core/ObjC.h"
#include "game/All.h"
#include "game/OnlineArena.h"

using namespace ax;

namespace mm
{
// PORT: -[OnlineBattleInvitationHandler initWithAcceptedInvite:orPlayersToInvite:]  @ 0x001bc158
bool OnlineBattleInvitationHandler::initWithAcceptedInviteOrPlayersToInvite(gamekit::Invite* acceptedInvite,
                                                                            const ax::ValueVector& playersToInvite)
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"invitationhandler"]: Axmol has no disposal pools.
    auto* gd = GameData::sharedData();
    gd->setMusicBeforeOnlineBattle(gd->tempBGMBeingPlayed());
    _acceptedInvite = acceptedInvite;
    AX_SAFE_RETAIN(_acceptedInvite);
    _playersToInvite   = playersToInvite;
    _originalGameState = gd->gameState();
    gd->setGameState(5);
    loadBackground();
    loadBars();
    loadHeadline();
    checkState();
    return true;
}

// PORT: -[OnlineBattleInvitationHandler dealloc]  @ 0x001bcf94
OnlineBattleInvitationHandler::~OnlineBattleInvitationHandler()
{
    AX_SAFE_RELEASE(_acceptedInvite);
}

// PORT: -[OnlineBattleInvitationHandler loadBackground]  @ 0x001bc2f8
void OnlineBattleInvitationHandler::loadBackground()
{
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(background, 0);
}

// PORT: -[OnlineBattleInvitationHandler loadBars]  @ 0x001bc3e4
void OnlineBattleInvitationHandler::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);

    const bool ipad = GameData::sharedData()->ipad();
    auto* tag       = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(ipad ? 10.0f : 5.0f, winSize().height - (ipad ? 10.0f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[OnlineBattleInvitationHandler loadHeadline]  @ 0x001bc598
void OnlineBattleInvitationHandler::loadHeadline()
{
    // With neither an invite nor players the original passes an uninitialised string; the port shows none.
    std::string text;
    if (_acceptedInvite)
    {
        text = uppercase("You've been invited to a duel!");
        // Looks up the inviter; once the lookup succeeds the headline is set again, to the same text with a
        // double space. GKInvite's inviter is unknown offline, and the lookup fails.
        gamekit::loadPlayersForIdentifiers({""}, [self = RefPtr<OnlineBattleInvitationHandler>(this)](
                                                     const std::vector<gamekit::Player>* players, offline::Error*) {
            if (!players || players->empty())
                return;
            self->_headline->setString(uppercase("You've been invited  to a duel!"));
        });
    }
    else if (!_playersToInvite.empty())
    {
        text = uppercase("Preparing to invite players...");
    }
    _headline = Label::createWithBMFont("InvitationHandlerHeadlineFont.fnt", text);
    _headline->setPosition(Vec2(winSize().width * 0.5f, GameData::sharedData()->ipad() ? 490.0f : 245.0f));
    addChild(_headline, 1);
}

// PORT: -[OnlineBattleInvitationHandler checkState]  @ 0x001bc7fc
void OnlineBattleInvitationHandler::checkState()
{
    // (TFLog "Soooo %d (%d,%d,%d,%d)" dropped)
    auto* menu = Menu::create();
    std::string subtitle;
    switch (_originalGameState)
    {
    // Title screen (0) or a running game (1, 3, 5) behave the same.
    case 0:
    case 1:
    case 3:
    case 5:
    {
        const float centreX = winSize().width * 0.5f;
        if (!GameData::sharedData()->savedGameExists())
        {
            subtitle = uppercase("You don't have a save file yet!");
            auto* continue_ =
                MenuItemImage::create("OnlineInvitationHandlerContinue1.png", "OnlineInvitationHandlerContinue2.png",
                                      [this](ax::Object*) { goBack(); });
            continue_->setPosition(Vec2(centreX, 100.0f));
            menu->addChild(continue_, 0);
            break;
        }
        const bool ipad = GameData::sharedData()->ipad();
        auto* accept = MenuItemImage::create("OnlineInvitationHandlerAccept1.png", "OnlineInvitationHandlerAccept2.png",
                                             [this](ax::Object*) { yesPressed(); });
        accept->setPosition(Vec2(centreX, ipad ? 330.0f : 165.0f));
        menu->addChild(accept, 0);
        auto* decline =
            MenuItemImage::create("OnlineInvitationHandlerDecline1.png", "OnlineInvitationHandlerDecline2.png",
                                  [this](ax::Object*) { noPressed(); });
        decline->setPosition(Vec2(centreX, ipad ? 200.0f : 100.0f));
        menu->addChild(decline, 0);
        break;
    }
    default:
        // (TFLog "Unhandled: %d" dropped)
        break;
    }
    auto* subtitleLabel = Label::createWithBMFont("InvitationHandlerSubtitleFont.fnt", subtitle);
    subtitleLabel->setPosition(Vec2(winSize().width * 0.5f, 170.0f));
    addChild(subtitleLabel, 1);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 3);
}

// PORT: -[OnlineBattleInvitationHandler yesPressed]  @ 0x001bce84
void OnlineBattleInvitationHandler::yesPressed()
{
    GameData::sharedData()->setFriendlyMatch(true);
    // Invited from the title screen: the save is loaded first.
    if (_originalGameState == 0)
        GameData::sharedData()->loadGame();
    Director::getInstance()->replaceScene(
        OnlineArena::sceneWithAcceptedInviteOrPlayersToInvite(_acceptedInvite, _playersToInvite));
}

// PORT: -[OnlineBattleInvitationHandler noPressed]  @ 0x001bcf50
void OnlineBattleInvitationHandler::noPressed()
{
    goBack();
}

// PORT: -[OnlineBattleInvitationHandler goBack]  @ 0x001bcf60
void OnlineBattleInvitationHandler::goBack()
{
    Director::getInstance()->popScene();
}

// PORT: +[OnlineBattleInvitationHandler sceneWithAcceptedInvite:orPlayersToInvite:]  @ 0x001bc0d4
ax::Scene* OnlineBattleInvitationHandler::sceneWithAcceptedInviteOrPlayersToInvite(
    gamekit::Invite* acceptedInvite,
    const ax::ValueVector& playersToInvite)
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<OnlineBattleInvitationHandler>([&](OnlineBattleInvitationHandler* o) {
        return o->initWithAcceptedInviteOrPlayersToInvite(acceptedInvite, playersToInvite);
    }));
    return scene;
}

}  // namespace mm
