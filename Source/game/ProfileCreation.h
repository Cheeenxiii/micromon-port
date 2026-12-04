#pragma once

#include "core/Compat.h"
#include "core/TextField.h"
#include "game/Forward.h"

namespace mm
{
class ProfileCreation : public ax::Layer
{
public:
    ProfileCreation()           = default;
    ~ProfileCreation() override = default;

    bool init() override;               // -[ProfileCreation init]
    void loadBackground();              // -[ProfileCreation loadBackground]
    void loadBackIcons();               // -[ProfileCreation loadBackIcons]
    void repositionScrollingTexture();  // -[ProfileCreation repositionScrollingTexture]
    void loadHeader();                  // -[ProfileCreation loadHeader]
    void updateDots();                  // -[ProfileCreation updateDots]
    void updateDots2();                 // -[ProfileCreation updateDots2]
    void loadBot();                     // -[ProfileCreation loadBot]
    void loadDialog();                  // -[ProfileCreation loadDialog]
    void makeIntro();                   // -[ProfileCreation makeIntro]
    void afterIntro();                  // -[ProfileCreation afterIntro]
    void dismissDialog();               // -[ProfileCreation dismissDialog]
    void askForName();                  // -[ProfileCreation askForName]
    void askForGender();                // -[ProfileCreation askForGender]
    void askForConfirmation();          // -[ProfileCreation askForConfirmation]
    void checkForGhostName();           // -[ProfileCreation checkForGhostName]
    void updateTicker();                // -[ProfileCreation updateTicker]
    void showDetails();                 // -[ProfileCreation showDetails]
    void pickMale();                    // -[ProfileCreation pickMale]
    void pickFemale();                  // -[ProfileCreation pickFemale]
    void genderPicked();                // -[ProfileCreation genderPicked]
    void nameButtonPressed();           // -[ProfileCreation nameButtonPressed]
    void confirmYes();                  // -[ProfileCreation confirmYes]
    void confirmNo();                   // -[ProfileCreation confirmNo]
    void goToMap();                     // -[ProfileCreation goToMap]
    void doLogic();                     // -[ProfileCreation doLogic]
    static ax::Scene* scene();          // +[ProfileCreation scene]

protected:
    int _step{};                               // 0xec
    ax::Sprite* _scrollingTexture{nullptr};    // 0xf0
    SpriteCharacter* _bot{nullptr};            // 0xf4
    DialogManager* _dialog{nullptr};           // 0xf8
    TextField* _textField{nullptr};            // 0xfc
    ax::Sprite* _textDialog{nullptr};          // 0x100
    ax::Sprite* _textBox{nullptr};             // 0x104
    ax::Sprite* _genderDialog{nullptr};        // 0x108
    ax::Menu* _nameMenu{nullptr};              // 0x10c
    ax::Sprite* _confirmationDialog{nullptr};  // 0x110
    ax::Sprite* _introMessage{nullptr};        // 0x114
    ax::Menu* _introMenu{nullptr};             // 0x118
    std::string _chosenName{};                 // 0x11c
    ax::Menu* _genderMenu{nullptr};            // 0x120
    ax::MenuItemImage* _male{nullptr};         // 0x124
    ax::MenuItemImage* _female{nullptr};       // 0x128
    std::string _chosenGender{};               // 0x12c
    ax::Menu* _confirmationMenu{nullptr};      // 0x130
    ax::Sprite* _header{nullptr};              // 0x134
    bool _confirmed{};                         // 0x138
    ax::Node* _details{nullptr};               // 0x13c
    float _originalBotX{};                     // 0x140
    ax::Vector<ax::Sprite*> _dots{};           // 0x144
    ax::Vector<ax::Sprite*> _dots2{};          // 0x148
    bool _introMode{};                         // 0x14c
    int _introStep{};                          // 0x150
    ax::Label* _ghostName{nullptr};            // 0x154
    bool _showingTicker{};                     // 0x158
};
}  // namespace mm
