#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SafariTimer : public ax::Layer
{
public:
    SafariTimer()           = default;
    ~SafariTimer() override = default;

    bool init() override;                        // -[SafariTimer init]
    void loadTimer();                            // -[SafariTimer loadTimer]
    void updateTimer();                          // -[SafariTimer updateTimer]
    void pause() override;                       // -[SafariTimer pause]
    void resume() override;                      // -[SafariTimer resume]
    bool finished() const { return _finished; }  // PORT: -[SafariTimer finished] (generated)

protected:
    ax::Sprite* _sprite{nullptr};  // 0xec
    ax::Label* _label{nullptr};    // 0xf0
    bool _usingIPad{};             // 0xf4
    int _minutes{};                // 0xf8
    int _seconds{};                // 0xfc
    bool _finished{};              // 0x100
    bool _working{};               // 0x101
};
}  // namespace mm
