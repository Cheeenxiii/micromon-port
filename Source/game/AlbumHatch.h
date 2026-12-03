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
        const ax::ValueMap& data0,
        bool party1,
        ax::Object* album2);  // -[AlbumHatch initWithMonsterData:andSentToParty:andAlbum:]
    void allowQuit();         // -[AlbumHatch allowQuit]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[AlbumHatch ccTouchesEnded:withEvent:]

protected:
    Album* _album{nullptr};    // 0xec
    ax::ValueMap _data{};      // 0xf0
    ax::Sprite* _bg{nullptr};  // 0xf4
    bool _usingIPad{};         // 0xf8
    bool _canQuit{};           // 0xf9
};
}  // namespace mm
