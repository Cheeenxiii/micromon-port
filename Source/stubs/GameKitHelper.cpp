#include "stubs/GameKitHelper.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[GameKitHelper init]
bool GameKitHelper::init()
{
    return {};
}

// STUB (online feature): -[GameKitHelper setLastError:]
void GameKitHelper::setLastError(ax::Object* error0) {}

// STUB (online feature): -[GameKitHelper authenticateLocalPlayer]
void GameKitHelper::authenticateLocalPlayer() {}

// STUB (online feature): -[GameKitHelper onLocalPlayerAuthenticationChanged]
void GameKitHelper::onLocalPlayerAuthenticationChanged() {}

// STUB (online feature): -[GameKitHelper registerForLocalPlayerAuthChange]
void GameKitHelper::registerForLocalPlayerAuthChange() {}

// STUB (online feature): -[GameKitHelper getLocalPlayerFriends]
void GameKitHelper::getLocalPlayerFriends() {}

// STUB (online feature): -[GameKitHelper getPlayerInfo:]
void GameKitHelper::getPlayerInfo(const ax::ValueMap& info0) {}

// STUB (online feature): -[GameKitHelper submitScore:category:]
void GameKitHelper::submitScoreCategory(int64_t score0, const std::string& category1) {}

// STUB (online feature): -[GameKitHelper retrieveScoresForPlayers:category:range:playerScope:timeScope:]
void GameKitHelper::retrieveScoresForPlayersCategoryRangePlayerScopeTimeScope(ax::Object* players0,
                                                                              const std::string& category1,
                                                                              ax::Value /*struct*/ range2,
                                                                              int scope3,
                                                                              int scope4)
{}

// STUB (online feature): -[GameKitHelper retrieveTopTenAllTimeGlobalScores]
void GameKitHelper::retrieveTopTenAllTimeGlobalScores() {}

// STUB (online feature): -[GameKitHelper loadAchievements]
void GameKitHelper::loadAchievements() {}

// STUB (online feature): -[GameKitHelper getAchievementByID:]
std::string GameKitHelper::getAchievementByID(const std::string& id0)
{
    return {};
}

// STUB (online feature): -[GameKitHelper reportAchievementWithID:percentComplete:]
void GameKitHelper::reportAchievementWithIDPercentComplete(const std::string& id0, float complete1) {}

// STUB (online feature): -[GameKitHelper resetAchievements]
void GameKitHelper::resetAchievements() {}

// STUB (online feature): -[GameKitHelper reportCachedAchievements]
void GameKitHelper::reportCachedAchievements() {}

// STUB (online feature): -[GameKitHelper initCachedAchievements]
bool GameKitHelper::initCachedAchievements()
{
    return {};
}

// STUB (online feature): -[GameKitHelper saveCachedAchievements]
void GameKitHelper::saveCachedAchievements() {}

// STUB (online feature): -[GameKitHelper cacheAchievement:]
void GameKitHelper::cacheAchievement(ax::Object* achievement0) {}

// STUB (online feature): -[GameKitHelper uncacheAchievement:]
void GameKitHelper::uncacheAchievement(ax::Object* achievement0) {}

// STUB (online feature): -[GameKitHelper disconnectCurrentMatch]
void GameKitHelper::disconnectCurrentMatch() {}

// STUB (online feature): -[GameKitHelper setCurrentMatch:]
void GameKitHelper::setCurrentMatch(ax::Object* match0) {}

// STUB (online feature): -[GameKitHelper initMatchInvitationHandler]
bool GameKitHelper::initMatchInvitationHandler()
{
    return {};
}

// STUB (online feature): -[GameKitHelper findMatchForRequest:]
void GameKitHelper::findMatchForRequest(ax::Object* request0) {}

// STUB (online feature): -[GameKitHelper addPlayersToMatch:]
void GameKitHelper::addPlayersToMatch(ax::Object* match0) {}

// STUB (online feature): -[GameKitHelper cancelMatchmakingRequest]
void GameKitHelper::cancelMatchmakingRequest() {}

// STUB (online feature): -[GameKitHelper queryMatchmakingActivity]
void GameKitHelper::queryMatchmakingActivity() {}

// STUB (online feature): -[GameKitHelper match:player:didChangeState:]
void GameKitHelper::matchPlayerDidChangeState(ax::Object* match0, ax::Object* player1, int state2) {}

// STUB (online feature): -[GameKitHelper sendDataToAllPlayers:length:]
void GameKitHelper::sendDataToAllPlayersLength(void* players0, unsigned int length1) {}

// STUB (online feature): -[GameKitHelper match:didReceiveData:fromPlayer:]
void GameKitHelper::matchDidReceiveDataFromPlayer(ax::Object* match0, const ax::ValueMap& data1, ax::Object* player2) {}

// STUB (online feature): -[GameKitHelper getRootViewController]
ax::Object* GameKitHelper::getRootViewController()
{
    return nullptr;
}

// STUB (online feature): -[GameKitHelper presentViewController:]
void GameKitHelper::presentViewController(ax::Object* controller0) {}

// STUB (online feature): -[GameKitHelper dismissModalViewController]
void GameKitHelper::dismissModalViewController() {}

// STUB (online feature): -[GameKitHelper showLeaderboard]
void GameKitHelper::showLeaderboard() {}

// STUB (online feature): -[GameKitHelper leaderboardViewControllerDidFinish:]
void GameKitHelper::leaderboardViewControllerDidFinish(ax::Object* finish0) {}

// STUB (online feature): -[GameKitHelper showAchievements]
void GameKitHelper::showAchievements() {}

// STUB (online feature): -[GameKitHelper achievementViewControllerDidFinish:]
void GameKitHelper::achievementViewControllerDidFinish(ax::Object* finish0) {}

// STUB (online feature): -[GameKitHelper showMatchmakerWithInvite:]
void GameKitHelper::showMatchmakerWithInvite(ax::Object* invite0) {}

// STUB (online feature): -[GameKitHelper showMatchmakerWithRequest:]
void GameKitHelper::showMatchmakerWithRequest(ax::Object* request0) {}

// STUB (online feature): -[GameKitHelper matchmakerViewControllerWasCancelled:]
void GameKitHelper::matchmakerViewControllerWasCancelled(ax::Object* cancelled0) {}

// STUB (online feature): -[GameKitHelper matchmakerViewController:didFailWithError:]
void GameKitHelper::matchmakerViewControllerDidFailWithError(ax::Object* controller0, ax::Object* error1) {}

// STUB (online feature): -[GameKitHelper matchmakerViewController:didFindMatch:]
void GameKitHelper::matchmakerViewControllerDidFindMatch(ax::Object* controller0, ax::Object* match1) {}

// STUB (online feature): +[GameKitHelper alloc]
ax::Object* GameKitHelper::alloc()
{
    return nullptr;
}

// STUB (online feature): +[GameKitHelper sharedGameKitHelper]
GameKitHelper* GameKitHelper::sharedGameKitHelper()
{
    return nullptr;
}

}  // namespace mm
