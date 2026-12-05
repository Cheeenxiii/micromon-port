#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MatchMaker : public ax::Layer
{
public:
    MatchMaker()           = default;
    ~MatchMaker() override = default;

    bool initForRankedMatch();                               // -[MatchMaker initForRankedMatch]
    bool initForFriendlyMatchAgainst(ax::Object* against0);  // -[MatchMaker initForFriendlyMatchAgainst:]
    bool initWithAcceptedInvite(ax::Object* invite0);        // -[MatchMaker initWithAcceptedInvite:]
    void spawnDot();                                         // -[MatchMaker spawnDot]
    void killNode(ax::Object* node0);                        // -[MatchMaker killNode:]
    void loadBackgroundIcons();                              // -[MatchMaker loadBackgroundIcons]
    void repositionScrollingTexture();                       // -[MatchMaker repositionScrollingTexture]
    void loadBackground();                                   // -[MatchMaker loadBackground]
    void loadBars();                                         // -[MatchMaker loadBars]
    void loadStatusBox();                                    // -[MatchMaker loadStatusBox]
    void startRankedSearch();                                // -[MatchMaker startRankedSearch]
    void startFriendlyWait();                                // -[MatchMaker startFriendlyWait]
    void startWithInvite();                                  // -[MatchMaker startWithInvite]
    void matchPlayerDidChangeState(ax::Object* match0,
                                   ax::Object* player1,
                                   int state2);                          // -[MatchMaker match:player:didChangeState:]
    void matchDidFailWithError(ax::Object* match0, ax::Object* error1);  // -[MatchMaker match:didFailWithError:]
    void matchDidReceiveDataFromPlayer(ax::Object* match0,
                                       const ax::ValueMap& data1,
                                       ax::Object* player2);  // -[MatchMaker match:didReceiveData:fromPlayer:]
    void barsCloseButtonPressed();                            // -[MatchMaker barsCloseButtonPressed]
    static ax::Object* sceneForRankedMatch();                 // +[MatchMaker sceneForRankedMatch]
    static ax::Object* sceneForFriendlyMatchAgainst(
        ax::Object* against0);                                        // +[MatchMaker sceneForFriendlyMatchAgainst:]
    static ax::Object* sceneWithAcceptedInvite(ax::Object* invite0);  // +[MatchMaker sceneWithAcceptedInvite:]

protected:
    ax::Sprite* _background{nullptr};        // 0xec
    ShoppingBars* _bars{nullptr};            // 0xf0
    ax::Sprite* _statusBox{nullptr};         // 0xf4
    ax::Label* _statusLabel{nullptr};        // 0xf8
    int _matchMakerType{};                   // 0xfc
    void* /*GKMatch*/ _savedMatch{};         // 0x100
    void* /*GKPlayer*/ _playerToInvite{};    // 0x104
    void* /*GKInvite*/ _acceptedInvite{};    // 0x108
    bool _canceled{};                        // 0x10c
    ax::Sprite* _scrollingTexture{nullptr};  // 0x110
};
}  // namespace mm
