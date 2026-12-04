#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinker : public ax::Layer
{
public:
    MLinker()           = default;
    ~MLinker() override = default;

    void updateTrainerTimers();                      // -[MLinker updateTrainerTimers]
    void checkForSupport();                          // -[MLinker checkForSupport]
    bool init() override;                            // -[MLinker init]
    bool initForItem(const ax::ValueVector& item0);  // -[MLinker initForItem:]
    bool initForDeposit();                           // -[MLinker initForDeposit]
    bool initForRetrieveSwitch();                    // -[MLinker initForRetrieveSwitch]
    void onEnter() override;                         // -[MLinker onEnter]
    void onExit() override;                          // -[MLinker onExit]
    void loadBars();                                 // -[MLinker loadBars]
    void loadBackground();                           // -[MLinker loadBackground]
    void loadMenu();                                 // -[MLinker loadMenu]
    void loadBackButton();                           // -[MLinker loadBackButton]
    void loadProfileDialog();                        // -[MLinker loadProfileDialog]
    void loadDatabaseDialog();                       // -[MLinker loadDatabaseDialog]
    void loadSettingsDialog();                       // -[MLinker loadSettingsDialog]
    void loadArenaDialog();                          // -[MLinker loadArenaDialog]
    void loadDataDialog();                           // -[MLinker loadDataDialog]
    void loadPartyDialogWithModeAndItem(const std::string& mode0,
                                        const ax::ValueVector& item1);  // -[MLinker loadPartyDialogWithMode:andItem:]
    void menuButtonPressed(ax::Object* pressed0);                       // -[MLinker menuButtonPressed:]
    void loadButtonOverlayOnButton(ax::Object* button0);                // -[MLinker loadButtonOverlayOnButton:]
    void backButtonPressed();                                           // -[MLinker backButtonPressed]
    void modifyMenuWithEnabledValue(ax::Object* menu0, bool value1);    // -[MLinker modifyMenu:withEnabledValue:]
    void setComment(ax::Object* comment0);                              // -[MLinker setComment:]
    void activateMenu();                                                // -[MLinker activateMenu]
    void deactivateMenu();                                              // -[MLinker deactivateMenu]
    void activateBackMenu();                                            // -[MLinker activateBackMenu]
    void deactivateBackMenu();                                          // -[MLinker deactivateBackMenu]
    void closePartyInfoDialog();                                        // -[MLinker closePartyInfoDialog]
    void loadMessageWithText(const std::string& text0);                 // -[MLinker loadMessageWithText:]
    void closeMessageDialog();                                          // -[MLinker closeMessageDialog]
    ax::Object* getBackButton();                                        // -[MLinker getBackButton]
    ax::Object* getMenu();                                              // -[MLinker getMenu]
    void showSavedConfirmationDialog();                                 // -[MLinker showSavedConfirmationDialog]
    void closeSaveConfirmationDialog();                                 // -[MLinker closeSaveConfirmationDialog]
    ax::Object* getBars();                                              // -[MLinker getBars]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[MLinker ccTouchesEnded:withEvent:]
    ax::Sprite* savedConfirmationDialog() const
    {
        return _savedConfirmationDialog;
    }  // PORT: -[MLinker savedConfirmationDialog] (generated)
    void setSavedConfirmationDialog(ax::Sprite* v)
    {
        _savedConfirmationDialog = v;
    }                           // PORT: -[MLinker setSavedConfirmationDialog:] (generated)
    static ax::Scene* scene();  // +[MLinker scene]

protected:
    ax::MenuItemImage* _backButton{nullptr};        // 0xec
    ax::Menu* _menu{nullptr};                       // 0xf0
    MLinkerProfile* _profileDialog{nullptr};        // 0xf4
    MLinkerDatabase* _databaseDialog{nullptr};      // 0xf8
    MLinkerSettings* _settingsDialog{nullptr};      // 0xfc
    MLinkerParty* _partyDialog{nullptr};            // 0x100
    MLinkerArena* _arenaDialog{nullptr};            // 0x104
    MLinkerData* _dataDialog{nullptr};              // 0x108
    ax::Layer* _activeDialog{nullptr};              // 0x10c
    ax::Sprite* _buttonOverlay{nullptr};            // 0x110
    ax::Label* _comment{nullptr};                   // 0x114
    ax::Sprite* _menuBox{nullptr};                  // 0x118
    ax::Sprite* _title{nullptr};                    // 0x11c
    bool _itemMode{};                               // 0x120
    ax::Sprite* _message{nullptr};                  // 0x124
    ax::Sprite* _blackBackground{nullptr};          // 0x128
    ax::Sprite* _titleBar{nullptr};                 // 0x12c
    ax::Sprite* _commentBar{nullptr};               // 0x130
    ax::Sprite* _savedConfirmationDialog{nullptr};  // 0x134
    ShoppingBars* _bars{nullptr};                   // 0x138
    bool _usingIPad{};                              // 0x13c
    std::string _savedBGM{};                        // 0x140
};
}  // namespace mm
