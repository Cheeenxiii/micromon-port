#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
class OnlineArena : public ax::Layer
{
public:
    OnlineArena()           = default;
    ~OnlineArena() override = default;

    bool init() override;  // -[OnlineArena init]
    bool initWithAcceptedInviteOrPlayersToInvite(
        ax::Object* invite0,
        ax::Object* invite1);             // -[OnlineArena initWithAcceptedInvite:orPlayersToInvite:]
    void applicationEnteredForeground();  // -[OnlineArena applicationEnteredForeground]
    void onEnter() override;              // -[OnlineArena onEnter]
    void onExit() override;               // -[OnlineArena onExit]
    void loadBackground();                // -[OnlineArena loadBackground]
    void loadBackIcons();                 // -[OnlineArena loadBackIcons]
    void loadBars();                      // -[OnlineArena loadBars]
    void repositionScrollingTexture();    // -[OnlineArena repositionScrollingTexture]
    void loadMainMenu();                  // -[OnlineArena loadMainMenu]
    void loadParty();                     // -[OnlineArena loadParty]
    void loadGameCenterMenu();            // -[OnlineArena loadGameCenterMenu]
    void loadBackMenu();                  // -[OnlineArena loadBackMenu]
    void loadAuthenticationLabel();       // -[OnlineArena loadAuthenticationLabel]
    void loadFriendlyLabel();             // -[OnlineArena loadFriendlyLabel]
    void rankedButtonPressed();           // -[OnlineArena rankedButtonPressed]
    void alertViewClickedButtonAtIndex(ax::Object* view0,
                                       int index1);               // -[OnlineArena alertView:clickedButtonAtIndex:]
    void casualButtonPressed();                                   // -[OnlineArena casualButtonPressed]
    void boardsButtonPressed();                                   // -[OnlineArena boardsButtonPressed]
    void gameCenterButtonPressed();                               // -[OnlineArena gameCenterButtonPressed]
    void backButtonPressed();                                     // -[OnlineArena backButtonPressed]
    void barsCloseButtonPressed();                                // -[OnlineArena barsCloseButtonPressed]
    void checkForAuthentication();                                // -[OnlineArena checkForAuthentication]
    void spawnDot();                                              // -[OnlineArena spawnDot]
    void killNode(ax::Object* node0);                             // -[OnlineArena killNode:]
    void gameCenterViewControllerDidFinish(ax::Object* finish0);  // -[OnlineArena gameCenterViewControllerDidFinish:]
    void matchmakerViewControllerDidFindMatch(
        ax::Object* controller0,
        ax::Object* match1);  // -[OnlineArena matchmakerViewController:didFindMatch:]
    void matchmakerViewControllerDidFindPlayers(
        ax::Object* controller0,
        ax::Object* players1);  // -[OnlineArena matchmakerViewController:didFindPlayers:]
    void matchmakerViewControllerDidReceiveAcceptFromHostedPlayer(
        ax::Object* controller0,
        ax::Object* player1);  // -[OnlineArena matchmakerViewController:didReceiveAcceptFromHostedPlayer:]
    void matchmakerViewControllerDidFailWithError(
        ax::Object* controller0,
        ax::Object* error1);  // -[OnlineArena matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerWasCancelled(
        ax::Object* cancelled0);  // -[OnlineArena matchmakerViewControllerWasCancelled:]
    void leaderboardViewControllerDidFinish(ax::Object* finish0);  // -[OnlineArena leaderboardViewControllerDidFinish:]
    static ax::Scene* scene();                                     // +[OnlineArena scene]
    static ax::Scene* sceneWithAcceptedInviteOrPlayersToInvite(
        gamekit::Invite* acceptedInvite,
        const ax::ValueVector& playersToInvite);  // +[OnlineArena sceneWithAcceptedInvite:orPlayersToInvite:]

protected:
    ax::Menu* _mainMenu{nullptr};                      // 0xec
    ax::Menu* _gameCenterMenu{nullptr};                // 0xf0
    ax::Menu* _backMenu{nullptr};                      // 0xf4
    ax::Label* _authenticationLabel{nullptr};          // 0xf8
    ax::Label* _japaneseAuthenticationLabel{nullptr};  // 0xfc
    ax::Label* _friendlyLabel{nullptr};                // 0x100
    int _originalGameState{};                          // 0x104
    void* /*GKInvite*/ _acceptedInvite{};              // 0x108
    ax::ValueVector _playersToInvite{};                // 0x10c
    std::string _savedMusicName{};                     // 0x110
    bool _usingIPad{};                                 // 0x114
    ax::Sprite* _scrollingTexture{nullptr};            // 0x118
    bool _normalEntry{};                               // 0x11c
    ShoppingBars* _bars{nullptr};                      // 0x120
    ax::Sprite* _characters{nullptr};                  // 0x124
    AuthenticationBox* _authenticationBox{nullptr};    // 0x128
    bool _generatedParty{};                            // 0x12c
    ax::Sprite* _rotator{nullptr};                     // 0x130
    std::string _knownPlayerID{};                      // 0x134
};
}  // namespace mm
