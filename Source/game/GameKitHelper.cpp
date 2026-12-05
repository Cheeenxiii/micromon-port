#include "game/GameKitHelper.h"

using namespace ax;

namespace mm
{
namespace
{
GameKitHelper* instanceOfGameKitHelper = nullptr;

// NSHomeDirectory()/CachedAchievements.archive. The port keeps the cached achievements as a plist of
// identifier → percent complete.
std::string cachedAchievementsPath()
{
    return FileUtils::getInstance()->getWritablePath() + "CachedAchievements.archive";
}
}  // namespace

// PORT: -[GameKitHelper init]  @ 0x00197454
bool GameKitHelper::init()
{
    // GKLocalPlayer exists and the system is iOS 4.1 or later.
    _isGameCenterAvailable = true;
    // (NSLog "GameCenter available = %@" dropped)
    registerForLocalPlayerAuthChange();
    initCachedAchievements();
    return true;
}

// PORT: -[GameKitHelper dealloc]  @ 0x00197548
GameKitHelper::~GameKitHelper()
{
    if (instanceOfGameKitHelper == this)
        instanceOfGameKitHelper = nullptr;
    AX_SAFE_RELEASE(_lastError);
    saveCachedAchievements();
    AX_SAFE_RELEASE(_currentMatch);
}

// PORT: -[GameKitHelper setLastError:]  @ 0x00197628
void GameKitHelper::setLastError(offline::Error* error)
{
    AX_SAFE_RELEASE(_lastError);
    _lastError = error;
    AX_SAFE_RETAIN(_lastError);
    // (NSLog "GameKitHelper ERROR: %@" with the error's userInfo dropped)
}

// PORT: -[GameKitHelper authenticateLocalPlayer]  @ 0x0019769c
void GameKitHelper::authenticateLocalPlayer()
{
    if (!_isGameCenterAvailable)
        return;
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (localPlayer->isAuthenticated())
        return;
    localPlayer->authenticateWithCompletionHandler([this](offline::Error* error) {
        setLastError(error);
        if (error)
            return;
        initMatchInvitationHandler();
        reportCachedAchievements();
        loadAchievements();
    });
}

// PORT: -[GameKitHelper onLocalPlayerAuthenticationChanged]  @ 0x001977a4
void GameKitHelper::onLocalPlayerAuthenticationChanged()
{
    if (_delegate)
        _delegate->onLocalPlayerAuthenticationChanged();
}

// PORT: -[GameKitHelper registerForLocalPlayerAuthChange]  @ 0x001977c4
void GameKitHelper::registerForLocalPlayerAuthChange()
{
    // The original observes GKPlayerAuthenticationDidChangeNotificationName with
    // onLocalPlayerAuthenticationChanged. Offline the player's authentication never changes.
}

// PORT: -[GameKitHelper getLocalPlayerFriends]  @ 0x00197834
void GameKitHelper::getLocalPlayerFriends()
{
    if (!_isGameCenterAvailable)
        return;
    auto* localPlayer = gamekit::LocalPlayer::localPlayer();
    if (!localPlayer->isAuthenticated())
        return;
    localPlayer->loadFriendsWithCompletionHandler(
        [this](const std::vector<std::string>* friends, offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onFriendListReceived(friends);
    });
}

// PORT: -[GameKitHelper getPlayerInfo:]  @ 0x00197920
void GameKitHelper::getPlayerInfo(const std::vector<std::string>& playerIDs)
{
    if (!_isGameCenterAvailable || playerIDs.empty())
        return;
    gamekit::loadPlayersForIdentifiers(playerIDs,
                                       [this](const std::vector<gamekit::Player>* players, offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onPlayerInfoReceived(players);
    });
}

// PORT: -[GameKitHelper submitScore:category:]  @ 0x001979fc
void GameKitHelper::submitScoreCategory(int64_t score, const std::string& category)
{
    if (!_isGameCenterAvailable)
        return;
    // GKScore's value is set from the score truncated to 32 bits.
    gamekit::reportScore(int(score), category, [this](offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onScoresSubmitted(error == nullptr);
    });
}

// PORT: -[GameKitHelper retrieveScoresForPlayers:category:range:playerScope:timeScope:]  @ 0x00197b20
void GameKitHelper::retrieveScoresForPlayersCategoryRangePlayerScopeTimeScope(const std::vector<std::string>& playerIDs,
                                                                              const std::string& category,
                                                                              int rangeLocation,
                                                                              int rangeLength,
                                                                              int playerScope,
                                                                              int timeScope)
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Leaderboard leaderboard;
    if (playerIDs.empty())
        leaderboard.setPlayerScope(playerScope);
    else
        leaderboard = gamekit::Leaderboard(playerIDs);
    leaderboard.setTimeScope(timeScope);
    leaderboard.setCategory(category);
    leaderboard.setRange(rangeLocation, rangeLength);
    leaderboard.loadScoresWithCompletionHandler([this](const std::vector<int64_t>* scores, offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onScoresReceived(scores);
    });
}

