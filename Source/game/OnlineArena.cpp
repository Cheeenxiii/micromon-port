#include "game/OnlineArena.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[OnlineArena init]
bool OnlineArena::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// STUB (online feature): -[OnlineArena initWithAcceptedInvite:orPlayersToInvite:]
bool OnlineArena::initWithAcceptedInviteOrPlayersToInvite(ax::Object* invite0, ax::Object* invite1)
{
    return {};
}

// STUB (online feature): -[OnlineArena applicationEnteredForeground]
void OnlineArena::applicationEnteredForeground() {}

// STUB (online feature): -[OnlineArena onEnter]
void OnlineArena::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[OnlineArena onExit]  @ 0x00130f7c
void OnlineArena::onExit()
{
    // 1.3 also restores the party backup and clears it here. onExit runs when the arena pushes the battle
    // scene, so the party was restored before the battle had used it. 1.5.1 removed the restore; the port
    // follows 1.5.1. The arena's other exits still restore the backup.
    ax::Layer::onExit();
}

// STUB (online feature): -[OnlineArena loadBackground]
void OnlineArena::loadBackground() {}

// STUB (online feature): -[OnlineArena loadBackIcons]
void OnlineArena::loadBackIcons() {}

// STUB (online feature): -[OnlineArena loadBars]
void OnlineArena::loadBars() {}

// STUB (online feature): -[OnlineArena repositionScrollingTexture]
void OnlineArena::repositionScrollingTexture() {}

// STUB (online feature): -[OnlineArena loadMainMenu]
void OnlineArena::loadMainMenu() {}

// STUB (online feature): -[OnlineArena loadParty]
void OnlineArena::loadParty() {}

// STUB (online feature): -[OnlineArena loadGameCenterMenu]
void OnlineArena::loadGameCenterMenu() {}

// STUB (online feature): -[OnlineArena loadBackMenu]
void OnlineArena::loadBackMenu() {}

// STUB (online feature): -[OnlineArena loadAuthenticationLabel]
void OnlineArena::loadAuthenticationLabel() {}

// STUB (online feature): -[OnlineArena loadFriendlyLabel]
void OnlineArena::loadFriendlyLabel() {}

// STUB (online feature): -[OnlineArena rankedButtonPressed]
void OnlineArena::rankedButtonPressed() {}

// STUB (online feature): -[OnlineArena alertView:clickedButtonAtIndex:]
void OnlineArena::alertViewClickedButtonAtIndex(ax::Object* view0, int index1) {}

// STUB (online feature): -[OnlineArena casualButtonPressed]
void OnlineArena::casualButtonPressed() {}

// STUB (online feature): -[OnlineArena boardsButtonPressed]
void OnlineArena::boardsButtonPressed() {}

// STUB (online feature): -[OnlineArena gameCenterButtonPressed]
void OnlineArena::gameCenterButtonPressed() {}

// STUB (online feature): -[OnlineArena backButtonPressed]
void OnlineArena::backButtonPressed() {}

// STUB (online feature): -[OnlineArena barsCloseButtonPressed]
void OnlineArena::barsCloseButtonPressed() {}

// STUB (online feature): -[OnlineArena checkForAuthentication]
void OnlineArena::checkForAuthentication() {}

// STUB (online feature): -[OnlineArena spawnDot]
void OnlineArena::spawnDot() {}

// STUB (online feature): -[OnlineArena killNode:]
void OnlineArena::killNode(ax::Object* node0) {}

// STUB (online feature): -[OnlineArena gameCenterViewControllerDidFinish:]
void OnlineArena::gameCenterViewControllerDidFinish(ax::Object* finish0) {}

// STUB (online feature): -[OnlineArena matchmakerViewController:didFindMatch:]
void OnlineArena::matchmakerViewControllerDidFindMatch(ax::Object* controller0, ax::Object* match1) {}

// STUB (online feature): -[OnlineArena matchmakerViewController:didFindPlayers:]
void OnlineArena::matchmakerViewControllerDidFindPlayers(ax::Object* controller0, ax::Object* players1) {}

// STUB (online feature): -[OnlineArena matchmakerViewController:didReceiveAcceptFromHostedPlayer:]
void OnlineArena::matchmakerViewControllerDidReceiveAcceptFromHostedPlayer(ax::Object* controller0, ax::Object* player1)
{}

// STUB (online feature): -[OnlineArena matchmakerViewController:didFailWithError:]
void OnlineArena::matchmakerViewControllerDidFailWithError(ax::Object* controller0, ax::Object* error1) {}

// STUB (online feature): -[OnlineArena matchmakerViewControllerWasCancelled:]
void OnlineArena::matchmakerViewControllerWasCancelled(ax::Object* cancelled0) {}

// STUB (online feature): -[OnlineArena leaderboardViewControllerDidFinish:]
void OnlineArena::leaderboardViewControllerDidFinish(ax::Object* finish0) {}

// STUB (online feature): +[OnlineArena scene]
ax::Scene* OnlineArena::scene()
{
    return nullptr;
}

// STUB (online feature): +[OnlineArena sceneWithAcceptedInvite:orPlayersToInvite:]
ax::Scene* OnlineArena::sceneWithAcceptedInviteOrPlayersToInvite(gamekit::Invite* acceptedInvite,
                                                                 const ax::ValueVector& playersToInvite)
{
    return nullptr;
}

}  // namespace mm
