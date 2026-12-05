#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerArena : public ax::Layer
{
public:
    MLinkerArena()           = default;
    ~MLinkerArena() override = default;

    bool init() override;       // -[MLinkerArena init]
    void onEnter() override;    // -[MLinkerArena onEnter]
    void loadBackground();      // -[MLinkerArena loadBackground]
    void loadButtons();         // -[MLinkerArena loadButtons]
    void meStuck();             // -[MLinkerArena meStuck]
    void arenaButtonPressed();  // -[MLinkerArena arenaButtonPressed]
    void showSave();            // -[MLinkerArena showSave]
    void saveYes();             // -[MLinkerArena saveYes]
    void saveNo();              // -[MLinkerArena saveNo]
    void enterArena();          // -[MLinkerArena enterArena]
    void rankedMatch();         // -[MLinkerArena rankedMatch]
    void casualMatch();         // -[MLinkerArena casualMatch]
    void leaderboards();        // -[MLinkerArena leaderboards]
    void showBlock();           // -[MLinkerArena showBlock]
    void closeBlock();          // -[MLinkerArena closeBlock]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[MLinkerArena ccTouchesEnded:withEvent:]

protected:
    ax::Sprite* _background{nullptr};  // 0xec
    ax::Menu* _menu{nullptr};          // 0xf0
    ax::Menu* _saveMenu{nullptr};      // 0xf4
    ax::Sprite* _block{nullptr};       // 0xf8
    ax::Label* _saveLabel{nullptr};    // 0xfc
    ax::Label* _partyLabel{nullptr};   // 0x100
    bool _usingIPad{};                 // 0x104
};
}  // namespace mm
