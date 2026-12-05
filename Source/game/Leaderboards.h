#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/WebRequest.h"

namespace mm
{
class Leaderboards : public ax::Layer, public WebRequestDelegate
{
public:
    Leaderboards()           = default;
    ~Leaderboards() override = default;

    bool init() override;  // -[Leaderboards init]
    void requestFinishedWithData(WebRequest* request0,
                                 const std::string& data1) override;  // -[Leaderboards request:finishedWithData:]
    void requestFailedWithError(WebRequest* request0,
                                offline::Error* error1) override;  // -[Leaderboards request:failedWithError:]
    void startRequests();                                          // -[Leaderboards startRequests]
    void requestsFinished();                                       // -[Leaderboards requestsFinished]
    void loadBackground();                                         // -[Leaderboards loadBackground]
    void loadBackgroundIcons();                                    // -[Leaderboards loadBackgroundIcons]
    void loadBars();                                               // -[Leaderboards loadBars]
    void loadRotator();                                            // -[Leaderboards loadRotator]
    void repositionScrollingTexture();                             // -[Leaderboards repositionScrollingTexture]
    void barsCloseButtonPressed();                                 // -[Leaderboards barsCloseButtonPressed]
    static ax::Scene* scene();                                     // +[Leaderboards scene]

protected:
    ShoppingBars* _bars{nullptr};                  // 0xec
    ax::Sprite* _background{nullptr};              // 0xf0
    ax::Sprite* _backgroundCharacters{nullptr};    // 0xf4
    ax::Sprite* _scrollingTexture{nullptr};        // 0xf8
    bool _usingIPad{};                             // 0xfc
    WebRequest* _top100Request{nullptr};           // 0x100
    WebRequest* _profileRequest{nullptr};          // 0x104
    WebRequest* _profilePositionRequest{nullptr};  // 0x108
    ax::Sprite* _rotator{nullptr};                 // 0x10c
    ax::ValueVector _profiles{};                   // 0x110
    ax::ValueMap _playerProfile{};                 // 0x114
    bool _top100RequestComplete{};                 // 0x118
    bool _profileRequestComplete{};                // 0x119
    bool _profilePositionRequestComplete{};        // 0x11a
    LeaderboardsMenu* _menu{nullptr};              // 0x11c
};
}  // namespace mm
