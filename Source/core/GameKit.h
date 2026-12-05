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

// GKMatch. None is ever found.
class Match : public ax::Object
{
public:
    const std::vector<std::string>& playerIDs() const { return _playerIDs; }
    unsigned expectedPlayerCount() const { return 0; }

private:
    std::vector<std::string> _playerIDs;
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
    explicit Leaderboard(std::vector<std::string> playerIDs) : _playerIDs(std::move(playerIDs)) {}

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

private:
    InviteHandler _inviteHandler;
};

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

// Presents a GKGameCenterViewController (see GameCenterControllerDelegate).
void presentGameCenterViewController(GameCenterControllerDelegate* delegate);
// Presents a GKMatchmakerViewController (see MatchmakerViewControllerDelegate).
void presentMatchmakerViewController(MatchmakerViewControllerDelegate* delegate);
}  // namespace mm::gamekit