// PORT: -[GameKitHelper retrieveTopTenAllTimeGlobalScores]  @ 0x00197cc4
void GameKitHelper::retrieveTopTenAllTimeGlobalScores()
{
    retrieveScoresForPlayersCategoryRangePlayerScopeTimeScope({}, "", 1, 10, 0, 2);
}

// PORT: -[GameKitHelper loadAchievements]  @ 0x00197cfc
void GameKitHelper::loadAchievements()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::loadAchievements([this](const std::vector<gamekit::Achievement>* loaded, offline::Error* error) {
        setLastError(error);
        _achievements.clear();
        if (loaded)
            for (const auto& achievement : *loaded)
                _achievements[achievement.identifier] = achievement;
        if (_delegate)
            _delegate->onAchievementsLoaded(_achievements);
    });
}

// PORT: -[GameKitHelper getAchievementByID:]  @ 0x00197eec
gamekit::Achievement* GameKitHelper::getAchievementByID(const std::string& identifier)
{
    if (!_isGameCenterAvailable)
        return nullptr;
    auto it = _achievements.find(identifier);
    if (it == _achievements.end())
        it = _achievements.emplace(identifier, gamekit::Achievement{identifier, 0.0}).first;
    return &it->second;
}

// PORT: -[GameKitHelper reportAchievementWithID:percentComplete:]  @ 0x00197fcc
void GameKitHelper::reportAchievementWithIDPercentComplete(const std::string& identifier, float percentComplete)
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Achievement* achievement = getAchievementByID(identifier);
    if (!achievement || !(achievement->percentComplete < double(percentComplete)))
        return;
    achievement->percentComplete  = percentComplete;
    gamekit::Achievement reported = *achievement;
    gamekit::reportAchievement(reported, [this, reported](offline::Error* error) {
        setLastError(error);
        // An achievement that couldn't be reported is cached and reported again after the next sign-in.
        if (error)
            cacheAchievement(reported);
        if (_delegate)
            _delegate->onAchievementReported(reported);
    });
}

// PORT: -[GameKitHelper resetAchievements]  @ 0x00198130
void GameKitHelper::resetAchievements()
{
    if (!_isGameCenterAvailable)
        return;
    _achievements.clear();
    _cachedAchievements.clear();
    gamekit::resetAchievements([this](offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onResetAchievements(error == nullptr);
    });
}

// PORT: -[GameKitHelper reportCachedAchievements]  @ 0x00198230
void GameKitHelper::reportCachedAchievements()
{
    if (!_isGameCenterAvailable || _cachedAchievements.empty())
        return;
    for (const auto& [identifier, achievement] : _cachedAchievements)
    {
        gamekit::reportAchievement(achievement, [this, achievement](offline::Error* error) {
            if (!error)
                uncacheAchievement(achievement);
        });
    }
}

// PORT: -[GameKitHelper initCachedAchievements]  @ 0x001983c4
void GameKitHelper::initCachedAchievements()
{
    _cachedAchievements.clear();
    ValueMap saved = FileUtils::getInstance()->getValueMapFromFile(cachedAchievementsPath());
    for (const auto& [identifier, percent] : saved)
        _cachedAchievements[identifier] = gamekit::Achievement{identifier, percent.asDouble()};
}

// PORT: -[GameKitHelper saveCachedAchievements]  @ 0x00198490
void GameKitHelper::saveCachedAchievements()
{
    ValueMap saved;
    for (const auto& [identifier, achievement] : _cachedAchievements)
        saved[identifier] = achievement.percentComplete;
    FileUtils::getInstance()->writeValueMapToFile(saved, cachedAchievementsPath());
}

