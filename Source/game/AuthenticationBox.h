#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AuthenticationBox : public ax::Layer
{
public:
    AuthenticationBox()           = default;
    ~AuthenticationBox() override = default;

    bool init() override;  // -[AuthenticationBox init]
    void reset();          // -[AuthenticationBox reset]
    void check();          // -[AuthenticationBox check]
    void requestFinishedWithData(ax::Object* request0,
                                 const ax::ValueMap& data1);  // -[AuthenticationBox request:finishedWithData:]
    void requestFailedWithError(ax::Object* request0,
                                ax::Object* error1);  // -[AuthenticationBox request:failedWithError:]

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
