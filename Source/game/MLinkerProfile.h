#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerProfile : public ax::Layer
{
public:
    MLinkerProfile()           = default;
    ~MLinkerProfile() override = default;

    bool init() override;                                // -[MLinkerProfile init]
    void onEnter() override;                             // -[MLinkerProfile onEnter]
    void loadBackground();                               // -[MLinkerProfile loadBackground]
    void loadCharacters();                               // -[MLinkerProfile loadCharacters]
    void loadBadges();                                   // -[MLinkerProfile loadBadges]
    void loadInfo();                                     // -[MLinkerProfile loadInfo]
    void loadChangerMenu();                              // -[MLinkerProfile loadChangerMenu]
    void badgePressed(ax::Object* pressed0);             // -[MLinkerProfile badgePressed:]
    void changeMenuButtonPressed(ax::Object* pressed0);  // -[MLinkerProfile changeMenuButtonPressed:]
    MLinker* mlinker();                                  // -[MLinkerProfile mlinker]
    ax::Label* labelWithTextAtAndSizeAndColorAndAnchor(
        const std::string& text0,
        const ax::Vec2& at1,
        float size2,
        const ax::Color3B& color3,
        const ax::Vec2& anchor4);  // -[MLinkerProfile labelWithText:at:andSize:andColor:andAnchor:]
    bool changerIsActive();        // -[MLinkerProfile changerIsActive]
    void closeChanger();           // -[MLinkerProfile closeChanger]
    ax::Sprite* getErrorDialog();  // -[MLinkerProfile getErrorDialog]
    void showErrorDialogWithText(const std::string& text0);  // -[MLinkerProfile showErrorDialogWithText:]
    void dismissErrorDialog();                               // -[MLinkerProfile dismissErrorDialog]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[MLinkerProfile ccTouchesEnded:withEvent:]

protected:
    ax::Sprite* _background{nullptr};            // 0xec
    SpriteCharacter* _playerCharacter{nullptr};  // 0xf0
    SpriteCharacter* _petCharacter{nullptr};     // 0xf4
    ax::Menu* _changerMenu{nullptr};             // 0xf8
    ax::Menu* _badgesMenu{nullptr};              // 0xfc
    ax::Sprite* _badgeOverlay{nullptr};          // 0x100
    MLinkerProfileChanger* _changer{nullptr};    // 0x104
    ax::Sprite* _errorDialog{nullptr};           // 0x108
    bool _usingIPad{};                           // 0x10c
};
}  // namespace mm
