#pragma once

#include <optional>

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"
#include "game/WebRequest.h"

namespace mm
{
// The game's Game Center front: signs the local player in, reads and writes the online leaderboards
// (Game Center and the game's own MicroBoards server) and opens the matchmaking screens.
class GKNexus : public ax::Object, public WebRequestDelegate
{
public:
    GKNexus()           = default;
    ~GKNexus() override = default;

    bool init();  // -[GKNexus init]
    void showGameCenterWithDelegate(
        gamekit::GameCenterControllerDelegate* delegate);  // -[GKNexus showGameCenterWithDelegate:]
    void requestFinishedWithData(WebRequest* request,
                                 const std::string& data) override;  // -[GKNexus request:finishedWithData:]
    void requestFailedWithError(WebRequest* request,
                                offline::Error* error) override;  // -[GKNexus request:failedWithError:]
    void authenticateLocalPlayer();                               // -[GKNexus authenticateLocalPlayer]
    bool isLocalPlayerAuthenticated();                            // -[GKNexus isLocalPlayerAuthenticated]
    gamekit::LocalPlayer* getLocalPlayer();                       // -[GKNexus getLocalPlayer]
    void startMatchMakingWithDelegate(
        gamekit::MatchmakerViewControllerDelegate* delegate);  // -[GKNexus startMatchMakingWithDelegate:]
    void showLeaderboardsWithDelegate(
        gamekit::GameCenterControllerDelegate* delegate);  // -[GKNexus showLeaderboardsWithDelegate:]
    void loadDefaultLeaderboardForLocalPlayer();           // -[GKNexus loadDefaultLeaderboardForLocalPlayer]
    void installInvitationHandler();                       // -[GKNexus installInvitationHandler]
    void reportScoreForLeaderboardID(int64_t score,
                                     const std::string& leaderboardID);  // -[GKNexus reportScore:forLeaderboardID:]
    void getBattlePointsForLocalPlayer();                                // -[GKNexus getBattlePointsForLocalPlayer]
    void getBattlesForLocalPlayer();                                     // -[GKNexus getBattlesForLocalPlayer]
    void getVictoriesForLocalPlayer();                                   // -[GKNexus getVictoriesForLocalPlayer]
    void getBattlePointsForEnemyPlayerWithID(
        const std::string& playerID);  // -[GKNexus getBattlePointsForEnemyPlayerWithID:]
    void getBattlesForEnemyPlayerWithID(const std::string& playerID);    // -[GKNexus getBattlesForEnemyPlayerWithID:]
    void getVictoriesForEnemyPlayerWithID(const std::string& playerID);  // -[GKNexus getVictoriesForEnemyPlayerWithID:]
    void retrieveFriends();                                              // -[GKNexus retrieveFriends]
    void determineIfEnemyPlayerIsFriendWithID(
        const std::string& playerID);                               // -[GKNexus determineIfEnemyPlayerIsFriendWithID:]
    gamekit::Match* currentMatch() const { return _currentMatch; }  // PORT: -[GKNexus currentMatch] (generated)
    void setCurrentMatch(gamekit::Match* v)                         // PORT: -[GKNexus setCurrentMatch:] (generated)
    {
        AX_SAFE_RETAIN(v);
        AX_SAFE_RELEASE(_currentMatch);
        _currentMatch = v;
    }
    // The original's friendIDs is nil until Game Center sent the friend list.
    const std::optional<std::vector<std::string>>& friendIDs() const
    {
        return _friendIDs;
    }                                                                         // PORT: -[GKNexus friendIDs]
    void setFriendIDs(const std::vector<std::string>& v) { _friendIDs = v; }  // PORT: -[GKNexus setFriendIDs:]
    bool isInvitationHanderPushed() const
    {
        return _isInvitationHanderPushed;
    }  // PORT: -[GKNexus isInvitationHanderPushed] (generated)
    void setIsInvitationHanderPushed(bool v)
    {
        _isInvitationHanderPushed = v;
    }  // PORT: -[GKNexus setIsInvitationHanderPushed:] (generated)
    static GKNexus* sharedNexus();  // +[GKNexus sharedNexus]

protected:
    // 0x4: gameViewController, the root UIViewController that presents Game Center's screens.
    gamekit::Match* _currentMatch{nullptr};                // 0x8
    std::optional<std::vector<std::string>> _friendIDs{};  // 0xc
    bool _isInvitationHanderPushed{};                      // 0x10
    WebRequest* _authenticationRequest{nullptr};           // 0x14
    WebRequest* _updateAliasRequest{nullptr};              // 0x18
    WebRequest* _battlePointsRequest{nullptr};             // 0x1c
    WebRequest* _enemyBattlePointsRequest{nullptr};        // 0x20
};
}  // namespace mm
