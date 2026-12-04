#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AlbumHatch : public ax::Layer
{
public:
    AlbumHatch()           = default;
    ~AlbumHatch() override = default;

    bool initWithMonsterDataAndSentToPartyAndAlbum(
        ax::ValueMap& data0,
        bool party1,
        Album* album2);  // -[AlbumHatch initWithMonsterData:andSentToParty:andAlbum:]
    void allowQuit();    // -[AlbumHatch allowQuit]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[AlbumHatch ccTouchesEnded:withEvent:]

protected:
    Album* _album{nullptr};        // 0xec
    ax::ValueMap* _data{nullptr};  // 0xf0, the new monster's entry in the party or storage
    ax::Sprite* _bg{nullptr};      // 0xf4
    bool _usingIPad{};             // 0xf8
    bool _canQuit{};               // 0xf9
};
}  // namespace mm
