#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GCHelper : public ax::Object
{
public:
    GCHelper()           = default;
    ~GCHelper() override = default;

    bool isGameCenterAvailable();  // -[GCHelper isGameCenterAvailable]
    bool init();                   // -[GCHelper init]
    void authenticationChanged();  // -[GCHelper authenticationChanged]
    void lookupPlayers();          // -[GCHelper lookupPlayers]
    void authenticateLocalUser();  // -[GCHelper authenticateLocalUser]
    void findMatchWithMinPlayersMaxPlayersViewControllerDelegate(
        int players0,
        int players1,
        ax::Object* controller2,
        ax::Object* delegate3);  // -[GCHelper findMatchWithMinPlayers:maxPlayers:viewController:delegate:]
    void matchmakerViewControllerWasCancelled(
        ax::Object* cancelled0);  // -[GCHelper matchmakerViewControllerWasCancelled:]
    void matchmakerViewControllerDidFailWithError(
        ax::Object* controller0,
        ax::Object* error1);  // -[GCHelper matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerDidFindMatch(
        ax::Object* controller0,
        ax::Object* match1);  // -[GCHelper matchmakerViewController:didFindMatch:]
    void matchDidReceiveDataFromPlayer(ax::Object* match0,
                                       const ax::ValueMap& data1,
                                       ax::Object* player2);  // -[GCHelper match:didReceiveData:fromPlayer:]
    void matchPlayerDidChangeState(ax::Object* match0,
                                   ax::Object* player1,
                                   int state2);  // -[GCHelper match:player:didChangeState:]
    void matchConnectionWithPlayerFailedWithError(
        ax::Object* match0,
        ax::Object* failed1,
        ax::Object* error2);  // -[GCHelper match:connectionWithPlayerFailed:withError:]
    void matchDidFailWithError(ax::Object* match0, ax::Object* error1);  // -[GCHelper match:didFailWithError:]
    bool gameCenterAvailable() const
    {
        return _gameCenterAvailable;
    }  // PORT: -[GCHelper gameCenterAvailable] (generated)
    void* /*UIViewController*/ presentingViewController() const
    {
        return _presentingViewController;
    }  // PORT: -[GCHelper presentingViewController] (generated)
    void setPresentingViewController(void* /*UIViewController*/ v)
    {
        _presentingViewController = v;
    }                                                     // PORT: -[GCHelper setPresentingViewController:] (generated)
    void* /*GKMatch*/ match() const { return _match; }    // PORT: -[GCHelper match] (generated)
    void setMatch(void* /*GKMatch*/ v) { _match = v; }    // PORT: -[GCHelper setMatch:] (generated)
    int delegate() const { return _delegate; }            // PORT: -[GCHelper delegate] (generated)
    void setDelegate(int v) { _delegate = v; }            // PORT: -[GCHelper setDelegate:] (generated)
    ax::ValueMap& playersDict() { return _playersDict; }  // PORT: -[GCHelper playersDict] (generated)
    const ax::ValueMap& playersDict() const { return _playersDict; }
    void setPlayersDict(const ax::ValueMap& v) { _playersDict = v; }  // PORT: -[GCHelper setPlayersDict:] (generated)
    void* /*GKInvite*/ pendingInvite() const { return _pendingInvite; }  // PORT: -[GCHelper pendingInvite] (generated)
    void setPendingInvite(void* /*GKInvite*/ v)
    {
        _pendingInvite = v;
    }  // PORT: -[GCHelper setPendingInvite:] (generated)
    ax::ValueVector& pendingPlayersToInvite()
    {
        return _pendingPlayersToInvite;
    }  // PORT: -[GCHelper pendingPlayersToInvite] (generated)
    const ax::ValueVector& pendingPlayersToInvite() const { return _pendingPlayersToInvite; }
    void setPendingPlayersToInvite(const ax::ValueVector& v)
    {
        _pendingPlayersToInvite = v;
    }                                   // PORT: -[GCHelper setPendingPlayersToInvite:] (generated)
    static GCHelper* sharedInstance();  // +[GCHelper sharedInstance]

protected:
    bool _gameCenterAvailable{};                             // 0x4
    bool _userAuthenticated{};                               // 0x5
    void* /*UIViewController*/ _presentingViewController{};  // 0x8
    void* /*GKMatch*/ _match{};                              // 0xc
    bool _matchStarted{};                                    // 0x10
    int _delegate{};                                         // 0x14
    ax::ValueMap _playersDict{};                             // 0x18
    void* /*GKInvite*/ _pendingInvite{};                     // 0x1c
    ax::ValueVector _pendingPlayersToInvite{};               // 0x20
};
}  // namespace mm
