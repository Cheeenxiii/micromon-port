#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
// The "searching for players" screen of the online arena: a ranked search, a friendly challenge or an
// accepted invite. Offline every search fails on the next frame.
class MatchMaker : public ax::Layer, public gamekit::MatchDelegate
{
public:
    MatchMaker() = default;
    ~MatchMaker() override;

    bool initForRankedMatch();                                        // -[MatchMaker initForRankedMatch]
    bool initForFriendlyMatchAgainst(const gamekit::Player& player);  // -[MatchMaker initForFriendlyMatchAgainst:]
    bool initWithAcceptedInvite(gamekit::Invite* invite);             // -[MatchMaker initWithAcceptedInvite:]
    void spawnDot();                                                  // -[MatchMaker spawnDot]
    void killNode(ax::Node* node);                                    // -[MatchMaker killNode:]
    void loadBackgroundIcons();                                       // -[MatchMaker loadBackgroundIcons]
    void repositionScrollingTexture();                                // -[MatchMaker repositionScrollingTexture]
    void loadBackground();                                            // -[MatchMaker loadBackground]
    void loadBars();                                                  // -[MatchMaker loadBars]
    void loadStatusBox();                                             // -[MatchMaker loadStatusBox]
    void startRankedSearch();                                         // -[MatchMaker startRankedSearch]
    void startFriendlyWait();                                         // -[MatchMaker startFriendlyWait]
    void startWithInvite();                                           // -[MatchMaker startWithInvite]
    void matchPlayerDidChangeState(gamekit::Match* match,
                                   const std::string& playerID,
                                   int state) override;  // -[MatchMaker match:player:didChangeState:]
    void matchDidFailWithError(gamekit::Match* match,
                               offline::Error* error) override;  // -[MatchMaker match:didFailWithError:]
    void matchDidReceiveDataFromPlayer(
        gamekit::Match* match,
        const std::string& data,
        const std::string& playerID) override;  // -[MatchMaker match:didReceiveData:fromPlayer:]
    void barsCloseButtonPressed();              // -[MatchMaker barsCloseButtonPressed]
    static ax::Scene* sceneForRankedMatch();    // +[MatchMaker sceneForRankedMatch]
    static ax::Scene* sceneForFriendlyMatchAgainst(
        const gamekit::Player& player);                                  // +[MatchMaker sceneForFriendlyMatchAgainst:]
    static ax::Scene* sceneWithAcceptedInvite(gamekit::Invite* invite);  // +[MatchMaker sceneWithAcceptedInvite:]

protected:
    ax::Sprite* _background{nullptr};           // 0xec
    ShoppingBars* _bars{nullptr};               // 0xf0
    ax::Sprite* _statusBox{nullptr};            // 0xf4
    ax::Label* _statusLabel{nullptr};           // 0xf8
    int _matchMakerType{};                      // 0xfc
    gamekit::Match* _savedMatch{nullptr};       // 0x100
    gamekit::Player _playerToInvite{};          // 0x104
    gamekit::Invite* _acceptedInvite{nullptr};  // 0x108
    bool _canceled{};                           // 0x10c
    ax::Sprite* _scrollingTexture{nullptr};     // 0x110
};
}  // namespace mm
