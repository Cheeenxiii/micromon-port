#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
class OnlineBattleInvitationHandler : public ax::Layer
{
public:
    OnlineBattleInvitationHandler()           = default;
    ~OnlineBattleInvitationHandler() override = default;

    bool initWithAcceptedInviteOrPlayersToInvite(
        ax::Object* invite0,
        ax::Object* invite1);  // -[OnlineBattleInvitationHandler initWithAcceptedInvite:orPlayersToInvite:]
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
    void* /*GKInvite*/ _acceptedInvite{};  // 0xec
    ax::ValueVector _playersToInvite{};    // 0xf0
    int _originalGameState{};              // 0xf4
    ShoppingBars* _bars{nullptr};          // 0xf8
    ax::Label* _headline{nullptr};         // 0xfc
};
}  // namespace mm
