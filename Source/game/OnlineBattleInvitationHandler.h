#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
// The screen shown when a Game Center duel invitation is accepted from outside the game. Offline no
// invitation ever arrives.
class OnlineBattleInvitationHandler : public ax::Layer
{
public:
    OnlineBattleInvitationHandler() = default;
    ~OnlineBattleInvitationHandler() override;

    bool initWithAcceptedInviteOrPlayersToInvite(
        gamekit::Invite* acceptedInvite,
        const ax::ValueVector&
            playersToInvite);  // -[OnlineBattleInvitationHandler initWithAcceptedInvite:orPlayersToInvite:]
    void loadBackground();     // -[OnlineBattleInvitationHandler loadBackground]
    void loadBars();           // -[OnlineBattleInvitationHandler loadBars]
    void loadHeadline();       // -[OnlineBattleInvitationHandler loadHeadline]
    void checkState();         // -[OnlineBattleInvitationHandler checkState]
    void yesPressed();         // -[OnlineBattleInvitationHandler yesPressed]
    void noPressed();          // -[OnlineBattleInvitationHandler noPressed]
    void goBack();             // -[OnlineBattleInvitationHandler goBack]
    static ax::Scene* sceneWithAcceptedInviteOrPlayersToInvite(
        gamekit::Invite* acceptedInvite,
        const ax::ValueVector&
            playersToInvite);  // +[OnlineBattleInvitationHandler sceneWithAcceptedInvite:orPlayersToInvite:]

protected:
    gamekit::Invite* _acceptedInvite{nullptr};  // 0xec
    ax::ValueVector _playersToInvite{};         // 0xf0
    int _originalGameState{};                   // 0xf4
    ShoppingBars* _bars{nullptr};               // 0xf8
    ax::Label* _headline{nullptr};              // 0xfc
};
}  // namespace mm
