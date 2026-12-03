#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleBuyLegendaryMissingDialog : public ax::Layer
{
public:
    PROBattleBuyLegendaryMissingDialog()           = default;
    ~PROBattleBuyLegendaryMissingDialog() override = default;

    bool init() override;  // -[PROBattleBuyLegendaryMissingDialog init]
    void loadDialog();     // -[PROBattleBuyLegendaryMissingDialog loadDialog]
    void loadMenu();       // -[PROBattleBuyLegendaryMissingDialog loadMenu]
    void yesPressed();     // -[PROBattleBuyLegendaryMissingDialog yesPressed]
    void noPressed();      // -[PROBattleBuyLegendaryMissingDialog noPressed]

protected:
    ax::Sprite* _dialog{nullptr};  // 0xec
};
}  // namespace mm
