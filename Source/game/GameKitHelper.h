#pragma once

#include <map>

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
// GameKitHelperProtocol: what GameKitHelper reports to its delegate.
class GameKitHelperProtocol
{
public:
    virtual ~GameKitHelperProtocol() = default;
    virtual void onLocalPlayerAuthenticationChanged() {}
    virtual void onFriendListReceived(const std::vector<std::string>* friends) {}
    virtual void onPlayerInfoReceived(const std::vector<gamekit::Player>* players) {}
    virtual void onScoresSubmitted(bool success) {}
    virtual void onScoresReceived(const std::vector<int64_t>* scores) {}
    virtual void onAchievementReported(const gamekit::Achievement& achievement) {}
    virtual void onAchievementsLoaded(const std::map<std::string, gamekit::Achievement>& achievements) {}
    virtual void onResetAchievements(bool success) {}
    virtual void onMatchFound(gamekit::Match* match) {}
    virtual void onPlayersAddedToMatch(bool success) {}
    virtual void onReceivedMatchmakingActivity(int activity) {}
    virtual void onPlayerConnected(const std::string& playerID) {}
    virtual void onPlayerDisconnected(const std::string& playerID) {}
    virtual void onStartMatch() {}
    virtual void onReceivedData(const std::string& data, const std::string& playerID) {}
    virtual void onMatchmakingViewDismissed() {}
    virtual void onMatchmakingViewError() {}
};

