#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerSettings : public ax::Layer
{
public:
    MLinkerSettings()           = default;
    ~MLinkerSettings() override = default;

    bool init() override;        // -[MLinkerSettings init]
    void onEnter() override;     // -[MLinkerSettings onEnter]
    void loadBackground();       // -[MLinkerSettings loadBackground]
    void loadBars();             // -[MLinkerSettings loadBars]
    void loadDots();             // -[MLinkerSettings loadDots]
    void loadButtons();          // -[MLinkerSettings loadButtons]
    void soundLeft();            // -[MLinkerSettings soundLeft]
    void soundRight();           // -[MLinkerSettings soundRight]
    void musicLeft();            // -[MLinkerSettings musicLeft]
    void musicRight();           // -[MLinkerSettings musicRight]
    void vibrationBoxPressed();  // -[MLinkerSettings vibrationBoxPressed]
    ax::ValueVector lastVisibleDotFromArray(
        const ax::ValueVector& array0);  // -[MLinkerSettings lastVisibleDotFromArray:]
    ax::ValueVector firstInvisibleDotFromArray(
        const ax::ValueVector& array0);  // -[MLinkerSettings firstInvisibleDotFromArray:]

protected:
    ax::Sprite* _background{nullptr};      // 0xec
    ax::Sprite* _soundBar{nullptr};        // 0xf0
    ax::Sprite* _musicBar{nullptr};        // 0xf4
    ax::ValueVector _soundDots{};          // 0xf8
    ax::ValueVector _musicDots{};          // 0xfc
    ax::Menu* _soundMenu{nullptr};         // 0x100
    ax::Menu* _musicMenu{nullptr};         // 0x104
    ax::Menu* _vibrationMenu{nullptr};     // 0x108
    ax::Sprite* _vibrationCheck{nullptr};  // 0x10c
    bool _usingIPad{};                     // 0x110
};
}  // namespace mm