// PORT: -[GameKitHelper cacheAchievement:]  @ 0x001984e8
void GameKitHelper::cacheAchievement(const gamekit::Achievement& achievement)
{
    _cachedAchievements[achievement.identifier] = achievement;
    saveCachedAchievements();
}

// PORT: -[GameKitHelper uncacheAchievement:]  @ 0x0019853c
void GameKitHelper::uncacheAchievement(const gamekit::Achievement& achievement)
{
    _cachedAchievements.erase(achievement.identifier);
    saveCachedAchievements();
}

// PORT: -[GameKitHelper disconnectCurrentMatch]  @ 0x0019858c
void GameKitHelper::disconnectCurrentMatch()
{
    if (!_currentMatch)
        return;
    _currentMatch->disconnect();
    _currentMatch->setDelegate(nullptr);
    _currentMatch->release();
    _currentMatch = nullptr;
}

// PORT: -[GameKitHelper setCurrentMatch:]  @ 0x001985dc
void GameKitHelper::setCurrentMatch(gamekit::Match* match)
{
    if (_currentMatch == match)
        return;
    disconnectCurrentMatch();
    _currentMatch = match;
    AX_SAFE_RETAIN(_currentMatch);
    if (_currentMatch)
        _currentMatch->setDelegate(this);
}

// PORT: -[GameKitHelper initMatchInvitationHandler]  @ 0x0019864c
void GameKitHelper::initMatchInvitationHandler()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Matchmaker::sharedMatchmaker()->setInviteHandler(
        [this](gamekit::Invite* acceptedInvite, const ValueVector& playersToInvite) {
        disconnectCurrentMatch();
        if (acceptedInvite)
        {
            showMatchmakerWithInvite(acceptedInvite);
            return;
        }
        if (playersToInvite.empty())
            return;
        gamekit::MatchRequest request;
        request.minPlayers = 2;
        request.maxPlayers = 4;
        for (const auto& id : playersToInvite)
            request.playersToInvite.push_back(id.asString());
        showMatchmakerWithRequest(request);
    });
}

// PORT: -[GameKitHelper findMatchForRequest:]  @ 0x001987a8
void GameKitHelper::findMatchForRequest(const gamekit::MatchRequest& request)
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Matchmaker::sharedMatchmaker()->findMatchForRequest(request,
                                                                 [this](gamekit::Match* match, offline::Error* error) {
        setLastError(error);
        if (!match)
            return;
        setCurrentMatch(match);
        if (_delegate)
            _delegate->onMatchFound(match);
    });
}

// PORT: -[GameKitHelper addPlayersToMatch:]  @ 0x0019889c
void GameKitHelper::addPlayersToMatch(const gamekit::MatchRequest& request)
{
    if (!_isGameCenterAvailable || !_currentMatch)
        return;
    gamekit::Matchmaker::sharedMatchmaker()->addPlayersToMatch(_currentMatch, request, [this](offline::Error* error) {
        setLastError(error);
        if (_delegate)
            _delegate->onPlayersAddedToMatch(error == nullptr);
    });
}

// PORT: -[GameKitHelper cancelMatchmakingRequest]  @ 0x00198990
void GameKitHelper::cancelMatchmakingRequest()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Matchmaker::sharedMatchmaker()->cancel();
}

// PORT: -[GameKitHelper queryMatchmakingActivity]  @ 0x001989d8
void GameKitHelper::queryMatchmakingActivity()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::Matchmaker::sharedMatchmaker()->queryActivityWithCompletionHandler(
        [this](int activity, offline::Error* error) {
        setLastError(error);
        if (error)
            return;
        if (_delegate)
            _delegate->onReceivedMatchmakingActivity(activity);
    });
}

// PORT: -[GameKitHelper match:player:didChangeState:]  @ 0x00198ab4
void GameKitHelper::matchPlayerDidChangeState(gamekit::Match* match, const std::string& playerID, int state)
{
    if (_delegate)
    {
        if (state == 1)  // GKPlayerStateConnected
            _delegate->onPlayerConnected(playerID);
        else if (state == 2)  // GKPlayerStateDisconnected
            _delegate->onPlayerDisconnected(playerID);
    }
    if (_matchStarted)
        return;
    if (match->expectedPlayerCount() == 0)
    {
        _matchStarted = true;
        if (_delegate)
            _delegate->onStartMatch();
    }
}

