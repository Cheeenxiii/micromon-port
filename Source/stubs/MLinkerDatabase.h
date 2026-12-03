#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerDatabase : public ax::Layer
{
public:
    MLinkerDatabase()           = default;
    ~MLinkerDatabase() override = default;

    bool init() override;                                  // -[MLinkerDatabase init]
    void onEnter() override;                               // -[MLinkerDatabase onEnter]
    void loadBackground();                                 // -[MLinkerDatabase loadBackground]
    void loadScroller();                                   // -[MLinkerDatabase loadScroller]
    void loadSlots();                                      // -[MLinkerDatabase loadSlots]
    void loadArrows();                                     // -[MLinkerDatabase loadArrows]
    void loadOverlayOnSlot(const ax::ValueVector& slot0);  // -[MLinkerDatabase loadOverlayOnSlot:]
    void slotPressed(ax::Object* pressed0);                // -[MLinkerDatabase slotPressed:]
    void upButton();                                       // -[MLinkerDatabase upButton]
    void downButton();                                     // -[MLinkerDatabase downButton]
    int numberOfScrollerSteps();                           // -[MLinkerDatabase numberOfScrollerSteps]
    void updateArrows();                                   // -[MLinkerDatabase updateArrows]
    void closeInfoDialog();                                // -[MLinkerDatabase closeInfoDialog]

protected:
    ax::Sprite* _background{nullptr};                 // 0xec
    PROVerticalScroller* _scroller{nullptr};          // 0xf0
    ax::Menu* _slotsMenu{nullptr};                    // 0xf4
    MLinkerDatabaseInfoDialog* _infoDialog{nullptr};  // 0xf8
    ax::Sprite* _upArrow{nullptr};                    // 0xfc
    ax::Sprite* _downArrow{nullptr};                  // 0x100
    ax::Sprite* _slotOverlay{nullptr};                // 0x104
    ax::Sprite* _handCursor{nullptr};                 // 0x108
    int _selectedIndex{};                             // 0x10c
    bool _usingIPad{};                                // 0x110
};
}  // namespace mm
