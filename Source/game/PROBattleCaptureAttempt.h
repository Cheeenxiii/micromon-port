#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleCaptureAttempt : public ax::Layer
{
public:
    PROBattleCaptureAttempt()           = default;
    ~PROBattleCaptureAttempt() override = default;

    bool initWithChipItemNameAndChancesAndMicromonName(
        const std::string& name0,
        float chances1,
        const std::string& name2);  // -[PROBattleCaptureAttempt initWithChipItemName:andChances:andMicromonName:]
    void showDex();                 // -[PROBattleCaptureAttempt showDex]
    void vibrateDexWithIntensity(int intensity0);  // -[PROBattleCaptureAttempt vibrateDexWithIntensity:]
    void showMonster();                            // -[PROBattleCaptureAttempt showMonster]
    void showBar();                                // -[PROBattleCaptureAttempt showBar]
    void decideSuccess();                          // -[PROBattleCaptureAttempt decideSuccess]
    void fillBar();                                // -[PROBattleCaptureAttempt fillBar]
    void reportResult();                           // -[PROBattleCaptureAttempt reportResult]
    void setLabel(const std::string& label0);      // -[PROBattleCaptureAttempt setLabel:]
    void segmentMade();                            // -[PROBattleCaptureAttempt segmentMade]
    void sound();                                  // -[PROBattleCaptureAttempt sound]

protected:
    std::string _chip{};                  // 0xec
    float _chances{};                     // 0xf0
    ax::Sprite* _dexSprite{nullptr};      // 0xf4
    ax::Sprite* _monsterSprite{nullptr};  // 0xf8
    ax::Sprite* _barOverlay{nullptr};     // 0xfc
    ax::Sprite* _bar{nullptr};            // 0x100
    bool _success{};                      // 0x104
    int _growthTarget{};                  // 0x108
    std::string _name{};                  // 0x10c
    ax::Label* _label{nullptr};           // 0x110
    int _segment{};                       // 0x114
    bool _usingIPad{};                    // 0x118
};
}  // namespace mm
