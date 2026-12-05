#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "axmol.h"
#include "core/Offline.h"

// The GameKit classes the game talks to, as GameKit behaves on an iPhone that can't reach Game Center:
// the local player is never authenticated and has no player ID, every request that takes a completion
// handler gets an error on the next frame, and no invitation or match ever arrives.
namespace mm::gamekit
{
// GKInvite. None is ever received.
class Invite : public ax::Object
{};

class Match;

// GKMatchDelegate.
class MatchDelegate
{
public:
    virtual ~MatchDelegate() = default;
    virtual void matchDidReceiveDataFromPlayer(Match* match, const std::string& data, const std::string& playerID) {}
    virtual void matchPlayerDidChangeState(Match* match, const std::string& playerID, int state) {}
    virtual void matchConnectionWithPlayerFailedWithError(Match* match,
                                                          const std::string& playerID,
                                                          offline::Error* error)
    {}
    virtual void matchDidFailWithError(Match* match, offline::Error* error) {}
};

// GKMatch. None is ever found.
class Match : public ax::Object
{
public:
    const std::vector<std::string>& playerIDs() const { return _playerIDs; }
    unsigned expectedPlayerCount() const { return 0; }
    MatchDelegate* delegate() const { return _delegate; }
    void setDelegate(MatchDelegate* delegate) { _delegate = delegate; }
    void disconnect() {}
    // sendDataToAllPlayers:withDataMode:error:. Returns the error, or null when the data was sent.
    offline::Error* sendDataToAllPlayers(const std::string& data, int dataMode) { return offline::gameKitError(); }

private:
    std::vector<std::string> _playerIDs;
    MatchDelegate* _delegate{nullptr};
};

// GKMatchRequest.
struct MatchRequest
{
    int minPlayers{2};
    int maxPlayers{4};
    int defaultNumberOfPlayers{0};
    int playerGroup{0};
    std::vector<std::string> playersToInvite;
    std::string inviteMessage;
    // Told each invitee's answer (GKInviteeResponse).
    std::function<void(const std::string& playerID, int response)> inviteeResponseHandler;
};

// What a GKAchievement gives the game.
struct Achievement
{
    std::string identifier;
    double percentComplete{0.0};
};

// What a GKPlayer gives the game.
struct Player
{
    std::string playerID;
    std::string alias;
};

// GKLocalPlayer.
class LocalPlayer
{
public:
    static LocalPlayer* localPlayer();

    bool isAuthenticated() const { return false; }
    const std::string& playerID() const { return _playerID; }  // nil
    const std::string& alias() const { return _alias; }        // nil

    // setAuthenticateHandler: (iOS 6 and later). GameKit calls it with no sign-in view controller and an error.
    void setAuthenticateHandler(std::function<void(void* viewController, offline::Error* error)> handler);
    // authenticateWithCompletionHandler: (before iOS 6). The handler may be empty.
    void authenticateWithCompletionHandler(std::function<void(offline::Error* error)> handler);
    void loadFriendsWithCompletionHandler(
        std::function<void(const std::vector<std::string>* friendIDs, offline::Error* error)> handler);
    void setDefaultLeaderboardCategoryID(const std::string& category,
                                         std::function<void(offline::Error* error)> handler);
    void loadDefaultLeaderboardCategoryIDWithCompletionHandler(
        std::function<void(const std::string* category, offline::Error* error)> handler);
    void loadDefaultLeaderboardIdentifierWithCompletionHandler(
        std::function<void(const std::string* identifier, offline::Error* error)> handler);

private:
    std::string _playerID;
    std::string _alias;
};

// +[GKPlayer loadPlayersForIdentifiers:withCompletionHandler:]
void loadPlayersForIdentifiers(const std::vector<std::string>& identifiers,
                               std::function<void(const std::vector<Player>* players, offline::Error* error)> handler);

// GKLeaderboard. Only the scores' values are used by the game.
class Leaderboard
{
public:
    Leaderboard() = default;
    explicit Leaderboard(std::vector<std::string> playerIDs) : _playerIDs(std::move(playerIDs)) {}

    void setPlayerScope(int scope) { _playerScope = scope; }

