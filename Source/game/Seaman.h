#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Seaman : public ax::Layer
{
public:
    Seaman() = default;
    ~Seaman() override;

    bool init() override;              // -[Seaman init]
    void loadOcean();                  // -[Seaman loadOcean]
    void loadBoat();                   // -[Seaman loadBoat]
    void loadWheel();                  // -[Seaman loadWheel]
    void spawnSmoke();                 // -[Seaman spawnSmoke]
    void spawnSplashes();              // -[Seaman spawnSplashes]
    void killSmoke(ax::Node* smoke0);  // -[Seaman killSmoke:]
    void playSound();                  // -[Seaman playSound]

protected:
    ax::Sprite* _boat{nullptr};            // 0xec
    ax::Sprite* _wheel{nullptr};           // 0xf0
    ax::Sprite* _ocean{nullptr};           // 0xf4
    ax::SpriteBatchNode* _batch{nullptr};  // 0xf8
    int _timesSoundPlayed{};               // 0xfc
    bool _usingIPad{};                     // 0x100
};
}  // namespace mm
