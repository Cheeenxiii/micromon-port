#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleChipsCurrencies : public ax::Layer
{
public:
    PROBattleChipsCurrencies()           = default;
    ~PROBattleChipsCurrencies() override = default;

    bool init() override;   // -[PROBattleChipsCurrencies init]
    void loadBackground();  // -[PROBattleChipsCurrencies loadBackground]
    void loadButton();      // -[PROBattleChipsCurrencies loadButton]
    void loadLabels();      // -[PROBattleChipsCurrencies loadLabels]
    void updateLabels();    // -[PROBattleChipsCurrencies updateLabels]
    void plusPressed();     // -[PROBattleChipsCurrencies plusPressed]
    void disable();         // -[PROBattleChipsCurrencies disable]
    void enable();          // -[PROBattleChipsCurrencies enable]

protected:
    ax::MenuItemImage* _plus{nullptr};  // 0xec
    ax::Sprite* _goldSlot{nullptr};     // 0xf0
    ax::Sprite* _diamondSlot{nullptr};  // 0xf4
    ax::Label* _goldLabel{nullptr};     // 0xf8
    ax::Label* _diamondLabel{nullptr};  // 0xfc
    bool _usingIPad{};                  // 0x100
};
}  // namespace mm
