#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CanisterTracker : public ax::Layer
{
public:
    CanisterTracker()           = default;
    ~CanisterTracker() override = default;

    bool init() override;                     // -[CanisterTracker init]
    void loadBackground();                    // -[CanisterTracker loadBackground]
    void loadCanisterBars();                  // -[CanisterTracker loadCanisterBars]
    void loadCanisterBasicBar();              // -[CanisterTracker loadCanisterBasicBar]
    void loadCanisterLoading();               // -[CanisterTracker loadCanisterLoading]
    void loadOverlay();                       // -[CanisterTracker loadOverlay]
    void fillBasicBar();                      // -[CanisterTracker fillBasicBar]
    void emptyBasicBar();                     // -[CanisterTracker emptyBasicBar]
    void refresh();                           // -[CanisterTracker refresh]
    void doEcho();                            // -[CanisterTracker doEcho]
    void echoFromSprite(ax::Sprite* sprite);  // -[CanisterTracker echoFromSprite:]
    void killNode(ax::Node* node);            // -[CanisterTracker killNode:]

protected:
    ax::Sprite* _background{nullptr};        // 0xec
    ax::Sprite* _canisterBars{nullptr};      // 0xf0
    ax::Sprite* _canisterBasicBar{nullptr};  // 0xf4
    ax::Sprite* _overlay{nullptr};           // 0xf8
    ax::Sprite* _loading{nullptr};           // 0xfc
    int _canisterValue{};                    // 0x100
};
}  // namespace mm
