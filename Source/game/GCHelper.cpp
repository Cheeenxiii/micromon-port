#include "game/GCHelper.h"

using namespace ax;

namespace mm
{
namespace
{
GCHelper* sharedHelper = nullptr;
}

// PORT: -[GCHelper isGameCenterAvailable]  @ 0x001daaa4
bool GCHelper::isGameCenterAvailable()
{
    // GKLocalPlayer exists and the system is iOS 4.1 or later.
    return true;
}

// PORT: -[GCHelper init]  @ 0x001dab14
bool GCHelper::init()
{
    _gameCenterAvailable = isGameCenterAvailable();
    // The original observes GKPlayerAuthenticationDidChangeNotificationName with authenticationChanged.
    // Offline the player's authentication never changes, so the notification never comes.
    return true;
}

// PORT: -[GCHelper authenticationChanged]  @ 0x001dabc0
void GCHelper::authenticationChanged()
{
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (localPlayer->isAuthenticated() && !_userAuthenticated)
    {
        // (NSLog "Authentication changed: player authenticated." dropped)
        _userAuthenticated = true;
        gamekit::Matchmaker::sharedMatchmaker()->setInviteHandler(
            [this](gamekit::Invite* acceptedInvite, const ValueVector& playersToInvite) {
            // (NSLog "Received invite" dropped)
            setPendingInvite(acceptedInvite);
            setPendingPlayersToInvite(playersToInvite);
            if (_delegate)
                _delegate->inviteReceived();
        });
    }
    else if (!localPlayer->isAuthenticated() && _userAuthenticated)
    {
        // (NSLog "Authentication changed: player not authenticated" dropped)
        _userAuthenticated = false;
    }
}

// PORT: -[GCHelper lookupPlayers]  @ 0x001dad4c
void GCHelper::lookupPlayers()
{
    // (NSLog "Looking up %d players..." dropped)
    retain();
    gamekit::loadPlayersForIdentifiers(_match->playerIDs(),
                                       [this](const std::vector<gamekit::Player>* players, offline::Error* error) {
        if (error)
        {
            // (NSLog "Error retrieving player info: %@" dropped)
            _matchStarted = false;
            if (_delegate)
                _delegate->matchEnded();
        }
        else
        {
            std::map<std::string, gamekit::Player> dict;
            if (players)
                for (const auto& player : *players)
                {
                    // (NSLog "Found player: %@" with the alias dropped)
                    dict[player.playerID] = player;
                }
            setPlayersDict(dict);
            _matchStarted = true;
            if (_delegate)
                _delegate->matchStarted();
        }
        release();
    });
}

// PORT: -[GCHelper authenticateLocalUser]  @ 0x001daffc
void GCHelper::authenticateLocalUser()
{
    if (!_gameCenterAvailable)
        return;
    // (NSLog "Authenticating local user..." dropped)
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (!localPlayer->isAuthenticated())
    {
        localPlayer->authenticateWithCompletionHandler(nullptr);
        return;
    }
    // (NSLog "Already authenticated!" dropped)
}

// PORT: -[GCHelper findMatchWithMinPlayers:maxPlayers:viewController:delegate:]  @ 0x001db084
void GCHelper::findMatchWithMinPlayersMaxPlayersViewControllerDelegate(int minPlayers,
                                                                       int maxPlayers,
                                                                       void* viewController,
                                                                       GCHelperDelegate* delegate)
{
    if (!_gameCenterAvailable)
        return;
    _matchStarted = false;
    setMatch(nullptr);
    setPresentingViewController(viewController);
    _delegate = delegate;
    // [presentingViewController dismissModalViewControllerAnimated:NO], then a GKMatchmakerViewController
    // for the pending invite, or for a new GKMatchRequest (minPlayers, maxPlayers, pendingPlayersToInvite).
    (void)minPlayers;
    (void)maxPlayers;
    gamekit::presentMatchmakerViewController(this);
    setPendingInvite(nullptr);
    setPendingPlayersToInvite(ValueVector{});
}

// PORT: -[GCHelper matchmakerViewControllerWasCancelled:]  @ 0x001db274
void GCHelper::matchmakerViewControllerWasCancelled()
{
    // [presentingViewController dismissModalViewControllerAnimated:YES]
}

// PORT: -[GCHelper matchmakerViewController:didFailWithError:]  @ 0x001db294
void GCHelper::matchmakerViewControllerDidFailWithError(offline::Error* error)
{
    // [presentingViewController dismissModalViewControllerAnimated:YES]
    // (NSLog "Error finding match: %@" dropped)
}

// PORT: -[GCHelper matchmakerViewController:didFindMatch:]  @ 0x001db2e0
void GCHelper::matchmakerViewControllerDidFindMatch(gamekit::Match* match)
{
    // [presentingViewController dismissModalViewControllerAnimated:YES]; the match's delegate becomes self.
    setMatch(match);
    if (_matchStarted)
        return;
    if (_match->expectedPlayerCount() == 0)
    {
        // (NSLog "Ready to start match!" dropped)
        lookupPlayers();
    }
}

// PORT: -[GCHelper match:didReceiveData:fromPlayer:]  @ 0x001db38c
void GCHelper::matchDidReceiveDataFromPlayer(gamekit::Match* match,
                                             const std::string& data,
                                             const std::string& playerID)
{
    if (_match != match)
        return;
    if (_delegate)
        _delegate->matchDidReceiveDataFromPlayer(match, data, playerID);
}

// PORT: -[GCHelper match:player:didChangeState:]  @ 0x001db3c0
void GCHelper::matchPlayerDidChangeState(gamekit::Match* match, const std::string& playerID, int state)
{
    if (_match != match)
        return;
    if (state == 2)  // GKPlayerStateDisconnected
    {
        // (NSLog "Player disconnected!" dropped)
        _matchStarted = false;
        if (_delegate)
            _delegate->matchEnded();
    }
    else if (state == 1)  // GKPlayerStateConnected
    {
        // (NSLog "Player connected!" dropped)
        if (!_matchStarted && match->expectedPlayerCount() == 0)
        {
            // (NSLog "Ready to start match!" dropped)
            lookupPlayers();
        }
    }
}

// PORT: -[GCHelper match:connectionWithPlayerFailed:withError:]  @ 0x001db484
void GCHelper::matchConnectionWithPlayerFailedWithError(gamekit::Match* match,
                                                        const std::string& playerID,
                                                        offline::Error* error)
{
    if (_match != match)
        return;
    // (NSLog "Failed to connect to player with error: %@" dropped)
    _matchStarted = false;
    if (_delegate)
        _delegate->matchEnded();
}

// PORT: -[GCHelper match:didFailWithError:]  @ 0x001db4f4
void GCHelper::matchDidFailWithError(gamekit::Match* match, offline::Error* error)
{
    if (_match != match)
        return;
    // (NSLog "Match failed with error: %@" dropped)
    _matchStarted = false;
    if (_delegate)
        _delegate->matchEnded();
}

GCHelper::~GCHelper()
{
    AX_SAFE_RELEASE(_match);
    AX_SAFE_RELEASE(_pendingInvite);
}

// PORT: +[GCHelper sharedInstance]  @ 0x001daa5c
GCHelper* GCHelper::sharedInstance()
{
    if (!sharedHelper)
    {
        sharedHelper = new GCHelper();
        sharedHelper->init();
    }
    return sharedHelper;
}

}  // namespace mm