// A general Game Center helper (sign-in, scores, achievements, matchmaking). Nothing in the game uses it:
// GKNexus does the game's Game Center work.
class GameKitHelper : public ax::Object,
                      public gamekit::MatchDelegate,
                      public gamekit::MatchmakerViewControllerDelegate,
                      public gamekit::LeaderboardViewControllerDelegate,
                      public gamekit::AchievementViewControllerDelegate
{
public:
    GameKitHelper() = default;
    ~GameKitHelper() override;

    bool init();                                // -[GameKitHelper init]
    void setLastError(offline::Error* error);   // -[GameKitHelper setLastError:]
    void authenticateLocalPlayer();             // -[GameKitHelper authenticateLocalPlayer]
    void onLocalPlayerAuthenticationChanged();  // -[GameKitHelper onLocalPlayerAuthenticationChanged]
    void registerForLocalPlayerAuthChange();    // -[GameKitHelper registerForLocalPlayerAuthChange]
    void getLocalPlayerFriends();               // -[GameKitHelper getLocalPlayerFriends]
    void getPlayerInfo(const std::vector<std::string>& playerIDs);         // -[GameKitHelper getPlayerInfo:]
    void submitScoreCategory(int64_t score, const std::string& category);  // -[GameKitHelper submitScore:category:]
    void retrieveScoresForPlayersCategoryRangePlayerScopeTimeScope(
        const std::vector<std::string>& playerIDs,
        const std::string& category,
        int rangeLocation,
        int rangeLength,
        int playerScope,
        int timeScope);  // -[GameKitHelper retrieveScoresForPlayers:category:range:playerScope:timeScope:]
    void retrieveTopTenAllTimeGlobalScores();  // -[GameKitHelper retrieveTopTenAllTimeGlobalScores]
    void loadAchievements();                   // -[GameKitHelper loadAchievements]
    gamekit::Achievement* getAchievementByID(const std::string& identifier);  // -[GameKitHelper getAchievementByID:]
    void reportAchievementWithIDPercentComplete(
        const std::string& identifier,
        float percentComplete);       // -[GameKitHelper reportAchievementWithID:percentComplete:]
    void resetAchievements();         // -[GameKitHelper resetAchievements]
    void reportCachedAchievements();  // -[GameKitHelper reportCachedAchievements]
    void initCachedAchievements();    // -[GameKitHelper initCachedAchievements]
    void saveCachedAchievements();    // -[GameKitHelper saveCachedAchievements]
    void cacheAchievement(const gamekit::Achievement& achievement);    // -[GameKitHelper cacheAchievement:]
    void uncacheAchievement(const gamekit::Achievement& achievement);  // -[GameKitHelper uncacheAchievement:]
    void disconnectCurrentMatch();                                     // -[GameKitHelper disconnectCurrentMatch]
    void setCurrentMatch(gamekit::Match* match);                       // -[GameKitHelper setCurrentMatch:]
    void initMatchInvitationHandler();                                 // -[GameKitHelper initMatchInvitationHandler]
    void findMatchForRequest(const gamekit::MatchRequest& request);    // -[GameKitHelper findMatchForRequest:]
    void addPlayersToMatch(const gamekit::MatchRequest& request);      // -[GameKitHelper addPlayersToMatch:]
    void cancelMatchmakingRequest();                                   // -[GameKitHelper cancelMatchmakingRequest]
    void queryMatchmakingActivity();                                   // -[GameKitHelper queryMatchmakingActivity]
    void matchPlayerDidChangeState(gamekit::Match* match,
                                   const std::string& playerID,
                                   int state) override;  // -[GameKitHelper match:player:didChangeState:]
    void sendDataToAllPlayersLength(const void* data,
                                    unsigned int length);  // -[GameKitHelper sendDataToAllPlayers:length:]
    void matchDidReceiveDataFromPlayer(
        gamekit::Match* match,
        const std::string& data,
        const std::string& playerID) override;               // -[GameKitHelper match:didReceiveData:fromPlayer:]
    void* getRootViewController();                           // -[GameKitHelper getRootViewController]
    void dismissModalViewController();                       // -[GameKitHelper dismissModalViewController]
    void showLeaderboard();                                  // -[GameKitHelper showLeaderboard]
    void leaderboardViewControllerDidFinish() override;      // -[GameKitHelper leaderboardViewControllerDidFinish:]
    void showAchievements();                                 // -[GameKitHelper showAchievements]
    void achievementViewControllerDidFinish() override;      // -[GameKitHelper achievementViewControllerDidFinish:]
    void showMatchmakerWithInvite(gamekit::Invite* invite);  // -[GameKitHelper showMatchmakerWithInvite:]
    void showMatchmakerWithRequest(
        const gamekit::MatchRequest& request);             // -[GameKitHelper showMatchmakerWithRequest:]
    void matchmakerViewControllerWasCancelled() override;  // -[GameKitHelper matchmakerViewControllerWasCancelled:]
    void matchmakerViewControllerDidFailWithError(
        offline::Error* error) override;  // -[GameKitHelper matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerDidFindMatch(
        gamekit::Match* match) override;  // -[GameKitHelper matchmakerViewController:didFindMatch:]
    GameKitHelperProtocol* delegate() const { return _delegate; }  // PORT: -[GameKitHelper delegate] (generated)
    void setDelegate(GameKitHelperProtocol* v) { _delegate = v; }  // PORT: -[GameKitHelper setDelegate:] (generated)
    bool isGameCenterAvailable() const
    {
        return _isGameCenterAvailable;
    }  // PORT: -[GameKitHelper isGameCenterAvailable] (generated)
    offline::Error* lastError() const { return _lastError; }  // PORT: -[GameKitHelper lastError] (generated)
    std::map<std::string, gamekit::Achievement>& achievements()
    {
        return _achievements;
    }  // PORT: -[GameKitHelper achievements] (generated)
    gamekit::Match* currentMatch() const { return _currentMatch; }  // PORT: -[GameKitHelper currentMatch] (generated)
    bool matchStarted() const { return _matchStarted; }             // PORT: -[GameKitHelper matchStarted] (generated)
    static GameKitHelper* sharedGameKitHelper();                    // +[GameKitHelper sharedGameKitHelper]

protected:
    GameKitHelperProtocol* _delegate{nullptr};                          // 0x4
    bool _isGameCenterAvailable{};                                      // 0x8
    offline::Error* _lastError{nullptr};                                // 0xc
    std::map<std::string, gamekit::Achievement> _achievements{};        // 0x10
    std::map<std::string, gamekit::Achievement> _cachedAchievements{};  // 0x14
    gamekit::Match* _currentMatch{nullptr};                             // 0x18
    bool _matchStarted{};                                               // 0x1c
};
}  // namespace mm
