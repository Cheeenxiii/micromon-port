#include "game/GKNexus.h"

#include "game/GameData.h"
#include "game/MicroBoards.h"
#include "game/OnlineBattleInvitationHandler.h"
#include "game/OnlineBattleManager.h"

using namespace ax;

// The version checks in this class answer as on iOS 7 or later: setAuthenticateHandler:,
// loadDefaultLeaderboardIdentifierWithCompletionHandler: and GKLeaderboard setIdentifier:.

namespace mm
{
namespace
{
GKNexus* sharedGKNexusSingleton = nullptr;

void cancelAndRelease(WebRequest*& request)
{
    if (request)
    {
        request->cancel();
        request->release();
        request = nullptr;
    }
}
}  // namespace

// PORT: -[GKNexus init]  @ 0x001cb2a8
bool GKNexus::init()
{
    return true;
}

// PORT: -[GKNexus showGameCenterWithDelegate:]  @ 0x001cb2d4
void GKNexus::showGameCenterWithDelegate(gamekit::GameCenterControllerDelegate* delegate)
{
    // [gameViewController presentViewController:GKGameCenterViewController animated:YES completion:nil]
    gamekit::presentGameCenterViewController(delegate);
}

// PORT: -[GKNexus request:finishedWithData:]  @ 0x001cb34c
void GKNexus::requestFinishedWithData(WebRequest* request, const std::string& data)
{
    if (request == _authenticationRequest)
    {
        // (TFLog "AUTHENTICATION REQUEST COMPLETED FOR PLAYER ID" dropped)
        _authenticationRequest->release();
        _authenticationRequest = nullptr;
        if (data.size() < 6)
            return;
        std::string playerID = getLocalPlayer()->playerID();
        std::string key      = MicroBoards::keyForKeyBaseAndPlayerIDAndTime(
            MicroBoards::parseProfileForKeyBase(data), playerID, MicroBoards::parseProfileForTime(data));
        if (_updateAliasRequest)
        {
            _updateAliasRequest->cancel();
            _updateAliasRequest->release();
        }
        _updateAliasRequest =
            MicroBoards::reportPlayerAliasForPlayerAndKeyWithDelegate(getLocalPlayer()->alias(), playerID, key, this);
        _updateAliasRequest->retain();
        _updateAliasRequest->userData()["PlayerID"] = playerID;
        GameData::sharedData()->setLatestPlayerProfileData(data);
        return;
    }
    if (request == _updateAliasRequest)
    {
        // (TFLog "ALIAS UPDATE REQUEST COMPLETED FOR PLAYED ID" dropped)
        GameData::sharedData()->setLatestPlayerProfileData(data);
        _updateAliasRequest->release();
        _updateAliasRequest = nullptr;
    }
    else if (request == _battlePointsRequest)
    {
        if (data.size() < 4)
            return;
        OnlineBattleManager::sharedManager()->setMyBattlePoints(MicroBoards::parseProfileForScore(data));
        _battlePointsRequest->release();
        _battlePointsRequest = nullptr;
    }
    else if (request == _enemyBattlePointsRequest)
    {
        if (data.size() < 4)
            return;
        OnlineBattleManager::sharedManager()->setEnemyBattlePoints(MicroBoards::parseProfileForScore(data));
        _enemyBattlePointsRequest->release();
        _enemyBattlePointsRequest = nullptr;
    }
}

// PORT: -[GKNexus request:failedWithError:]  @ 0x001cb6d8
void GKNexus::requestFailedWithError(WebRequest* request, offline::Error* error)
{
    // Only the authentication request is let go; the others stay until the next attempt cancels them.
    if (request == _authenticationRequest)
    {
        // (TFLog "AUTHENTICATION REQUEST FAILED" dropped)
        _authenticationRequest->release();
        _authenticationRequest = nullptr;
    }
}

// PORT: -[GKNexus authenticateLocalPlayer]  @ 0x001cb738
void GKNexus::authenticateLocalPlayer()
{
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (!localPlayer)
        return;
    localPlayer->setAuthenticateHandler([this, localPlayer](void* viewController, offline::Error* error) {
        if (viewController)
        {
            // Game Center's sign-in screen: [gameViewController presentViewController:viewController ...].
            // (TFLog "Player not authenticated. Attempting to authenticate..." dropped)
            return;
        }
        if (!localPlayer->isAuthenticated())
        {
            // (TFLog "Authentication failed. Error: %@" with the error's localizedDescription dropped)
            return;
        }
        // (TFLog "Authentication successful." dropped)
        loadDefaultLeaderboardForLocalPlayer();
        reportScoreForLeaderboardID(0, "micromon_online_battle_points_leaderboard");
        reportScoreForLeaderboardID(0, "micromon_online_battles_leaderboard");
        reportScoreForLeaderboardID(0, "micromon_online_victories_leaderboard");
        retrieveFriends();
        getBattlePointsForLocalPlayer();
        getBattlesForLocalPlayer();
        getVictoriesForLocalPlayer();
        if (_authenticationRequest)
        {
            _authenticationRequest->cancel();
            _authenticationRequest->release();
        }
        std::string playerID   = localPlayer->playerID();
        _authenticationRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
        _authenticationRequest->retain();
        _authenticationRequest->userData()["PlayerID"] = playerID;
    });
}

// PORT: -[GKNexus isLocalPlayerAuthenticated]  @ 0x001cbc88
bool GKNexus::isLocalPlayerAuthenticated()
{
    return getLocalPlayer()->isAuthenticated();
}

// PORT: -[GKNexus getLocalPlayer]  @ 0x001cbcb8
gamekit::LocalPlayer* GKNexus::getLocalPlayer()
{
    return gamekit::LocalPlayer::localPlayer();
}

// PORT: -[GKNexus startMatchMakingWithDelegate:]  @ 0x001cbcd4
void GKNexus::startMatchMakingWithDelegate(gamekit::MatchmakerViewControllerDelegate* delegate)
{
    // GKMatchRequest for exactly 2 players. Its player group is first set to 1000 for players with
    // corrections (GameData corrections > 0) and 1 otherwise, then to 500 for everyone.
    // (TFLog "Using player group: %d" dropped)
    // [gameViewController presentViewController:GKMatchmakerViewController animated:YES completion:nil]
    gamekit::presentMatchmakerViewController(delegate);
}

// PORT: -[GKNexus showLeaderboardsWithDelegate:]  @ 0x001cbe3c
void GKNexus::showLeaderboardsWithDelegate(gamekit::GameCenterControllerDelegate* delegate)
{
    // GKGameCenterViewController on the leaderboards (viewState 0), all time (timeScope 2), opened on
    // "micromon_online_battle_points_leaderboard".
    gamekit::presentGameCenterViewController(delegate);
}

// PORT: -[GKNexus loadDefaultLeaderboardForLocalPlayer]  @ 0x001cbef8
void GKNexus::loadDefaultLeaderboardForLocalPlayer()
{
    // Before iOS 7 the game set "micromon_online_battle_points_leaderboard" as the default category and
    // logged both handlers' errors; from iOS 7 on it only asks for the default leaderboard, with no handler.
    gamekit::LocalPlayer::localPlayer()->loadDefaultLeaderboardIdentifierWithCompletionHandler(nullptr);
}

// PORT: -[GKNexus installInvitationHandler]  @ 0x001cc01c
void GKNexus::installInvitationHandler()
{
    gamekit::Matchmaker::sharedMatchmaker()->setInviteHandler(
        [this](gamekit::Invite* acceptedInvite, const ValueVector& playersToInvite) {
        // Invitations are ignored during a battle (game states 4 and 2).
        if (GameData::sharedData()->gameState() == 4 || GameData::sharedData()->gameState() == 2)
            return;
        Scene* scene =
            OnlineBattleInvitationHandler::sceneWithAcceptedInviteOrPlayersToInvite(acceptedInvite, playersToInvite);
        auto* director = Director::getInstance();
        // The original compares the running scene's class with OnlineBattleInvitationHandler's.
        if (!dynamic_cast<OnlineBattleInvitationHandler*>(director->getRunningScene()))
        {
            director->pushScene(scene);
            setIsInvitationHanderPushed(true);
        }
        else
            director->replaceScene(scene);
    });
}

// PORT: -[GKNexus reportScore:forLeaderboardID:]  @ 0x001cc1c4
void GKNexus::reportScoreForLeaderboardID(int64_t score, const std::string& leaderboardID)
{
    // Empty in the original.
}

// PORT: -[GKNexus getBattlePointsForLocalPlayer]  @ 0x001cc1c8
void GKNexus::getBattlePointsForLocalPlayer()
{
    if (!isLocalPlayerAuthenticated())
        return;
    cancelAndRelease(_battlePointsRequest);
    _battlePointsRequest = MicroBoards::getProfileForPlayerWithDelegate(getLocalPlayer()->playerID(), this);
    _battlePointsRequest->retain();
}

// PORT: -[GKNexus getBattlesForLocalPlayer]  @ 0x001cc274
void GKNexus::getBattlesForLocalPlayer()
{
    // Empty in the original.
}

// PORT: -[GKNexus getVictoriesForLocalPlayer]  @ 0x001cc278
void GKNexus::getVictoriesForLocalPlayer()
{
    // Empty in the original.
}

// PORT: -[GKNexus getBattlePointsForEnemyPlayerWithID:]  @ 0x001cc27c
void GKNexus::getBattlePointsForEnemyPlayerWithID(const std::string& playerID)
{
    cancelAndRelease(_enemyBattlePointsRequest);
    _enemyBattlePointsRequest = MicroBoards::getProfileForPlayerWithDelegate(playerID, this);
    _enemyBattlePointsRequest->retain();
    // (TFLog "ASKING" dropped)
    gamekit::Leaderboard leaderboard({playerID});
    leaderboard.setTimeScope(2);
    leaderboard.setCategory("micromon_online_battle_points_leaderboard");
    leaderboard.setRange(1, 1);
    leaderboard.loadScoresWithCompletionHandler([](const std::vector<int64_t>* scores, offline::Error* error) {
        // (TFLog "Enemy BP retrieval error: %@" when there is an error, dropped)
        if (!scores)
            return;
        auto* manager = OnlineBattleManager::sharedManager();
        manager->setEnemyBattlePoints(scores->empty() ? 0 : int(scores->front()));
        // (TFLog "Enemy has %d BP" dropped)
    });
}

// PORT: -[GKNexus getBattlesForEnemyPlayerWithID:]  @ 0x001cc524
void GKNexus::getBattlesForEnemyPlayerWithID(const std::string& playerID)
{
    // (TFLog "ASKING" dropped)
    gamekit::Leaderboard leaderboard({playerID});
    leaderboard.setTimeScope(2);
    leaderboard.setCategory("micromon_online_battles_leaderboard");
    leaderboard.setRange(1, 1);
    leaderboard.loadScoresWithCompletionHandler([](const std::vector<int64_t>* scores, offline::Error* error) {
        // (TFLog "Enemy Battles retrieval error: %@" when there is an error, dropped)
        if (!scores)
            return;
        auto* manager = OnlineBattleManager::sharedManager();
        manager->setEnemyBattles(scores->empty() ? 0 : int(scores->front()));
        // (TFLog "Enemy has %d Battles" dropped)
    });
}

// PORT: -[GKNexus getVictoriesForEnemyPlayerWithID:]  @ 0x001cc760
void GKNexus::getVictoriesForEnemyPlayerWithID(const std::string& playerID)
{
    // (TFLog "ASKING" dropped)
    gamekit::Leaderboard leaderboard({playerID});
    leaderboard.setTimeScope(2);
    leaderboard.setCategory("micromon_online_victories_leaderboard");
    leaderboard.setRange(1, 1);
    leaderboard.loadScoresWithCompletionHandler([](const std::vector<int64_t>* scores, offline::Error* error) {
        // (TFLog "Enemy Victories retrieval error: %@" when there is an error, dropped)
        if (!scores)
            return;
        auto* manager = OnlineBattleManager::sharedManager();
        manager->setEnemyVictories(scores->empty() ? 0 : int(scores->front()));
        // (TFLog "Enemy has %d Victories" dropped)
    });
}

// PORT: -[GKNexus retrieveFriends]  @ 0x001cc99c
void GKNexus::retrieveFriends()
{
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (!localPlayer->isAuthenticated())
        return;
    // Both iOS branches use the same handler: keep the list whenever one arrives, error or not.
    localPlayer->loadFriendsWithCompletionHandler([this](const std::vector<std::string>* friendIDs, offline::Error*) {
        if (friendIDs)
            setFriendIDs(*friendIDs);
    });
}

// PORT: -[GKNexus determineIfEnemyPlayerIsFriendWithID:]  @ 0x001ccb18
void GKNexus::determineIfEnemyPlayerIsFriendWithID(const std::string& playerID)
{
    if (!friendIDs())
    {
        // (TFLog "FRIENDS NO (%@)" dropped)
        OnlineBattleManager::sharedManager()->setIsEnemyAFriend(false);
        return;
    }
    const auto& ids = *friendIDs();
    OnlineBattleManager::sharedManager()->setIsEnemyAFriend(std::find(ids.begin(), ids.end(), playerID) != ids.end());
    // (TFLog "FRIENDS YES (%@)" / "FRIENDS NO (%@)" dropped)
}

// PORT: +[GKNexus sharedNexus]  @ 0x001ccc7c
GKNexus* GKNexus::sharedNexus()
{
    // +alloc stores the new instance as the singleton before -init runs.
    if (!sharedGKNexusSingleton)
    {
        sharedGKNexusSingleton = new GKNexus();
        sharedGKNexusSingleton->init();
    }
    return sharedGKNexusSingleton;
}

}  // namespace mm
