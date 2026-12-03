#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleStatus : public ax::Node
{
public:
    PROBattleStatus()           = default;
    ~PROBattleStatus() override = default;

    bool initWithDirection(const std::string& direction0);          // -[PROBattleStatus initWithDirection:]
    void loadBackground();                                          // -[PROBattleStatus loadBackground]
    void loadFields();                                              // -[PROBattleStatus loadFields]
    void loadWithData(const ax::ValueMap& data0);                   // -[PROBattleStatus loadWithData:]
    ax::Sprite* spriteForStatusEffect(const std::string& effect0);  // -[PROBattleStatus spriteForStatusEffect:]
    ax::ValueVector bufferIconFileNamesForMicromon(
        const ax::ValueMap& micromon0);  // -[PROBattleStatus bufferIconFileNamesForMicromon:]
    bool hasBufferOfTypeForMicromon(const std::string& type0,
                                    const ax::ValueMap& micromon1);  // -[PROBattleStatus hasBufferOfType:forMicromon:]
    PROBattleBuffers* buffers();                                     // -[PROBattleStatus buffers]
    void startMoving();                                              // -[PROBattleStatus startMoving]
    void stopMoving();                                               // -[PROBattleStatus stopMoving]

protected:
    ax::Sprite* _background{nullptr};        // 0xe8
    std::string _direction{};                // 0xec
    ax::ValueMap _information{};             // 0xf0
    PROBar* _hpBar{nullptr};                 // 0xf4
    PROBar* _staminaBar{nullptr};            // 0xf8
    ax::Label* _nameLabel{nullptr};          // 0xfc
    ax::Label* _levelLabel{nullptr};         // 0x100
    ax::Label* _hpLabel{nullptr};            // 0x104
    ax::Label* _growthLabel{nullptr};        // 0x108
    RatingStarsBar* _starsBar{nullptr};      // 0x10c
    ax::Vec2 _originalBackgroundPosition{};  // 0x110
    ax::Sprite* _qualitySprite{nullptr};     // 0x118
    ax::Sprite* _elementSprite{nullptr};     // 0x11c
    ax::Sprite* _capturedSprite{nullptr};    // 0x120
    bool _usingIPad{};                       // 0x124
};
}  // namespace mm
