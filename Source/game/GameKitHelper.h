#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GameKitHelper : public ax::Object
{
public:
    GameKitHelper()           = default;
    ~GameKitHelper() override = default;

    bool init();                                    // -[GameKitHelper init]
    void setLastError(ax::Object* error0);          // -[GameKitHelper setLastError:]
    void authenticateLocalPlayer();                 // -[GameKitHelper authenticateLocalPlayer]
    void onLocalPlayerAuthenticationChanged();      // -[GameKitHelper onLocalPlayerAuthenticationChanged]
    void registerForLocalPlayerAuthChange();        // -[GameKitHelper registerForLocalPlayerAuthChange]
    void getLocalPlayerFriends();                   // -[GameKitHelper getLocalPlayerFriends]
    void getPlayerInfo(const ax::ValueMap& info0);  // -[GameKitHelper getPlayerInfo:]
    void submitScoreCategory(int64_t score0, const std::string& category1);  // -[GameKitHelper submitScore:category:]
    void retrieveScoresForPlayersCategoryRangePlayerScopeTimeScope(
        ax::Object* players0,
        const std::string& category1,
        ax::Value /*struct*/ range2,
        int scope3,
        int scope4);  // -[GameKitHelper retrieveScoresForPlayers:category:range:playerScope:timeScope:]
    void retrieveTopTenAllTimeGlobalScores();                // -[GameKitHelper retrieveTopTenAllTimeGlobalScores]
    void loadAchievements();                                 // -[GameKitHelper loadAchievements]
    std::string getAchievementByID(const std::string& id0);  // -[GameKitHelper getAchievementByID:]
    void reportAchievementWithIDPercentComplete(
        const std::string& id0,
        float complete1);                               // -[GameKitHelper reportAchievementWithID:percentComplete:]
    void resetAchievements();                           // -[GameKitHelper resetAchievements]
    void reportCachedAchievements();                    // -[GameKitHelper reportCachedAchievements]
    bool initCachedAchievements();                      // -[GameKitHelper initCachedAchievements]
    void saveCachedAchievements();                      // -[GameKitHelper saveCachedAchievements]
    void cacheAchievement(ax::Object* achievement0);    // -[GameKitHelper cacheAchievement:]
    void uncacheAchievement(ax::Object* achievement0);  // -[GameKitHelper uncacheAchievement:]
    void disconnectCurrentMatch();                      // -[GameKitHelper disconnectCurrentMatch]
    void setCurrentMatch(ax::Object* match0);           // -[GameKitHelper setCurrentMatch:]
    bool initMatchInvitationHandler();                  // -[GameKitHelper initMatchInvitationHandler]
    void findMatchForRequest(ax::Object* request0);     // -[GameKitHelper findMatchForRequest:]
    void addPlayersToMatch(ax::Object* match0);         // -[GameKitHelper addPlayersToMatch:]
    void cancelMatchmakingRequest();                    // -[GameKitHelper cancelMatchmakingRequest]
    void queryMatchmakingActivity();                    // -[GameKitHelper queryMatchmakingActivity]
    void matchPlayerDidChangeState(ax::Object* match0,
                                   ax::Object* player1,
                                   int state2);  // -[GameKitHelper match:player:didChangeState:]
    void sendDataToAllPlayersLength(void* players0,
                                    unsigned int length1);  // -[GameKitHelper sendDataToAllPlayers:length:]
    void matchDidReceiveDataFromPlayer(ax::Object* match0,
                                       const ax::ValueMap& data1,
                                       ax::Object* player2);  // -[GameKitHelper match:didReceiveData:fromPlayer:]
    ax::Object* getRootViewController();                      // -[GameKitHelper getRootViewController]
    void presentViewController(ax::Object* controller0);      // -[GameKitHelper presentViewController:]
    void dismissModalViewController();                        // -[GameKitHelper dismissModalViewController]
    void showLeaderboard();                                   // -[GameKitHelper showLeaderboard]
    void leaderboardViewControllerDidFinish(
        ax::Object* finish0);  // -[GameKitHelper leaderboardViewControllerDidFinish:]
    void showAchievements();   // -[GameKitHelper showAchievements]
    void achievementViewControllerDidFinish(
        ax::Object* finish0);                              // -[GameKitHelper achievementViewControllerDidFinish:]
    void showMatchmakerWithInvite(ax::Object* invite0);    // -[GameKitHelper showMatchmakerWithInvite:]
    void showMatchmakerWithRequest(ax::Object* request0);  // -[GameKitHelper showMatchmakerWithRequest:]
    void matchmakerViewControllerWasCancelled(
        ax::Object* cancelled0);  // -[GameKitHelper matchmakerViewControllerWasCancelled:]
    void matchmakerViewControllerDidFailWithError(
        ax::Object* controller0,
        ax::Object* error1);  // -[GameKitHelper matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerDidFindMatch(
        ax::Object* controller0,
        ax::Object* match1);                    // -[GameKitHelper matchmakerViewController:didFindMatch:]
    int delegate() const { return _delegate; }  // PORT: -[GameKitHelper delegate] (generated)
    void setDelegate(int v) { _delegate = v; }  // PORT: -[GameKitHelper setDelegate:] (generated)
    bool isGameCenterAvailable() const
    {
        return _isGameCenterAvailable;
    }  // PORT: -[GameKitHelper isGameCenterAvailable] (generated)
    void* /*NSError*/ lastError() const { return _lastError; }  // PORT: -[GameKitHelper lastError] (generated)
    ax::ValueMap& achievements() { return _achievements; }      // PORT: -[GameKitHelper achievements] (generated)
    const ax::ValueMap& achievements() const { return _achievements; }
    void* /*GKMatch*/ currentMatch() const { return _currentMatch; }  // PORT: -[GameKitHelper currentMatch] (generated)
    bool matchStarted() const { return _matchStarted; }               // PORT: -[GameKitHelper matchStarted] (generated)
    static ax::Object* alloc();                                       // +[GameKitHelper alloc]
    static GameKitHelper* sharedGameKitHelper();                      // +[GameKitHelper sharedGameKitHelper]

protected:
    int _delegate{};                     // 0x4
    bool _isGameCenterAvailable{};       // 0x8
    void* /*NSError*/ _lastError{};      // 0xc
    ax::ValueMap _achievements{};        // 0x10
    ax::ValueMap _cachedAchievements{};  // 0x14
    void* /*GKMatch*/ _currentMatch{};   // 0x18
    bool _matchStarted{};                // 0x1c
};
}  // namespace mm
