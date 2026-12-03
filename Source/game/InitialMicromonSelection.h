#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class InitialMicromonSelection : public ax::Layer
{
public:
    InitialMicromonSelection()           = default;
    ~InitialMicromonSelection() override = default;

    bool init() override;                   // -[InitialMicromonSelection init]
    void onEnter() override;                // -[InitialMicromonSelection onEnter]
    void loadBackground();                  // -[InitialMicromonSelection loadBackground]
    void loadDialog();                      // -[InitialMicromonSelection loadDialog]
    void loadSlots();                       // -[InitialMicromonSelection loadSlots]
    void loadInfo();                        // -[InitialMicromonSelection loadInfo]
    void loadConfirmation();                // -[InitialMicromonSelection loadConfirmation]
    void slotPressed(ax::Node* pressed0);   // -[InitialMicromonSelection slotPressed:]
    void takeButton(ax::Node* button0);     // -[InitialMicromonSelection takeButton:]
    void backButton(ax::Node* button0);     // -[InitialMicromonSelection backButton:]
    void yesButton();                       // -[InitialMicromonSelection yesButton]
    void noButton();                        // -[InitialMicromonSelection noButton]
    void checkForSlotPress();               // -[InitialMicromonSelection checkForSlotPress]
    void setAllSlotsToDefault();            // -[InitialMicromonSelection setAllSlotsToDefault]
    void setSlotToSelected(int selected0);  // -[InitialMicromonSelection setSlotToSelected:]
    static ax::Scene* scene();              // +[InitialMicromonSelection scene]

protected:
    int _index{};                          // 0xec
    std::vector<std::string> _monsters{};  // 0xf0 (names of the starters)
    ax::Sprite* _background{nullptr};      // 0xf4
    ax::Sprite* _dialog{nullptr};          // 0xf8
    ax::Menu* _slotsMenu{nullptr};         // 0xfc
    ax::Sprite* _info{nullptr};            // 0x100
    ax::Sprite* _blackScreen{nullptr};     // 0x104
    ax::Sprite* _confirmation{nullptr};    // 0x108
    ax::Menu* _confirmationMenu{nullptr};  // 0x10c
    bool _usingIPad{};                     // 0x110
    bool _showingStarterScene{};           // 0x111
    bool _loadedOnce{};                    // 0x112
};
}  // namespace mm
