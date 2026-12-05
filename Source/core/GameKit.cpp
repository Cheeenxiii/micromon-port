#include "core/GameKit.h"

namespace mm::gamekit
{
namespace
{
// Keeps an ax::Object delegate alive until a delayed callback ran, as a presented view controller holds on
// to the screen that presented it.
void laterWith(ax::Object* object, std::function<void()> fn)
{
    if (object)
        object->retain();
    offline::later([object, fn = std::move(fn)] {
        fn();
        if (object)
            object->release();
    });
}
}  // namespace

LocalPlayer* LocalPlayer::localPlayer()
{
    static LocalPlayer player;
    return &player;
}

void LocalPlayer::setAuthenticateHandler(std::function<void(void*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void LocalPlayer::authenticateWithCompletionHandler(std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void LocalPlayer::loadFriendsWithCompletionHandler(
    std::function<void(const std::vector<std::string>*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void LocalPlayer::setDefaultLeaderboardCategoryID(const std::string&, std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void LocalPlayer::loadDefaultLeaderboardCategoryIDWithCompletionHandler(
    std::function<void(const std::string*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void LocalPlayer::loadDefaultLeaderboardIdentifierWithCompletionHandler(
    std::function<void(const std::string*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void loadPlayersForIdentifiers(const std::vector<std::string>&,
                               std::function<void(const std::vector<Player>*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void Leaderboard::loadScoresWithCompletionHandler(
    std::function<void(const std::vector<int64_t>*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

Matchmaker* Matchmaker::sharedMatchmaker()
{
    static Matchmaker matchmaker;
    return &matchmaker;
}

void Matchmaker::findMatchForRequest(const MatchRequest&, std::function<void(Match*, offline::Error*)> handler)
{
    if (!handler)
        return;
    const unsigned generation = _generation;
    offline::later([this, generation, handler = std::move(handler)] {
        if (generation == _generation)
            handler(nullptr, offline::gameKitError());
    });
}

void Matchmaker::matchForInvite(Invite*, std::function<void(Match*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void Matchmaker::addPlayersToMatch(Match*, const MatchRequest&, std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void Matchmaker::queryActivityWithCompletionHandler(std::function<void(int, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(0, offline::gameKitError()); });
}

void Matchmaker::cancel()
{
    ++_generation;
}

void reportScore(int64_t, const std::string&, std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void reportAchievement(const Achievement&, std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void loadAchievements(std::function<void(const std::vector<Achievement>*, offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(nullptr, offline::gameKitError()); });
}

void resetAchievements(std::function<void(offline::Error*)> handler)
{
    if (handler)
        offline::later([handler = std::move(handler)] { handler(offline::gameKitError()); });
}

void presentLeaderboardViewController(LeaderboardViewControllerDelegate* delegate)
{
    if (!delegate)
        return;
    laterWith(dynamic_cast<ax::Object*>(delegate), [delegate] { delegate->leaderboardViewControllerDidFinish(); });
}

void presentAchievementViewController(AchievementViewControllerDelegate* delegate)
{
    if (!delegate)
        return;
    laterWith(dynamic_cast<ax::Object*>(delegate), [delegate] { delegate->achievementViewControllerDidFinish(); });
}

void presentGameCenterViewController(GameCenterControllerDelegate* delegate)
{
    if (!delegate)
        return;
    laterWith(dynamic_cast<ax::Object*>(delegate), [delegate] { delegate->gameCenterViewControllerDidFinish(); });
}

void presentMatchmakerViewController(MatchmakerViewControllerDelegate* delegate)
{
    if (!delegate)
        return;
    laterWith(dynamic_cast<ax::Object*>(delegate),
              [delegate] { delegate->matchmakerViewControllerDidFailWithError(offline::gameKitError()); });
}
}  // namespace mm::gamekit
