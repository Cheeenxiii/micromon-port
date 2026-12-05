#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GKNexus : public ax::Object
{
public:
    GKNexus()           = default;
    ~GKNexus() override = default;

    bool init();                                             // -[GKNexus init]
    void showGameCenterWithDelegate(ax::Object* delegate0);  // -[GKNexus showGameCenterWithDelegate:]
    void requestFinishedWithData(ax::Object* request0,
                                 const ax::ValueMap& data1);                // -[GKNexus request:finishedWithData:]
    void requestFailedWithError(ax::Object* request0, ax::Object* error1);  // -[GKNexus request:failedWithError:]
    void authenticateLocalPlayer();                                         // -[GKNexus authenticateLocalPlayer]
    bool isLocalPlayerAuthenticated();                                      // -[GKNexus isLocalPlayerAuthenticated]
    ax::Object* getLocalPlayer();                                           // -[GKNexus getLocalPlayer]
    void startMatchMakingWithDelegate(ax::Object* delegate0);               // -[GKNexus startMatchMakingWithDelegate:]
    void showLeaderboardsWithDelegate(ax::Object* delegate0);               // -[GKNexus showLeaderboardsWithDelegate:]
    void loadDefaultLeaderboardForLocalPlayer();  // -[GKNexus loadDefaultLeaderboardForLocalPlayer]
    void installInvitationHandler();              // -[GKNexus installInvitationHandler]
    void reportScoreForLeaderboardID(int64_t score0,
                                     const std::string& id1);  // -[GKNexus reportScore:forLeaderboardID:]
    void getBattlePointsForLocalPlayer();                      // -[GKNexus getBattlePointsForLocalPlayer]
    void getBattlesForLocalPlayer();                           // -[GKNexus getBattlesForLocalPlayer]
    void getVictoriesForLocalPlayer();                         // -[GKNexus getVictoriesForLocalPlayer]
    void getBattlePointsForEnemyPlayerWithID(
        const std::string& id0);                                    // -[GKNexus getBattlePointsForEnemyPlayerWithID:]
    void getBattlesForEnemyPlayerWithID(const std::string& id0);    // -[GKNexus getBattlesForEnemyPlayerWithID:]
    void getVictoriesForEnemyPlayerWithID(const std::string& id0);  // -[GKNexus getVictoriesForEnemyPlayerWithID:]
    void retrieveFriends();                                         // -[GKNexus retrieveFriends]
    void determineIfEnemyPlayerIsFriendWithID(
        const std::string& id0);  // -[GKNexus determineIfEnemyPlayerIsFriendWithID:]
    void* /*GKMatch*/ currentMatch() const { return _currentMatch; }  // PORT: -[GKNexus currentMatch] (generated)
    void setCurrentMatch(void* /*GKMatch*/ v) { _currentMatch = v; }  // PORT: -[GKNexus setCurrentMatch:] (generated)
    void* /*UIViewController*/ gameViewController() const
    {
        return _gameViewController;
    }  // PORT: -[GKNexus gameViewController] (generated)
    void setGameViewController(void* /*UIViewController*/ v)
    {
        _gameViewController = v;
    }                                                    // PORT: -[GKNexus setGameViewController:] (generated)
    ax::ValueVector& friendIDs() { return _friendIDs; }  // PORT: -[GKNexus friendIDs] (generated)
    const ax::ValueVector& friendIDs() const { return _friendIDs; }
    void setFriendIDs(const ax::ValueVector& v) { _friendIDs = v; }  // PORT: -[GKNexus setFriendIDs:] (generated)
    bool isInvitationHanderPushed() const
    {
        return _isInvitationHanderPushed;
    }  // PORT: -[GKNexus isInvitationHanderPushed] (generated)
    void setIsInvitationHanderPushed(bool v)
    {
        _isInvitationHanderPushed = v;
    }                               // PORT: -[GKNexus setIsInvitationHanderPushed:] (generated)
    static GKNexus* sharedNexus();  // +[GKNexus sharedNexus]
    static ax::Object* alloc();     // +[GKNexus alloc]

protected:
    void* /*UIViewController*/ _gameViewController{};  // 0x4
    void* /*GKMatch*/ _currentMatch{};                 // 0x8
    ax::ValueVector _friendIDs{};                      // 0xc
    bool _isInvitationHanderPushed{};                  // 0x10
    WebRequest* _authenticationRequest{nullptr};       // 0x14
    WebRequest* _updateAliasRequest{nullptr};          // 0x18
    WebRequest* _battlePointsRequest{nullptr};         // 0x1c
    WebRequest* _enemyBattlePointsRequest{nullptr};    // 0x20
};
}  // namespace mm
