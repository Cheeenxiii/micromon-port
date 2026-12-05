#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
// The online arena hub: the sign-in box, ranked match, friendly match, leaderboards and the party shown while
// the player is signed in. Offline the rotator keeps spinning and the matches can't be entered.
class OnlineArena : public ax::Layer,
                    public gamekit::GameCenterControllerDelegate,
                    public gamekit::MatchmakerViewControllerDelegate,
                    public gamekit::LeaderboardViewControllerDelegate
{
public:
    OnlineArena() = default;
    ~OnlineArena() override;

    bool init() override;  // -[OnlineArena init]
    bool initWithAcceptedInviteOrPlayersToInvite(
        gamekit::Invite* invite0,
        const ax::ValueVector& players1);               // -[OnlineArena initWithAcceptedInvite:orPlayersToInvite:]
    void applicationEnteredForeground();                // -[OnlineArena applicationEnteredForeground]
    void onEnter() override;                            // -[OnlineArena onEnter]
    void onExit() override;                             // -[OnlineArena onExit]
    void loadBackground();                              // -[OnlineArena loadBackground]
    void loadBackIcons();                               // -[OnlineArena loadBackIcons]
    void loadBars();                                    // -[OnlineArena loadBars]
    void repositionScrollingTexture();                  // -[OnlineArena repositionScrollingTexture]
    void loadMainMenu();                                // -[OnlineArena loadMainMenu]
    void loadParty();                                   // -[OnlineArena loadParty]
    void loadGameCenterMenu();                          // -[OnlineArena loadGameCenterMenu]
    void loadBackMenu();                                // -[OnlineArena loadBackMenu]
    void loadAuthenticationLabel();                     // -[OnlineArena loadAuthenticationLabel]
    void loadFriendlyLabel();                           // -[OnlineArena loadFriendlyLabel]
    void rankedButtonPressed();                         // -[OnlineArena rankedButtonPressed]
    void alertViewClickedButtonAtIndex(int index1);     // -[OnlineArena alertView:clickedButtonAtIndex:]
    void casualButtonPressed();                         // -[OnlineArena casualButtonPressed]
    void boardsButtonPressed();                         // -[OnlineArena boardsButtonPressed]
    void gameCenterButtonPressed();                     // -[OnlineArena gameCenterButtonPressed]
    void backButtonPressed();                           // -[OnlineArena backButtonPressed]
    void barsCloseButtonPressed();                      // -[OnlineArena barsCloseButtonPressed]
    void checkForAuthentication();                      // -[OnlineArena checkForAuthentication]
    void spawnDot();                                    // -[OnlineArena spawnDot]
    void killNode(ax::Node* node0);                     // -[OnlineArena killNode:]
    void gameCenterViewControllerDidFinish() override;  // -[OnlineArena gameCenterViewControllerDidFinish:]
    void matchmakerViewControllerDidFindMatch(
        gamekit::Match* match) override;  // -[OnlineArena matchmakerViewController:didFindMatch:]
    void matchmakerViewControllerDidFailWithError(
        offline::Error* error) override;                   // -[OnlineArena matchmakerViewController:didFailWithError:]
    void matchmakerViewControllerWasCancelled() override;  // -[OnlineArena matchmakerViewControllerWasCancelled:]
    void leaderboardViewControllerDidFinish() override;    // -[OnlineArena leaderboardViewControllerDidFinish:]
    static ax::Scene* scene();                             // +[OnlineArena scene]
    static ax::Scene* sceneWithAcceptedInviteOrPlayersToInvite(
        gamekit::Invite* acceptedInvite,
        const ax::ValueVector& playersToInvite);  // +[OnlineArena sceneWithAcceptedInvite:orPlayersToInvite:]

protected:
    // The "Waiting" message the arena shows when a match is chosen before the sign-in is done.
    void showWaitingAlert();
    void dismissWaitingAlert();

    ax::Menu* _mainMenu{nullptr};                      // 0xec
    ax::Menu* _gameCenterMenu{nullptr};                // 0xf0
    ax::Menu* _backMenu{nullptr};                      // 0xf4
    ax::Label* _authenticationLabel{nullptr};          // 0xf8
    ax::Label* _japaneseAuthenticationLabel{nullptr};  // 0xfc
    ax::Label* _friendlyLabel{nullptr};                // 0x100
    int _originalGameState{};                          // 0x104
    gamekit::Invite* _acceptedInvite{nullptr};         // 0x108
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
    ax::Node* _waitingAlert{nullptr};
};
}  // namespace mm
