#pragma once

#include <map>

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
// What GCHelper tells its delegate.
class GCHelperDelegate
{
public:
    virtual ~GCHelperDelegate() = default;
    virtual void matchStarted() {}
    virtual void matchEnded() {}
    virtual void matchDidReceiveDataFromPlayer(gamekit::Match* match,
                                               const std::string& data,
                                               const std::string& playerID)
    {}
    virtual void inviteReceived() {}
};

// A generic Game Center matchmaking helper. Nothing in the game uses it (GKNexus and GameKitHelper do the
// real work).
class GCHelper : public ax::Object, public gamekit::MatchmakerViewControllerDelegate, public gamekit::MatchDelegate
{
public:
    GCHelper() = default;
    ~GCHelper() override;

    bool isGameCenterAvailable();  // -[GCHelper isGameCenterAvailable]
    bool init();                   // -[GCHelper init]
    void authenticationChanged();  // -[GCHelper authenticationChanged]
    void lookupPlayers();          // -[GCHelper lookupPlayers]
    void authenticateLocalUser();  // -[GCHelper authenticateLocalUser]
    void findMatchWithMinPlayersMaxPlayersViewControllerDelegate(
        int minPlayers,
        int maxPlayers,
        void* viewController,
        GCHelperDelegate* delegate);  // -[GCHelper findMatchWithMinPlayers:maxPlayers:viewController:delegate:]
    void matchmakerViewControllerWasCancelled() override;  // -[GCHelper matchmakerViewControllerWasCancelled:]
    void matchmakerViewControllerDidFailWithError(
        offline::Error* error) override;  // -[GCHelper matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerDidFindMatch(
        gamekit::Match* match) override;  // -[GCHelper matchmakerViewController:didFindMatch:]
    void matchDidReceiveDataFromPlayer(
        gamekit::Match* match,
        const std::string& data,
        const std::string& playerID) override;  // -[GCHelper match:didReceiveData:fromPlayer:]
    void matchPlayerDidChangeState(gamekit::Match* match,
                                   const std::string& playerID,
                                   int state) override;  // -[GCHelper match:player:didChangeState:]
    void matchConnectionWithPlayerFailedWithError(
        gamekit::Match* match,
        const std::string& playerID,
        offline::Error* error) override;  // -[GCHelper match:connectionWithPlayerFailed:withError:]
    void matchDidFailWithError(gamekit::Match* match,
                               offline::Error* error) override;  // -[GCHelper match:didFailWithError:]
    bool gameCenterAvailable() const
    {
        return _gameCenterAvailable;
    }  // PORT: -[GCHelper gameCenterAvailable] (generated)
    void* presentingViewController() const
    {
        return _presentingViewController;
    }  // PORT: -[GCHelper presentingViewController] (generated)
    void setPresentingViewController(void* v)
    {
        _presentingViewController = v;
    }  // PORT: -[GCHelper setPresentingViewController:] (generated)
    gamekit::Match* match() const { return _match; }  // PORT: -[GCHelper match] (generated)
    void setMatch(gamekit::Match* v)                  // PORT: -[GCHelper setMatch:] (generated)
    {
        AX_SAFE_RETAIN(v);
        AX_SAFE_RELEASE(_match);
        _match = v;
    }
    GCHelperDelegate* delegate() const { return _delegate; }  // PORT: -[GCHelper delegate] (generated)
    void setDelegate(GCHelperDelegate* v) { _delegate = v; }  // PORT: -[GCHelper setDelegate:] (generated)
    // Player ID → GKPlayer.
    std::map<std::string, gamekit::Player>& playersDict() { return _playersDict; }  // PORT: -[GCHelper playersDict]
    void setPlayersDict(const std::map<std::string, gamekit::Player>& v)
    {
        _playersDict = v;
    }  // PORT: -[GCHelper setPlayersDict:] (generated)
    gamekit::Invite* pendingInvite() const { return _pendingInvite; }  // PORT: -[GCHelper pendingInvite] (generated)
    void setPendingInvite(gamekit::Invite* v)  // PORT: -[GCHelper setPendingInvite:] (generated)
    {
        AX_SAFE_RETAIN(v);
        AX_SAFE_RELEASE(_pendingInvite);
        _pendingInvite = v;
    }
    ax::ValueVector& pendingPlayersToInvite()
    {
        return _pendingPlayersToInvite;
    }  // PORT: -[GCHelper pendingPlayersToInvite] (generated)
    const ax::ValueVector& pendingPlayersToInvite() const { return _pendingPlayersToInvite; }
    void setPendingPlayersToInvite(const ax::ValueVector& v)
    {
        _pendingPlayersToInvite = v;
    }  // PORT: -[GCHelper setPendingPlayersToInvite:] (generated)
    static GCHelper* sharedInstance();  // +[GCHelper sharedInstance]

protected:
    bool _gameCenterAvailable{};                            // 0x4
    bool _userAuthenticated{};                              // 0x5
    void* _presentingViewController{};                      // 0x8, a UIViewController
    gamekit::Match* _match{nullptr};                        // 0xc
    bool _matchStarted{};                                   // 0x10
    GCHelperDelegate* _delegate{nullptr};                   // 0x14
    std::map<std::string, gamekit::Player> _playersDict{};  // 0x18
    gamekit::Invite* _pendingInvite{nullptr};               // 0x1c
    ax::ValueVector _pendingPlayersToInvite{};              // 0x20
};
}  // namespace mm