    void setTimeScope(int scope) { _timeScope = scope; }
    // setCategory: before iOS 7, setIdentifier: after.
    void setCategory(const std::string& category) { _category = category; }
    void setRange(int location, int length)
    {
        _rangeLocation = location;
        _rangeLength   = length;
    }
    void loadScoresWithCompletionHandler(
        std::function<void(const std::vector<int64_t>* scores, offline::Error* error)> handler);

private:
    std::vector<std::string> _playerIDs;
    int _playerScope{0};
    int _timeScope{1};
    std::string _category;
    int _rangeLocation{1};
    int _rangeLength{25};
};

// GKMatchmaker. The invite handler is kept but never called.
class Matchmaker
{
public:
    using InviteHandler = std::function<void(Invite* acceptedInvite, const ax::ValueVector& playersToInvite)>;

    static Matchmaker* sharedMatchmaker();
    void setInviteHandler(InviteHandler handler) { _inviteHandler = std::move(handler); }
    void findMatchForRequest(const MatchRequest& request,
                             std::function<void(Match* match, offline::Error* error)> handler);
    void matchForInvite(Invite* invite, std::function<void(Match* match, offline::Error* error)> handler);
    void addPlayersToMatch(Match* match,
                           const MatchRequest& request,
                           std::function<void(offline::Error* error)> handler);
    void queryActivityWithCompletionHandler(std::function<void(int activity, offline::Error* error)> handler);
    // Cancels a pending findMatchForRequest: its handler is not called.
    void cancel();

private:
    InviteHandler _inviteHandler;
    unsigned _generation{0};
};

// [GKScore reportScoreWithCompletionHandler:] for a score in a leaderboard category.
void reportScore(int64_t value, const std::string& category, std::function<void(offline::Error* error)> handler);
// [GKAchievement reportAchievementWithCompletionHandler:]
void reportAchievement(const Achievement& achievement, std::function<void(offline::Error* error)> handler);
// +[GKAchievement loadAchievementsWithCompletionHandler:]
void loadAchievements(std::function<void(const std::vector<Achievement>* achievements, offline::Error* error)> handler);
// +[GKAchievement resetAchievementsWithCompletionHandler:]
void resetAchievements(std::function<void(offline::Error* error)> handler);

// GKGameCenterControllerDelegate. The Game Center view controller can't be shown in the port: presenting it
// calls gameCenterViewControllerDidFinish on the next frame, as when the player closes it.
class GameCenterControllerDelegate
{
public:
    virtual ~GameCenterControllerDelegate()          = default;
    virtual void gameCenterViewControllerDidFinish() = 0;
};

// GKMatchmakerViewControllerDelegate. The matchmaker view controller can't be shown in the port:
// presenting it fails on the next frame with Game Center's error, as it does offline.
class MatchmakerViewControllerDelegate
{
public:
    virtual ~MatchmakerViewControllerDelegate() = default;
    virtual void matchmakerViewControllerWasCancelled() {}
    virtual void matchmakerViewControllerDidFailWithError(offline::Error* error) {}
    virtual void matchmakerViewControllerDidFindMatch(Match* match) {}
};

// GKLeaderboardViewControllerDelegate and GKAchievementViewControllerDelegate. Presenting those view
// controllers finishes on the next frame, like the Game Center view controller.
class LeaderboardViewControllerDelegate
{
public:
    virtual ~LeaderboardViewControllerDelegate()      = default;
    virtual void leaderboardViewControllerDidFinish() = 0;
};

class AchievementViewControllerDelegate
{
public:
    virtual ~AchievementViewControllerDelegate()      = default;
    virtual void achievementViewControllerDidFinish() = 0;
};

void presentLeaderboardViewController(LeaderboardViewControllerDelegate* delegate);
void presentAchievementViewController(AchievementViewControllerDelegate* delegate);

// Presents a GKGameCenterViewController (see GameCenterControllerDelegate).
void presentGameCenterViewController(GameCenterControllerDelegate* delegate);
// Presents a GKMatchmakerViewController (see MatchmakerViewControllerDelegate).
void presentMatchmakerViewController(MatchmakerViewControllerDelegate* delegate);
}  // namespace mm::gamekit
