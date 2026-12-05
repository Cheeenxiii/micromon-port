#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/WebRequest.h"

namespace mm
{
// The small box that shows the signed-in Game Center player and their battle points.
class AuthenticationBox : public ax::Layer, public WebRequestDelegate
{
public:
    AuthenticationBox() = default;
    ~AuthenticationBox() override;

    bool init() override;  // -[AuthenticationBox init]
    void reset();          // -[AuthenticationBox reset]
    void check();          // -[AuthenticationBox check]
    void requestFinishedWithData(WebRequest* request,
                                 const std::string& data) override;  // -[AuthenticationBox request:finishedWithData:]
    void requestFailedWithError(WebRequest* request,
                                offline::Error* error) override;  // -[AuthenticationBox request:failedWithError:]

    CREATE_FUNC(AuthenticationBox);

protected:
    WebRequest* _profileRequest{nullptr};  // 0xec
    ax::Label* _normalLabel{nullptr};      // 0xf0
    ax::Label* _specialLabel{nullptr};     // 0xf4
    ax::Label* _pointsLabel{nullptr};      // 0xf8
    ax::Sprite* _box{nullptr};             // 0xfc
    ax::Sprite* _rotator{nullptr};         // 0x100
    std::string _loggedPlayerID{};         // 0x104
};
}  // namespace mm
