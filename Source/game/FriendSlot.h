#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/WebRequest.h"

namespace mm
{
class FriendSlot : public ax::Layer, public WebRequestDelegate
{
public:
    FriendSlot()           = default;
    ~FriendSlot() override = default;

    bool initWithPlayerIDAndAliasAndIndex(const std::string& id0,
                                          ax::Object* alias1,
                                          int index2);  // -[FriendSlot initWithPlayerID:andAlias:andIndex:]
    void requestFinishedWithData(WebRequest* request0,
                                 const std::string& data1) override;  // -[FriendSlot request:finishedWithData:]
    void requestFailedWithError(WebRequest* request0,
                                offline::Error* error1) override;  // -[FriendSlot request:failedWithError:]
    void load();                                                   // -[FriendSlot load]
    void challengePressed();                                       // -[FriendSlot challengePressed]

protected:
    WebRequest* _profileRequest{nullptr};    // 0xec
    ax::Sprite* _rotator{nullptr};           // 0xf0
    std::string _playerID{};                 // 0xf4
    std::string _alias{};                    // 0xf8
    int _index{};                            // 0xfc
    ax::Sprite* _slot{nullptr};              // 0x100
    ax::Label* _nameLabel{nullptr};          // 0x104
    ax::Label* _japaneseNameLabel{nullptr};  // 0x108
    ax::Label* _battlePointsLabel{nullptr};  // 0x10c
    ax::Label* _battlesLabel{nullptr};       // 0x110
    ax::Label* _victoriesLabel{nullptr};     // 0x114
};
}  // namespace mm