// PORT: -[GameKitHelper sendDataToAllPlayers:length:]  @ 0x00198b4c
void GameKitHelper::sendDataToAllPlayersLength(const void* data, unsigned int length)
{
    if (!_isGameCenterAvailable)
        return;
    // GKMatchSendDataUnreliable (1). Messaging a nil match leaves the error nil.
    offline::Error* error = nullptr;
    if (_currentMatch)
        error = _currentMatch->sendDataToAllPlayers(std::string(static_cast<const char*>(data), length), 1);
    setLastError(error);
}

// PORT: -[GameKitHelper match:didReceiveData:fromPlayer:]  @ 0x00198bc4
void GameKitHelper::matchDidReceiveDataFromPlayer(gamekit::Match* match,
                                                  const std::string& data,
                                                  const std::string& playerID)
{
    if (_delegate)
        _delegate->onReceivedData(data, playerID);
}

// PORT: -[GameKitHelper getRootViewController]  @ 0x00198bec
void* GameKitHelper::getRootViewController()
{
    // [UIApplication sharedApplication].keyWindow.rootViewController: the port has no view controllers.
    return nullptr;
}

// PORT: -[GameKitHelper presentViewController:]  @ 0x00198c30
// [[self getRootViewController] presentModalViewController:animated:YES]; the gamekit present* functions
// stand for it.

// PORT: -[GameKitHelper dismissModalViewController]  @ 0x00198c60
void GameKitHelper::dismissModalViewController()
{
    // [[self getRootViewController] dismissModalViewControllerAnimated:YES]
}

// PORT: -[GameKitHelper showLeaderboard]  @ 0x00198c8c
void GameKitHelper::showLeaderboard()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::presentLeaderboardViewController(this);
}

// PORT: -[GameKitHelper leaderboardViewControllerDidFinish:]  @ 0x00198d18
void GameKitHelper::leaderboardViewControllerDidFinish()
{
    dismissModalViewController();
}

// PORT: -[GameKitHelper showAchievements]  @ 0x00198d28
void GameKitHelper::showAchievements()
{
    if (!_isGameCenterAvailable)
        return;
    gamekit::presentAchievementViewController(this);
}

// PORT: -[GameKitHelper achievementViewControllerDidFinish:]  @ 0x00198db4
void GameKitHelper::achievementViewControllerDidFinish()
{
    dismissModalViewController();
}

// PORT: -[GameKitHelper showMatchmakerWithInvite:]  @ 0x00198dc4
void GameKitHelper::showMatchmakerWithInvite(gamekit::Invite* invite)
{
    gamekit::presentMatchmakerViewController(this);
}

// PORT: -[GameKitHelper showMatchmakerWithRequest:]  @ 0x00198e40
void GameKitHelper::showMatchmakerWithRequest(const gamekit::MatchRequest& request)
{
    gamekit::presentMatchmakerViewController(this);
}

// PORT: -[GameKitHelper matchmakerViewControllerWasCancelled:]  @ 0x00198ebc
void GameKitHelper::matchmakerViewControllerWasCancelled()
{
    dismissModalViewController();
    if (_delegate)
        _delegate->onMatchmakingViewDismissed();
}

// PORT: -[GameKitHelper matchmakerViewController:didFailWithError:]  @ 0x00198ef8
void GameKitHelper::matchmakerViewControllerDidFailWithError(offline::Error* error)
{
    dismissModalViewController();
    setLastError(error);
    if (_delegate)
        _delegate->onMatchmakingViewError();
}

// PORT: -[GameKitHelper matchmakerViewController:didFindMatch:]  @ 0x00198f48
void GameKitHelper::matchmakerViewControllerDidFindMatch(gamekit::Match* match)
{
    dismissModalViewController();
    setCurrentMatch(match);
    if (_delegate)
        _delegate->onMatchFound(match);
}

// PORT: +[GameKitHelper sharedGameKitHelper]  @ 0x00197368
GameKitHelper* GameKitHelper::sharedGameKitHelper()
{
    // +alloc stores (and retains) the new instance before -init runs.
    if (!instanceOfGameKitHelper)
    {
        instanceOfGameKitHelper = new GameKitHelper();
        instanceOfGameKitHelper->init();
    }
    return instanceOfGameKitHelper;
}

}  // namespace mm
