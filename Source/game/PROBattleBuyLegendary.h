#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleBuyLegendary : public ax::Layer
{
public:
    PROBattleBuyLegendary()           = default;
    ~PROBattleBuyLegendary() override = default;

    bool init() override;         // -[PROBattleBuyLegendary init]
    void loadDialog();            // -[PROBattleBuyLegendary loadDialog]
    void loadQuantitySelector();  // -[PROBattleBuyLegendary loadQuantitySelector]
    void loadInfoLabels();        // -[PROBattleBuyLegendary loadInfoLabels]
    void loadOKButton();          // -[PROBattleBuyLegendary loadOKButton]
    void loadBackButton();        // -[PROBattleBuyLegendary loadBackButton]
    void okButtonPressed();       // -[PROBattleBuyLegendary okButtonPressed]
    void backButtonPressed();     // -[PROBattleBuyLegendary backButtonPressed]
    void updateInfoLabels();      // -[PROBattleBuyLegendary updateInfoLabels]
    void upButtonPressed();       // -[PROBattleBuyLegendary upButtonPressed]
    void downButtonPressed();     // -[PROBattleBuyLegendary downButtonPressed]
    void openMissingDialog();     // -[PROBattleBuyLegendary openMissingDialog]
    void cancelMissingDialog();   // -[PROBattleBuyLegendary cancelMissingDialog]

protected:
    ax::Sprite* _dialog{nullptr};                                 // 0xec
    int _quantity{};                                              // 0xf0
    ax::Label* _quantityLabel{nullptr};                           // 0xf4
    ax::MenuItemImage* _upButton{nullptr};                        // 0xf8
    ax::MenuItemImage* _downButton{nullptr};                      // 0xfc
    ax::Label* _infoDiamondsLabel{nullptr};                       // 0x100
    ax::Label* _infoRequiredLabel{nullptr};                       // 0x104
    ax::Label* _infoNotEnoughLabel{nullptr};                      // 0x108
    ax::MenuItemImage* _okButton{nullptr};                        // 0x10c
    ax::MenuItemImage* _backButton{nullptr};                      // 0x110
    PROBattleBuyLegendaryMissingDialog* _missingDialog{nullptr};  // 0x114
};
}  // namespace mm
