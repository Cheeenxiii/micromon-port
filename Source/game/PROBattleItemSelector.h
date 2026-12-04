#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleItemSelector : public ax::Layer
{
public:
    PROBattleItemSelector()           = default;
    ~PROBattleItemSelector() override = default;

    bool init() override;                          // -[PROBattleItemSelector init]
    void loadItemsToDisplay();                     // -[PROBattleItemSelector loadItemsToDisplay]
    void loadBackground();                         // -[PROBattleItemSelector loadBackground]
    void loadSlots();                              // -[PROBattleItemSelector loadSlots]
    void loadScroller();                           // -[PROBattleItemSelector loadScroller]
    void loadSelectionBoxOnSlot(ax::Node* slot0);  // -[PROBattleItemSelector loadSelectionBoxOnSlot:]
    void slotPressed(ax::Object* pressed0);        // -[PROBattleItemSelector slotPressed:]
    int numberOfScrollerSteps();                   // -[PROBattleItemSelector numberOfScrollerSteps]
    void upButton();                               // -[PROBattleItemSelector upButton]
    void downButton();                             // -[PROBattleItemSelector downButton]
    void tryToUseCurrentItem();                    // -[PROBattleItemSelector tryToUseCurrentItem]

    const ax::ValueVector& itemsToDisplay() const { return _itemsToDisplay; }
    ax::Menu* slotsMenu() const { return _slotsMenu; }

protected:
    ax::ValueVector _itemsToDisplay{};        // 0xec
    ax::Sprite* _background{nullptr};         // 0xf0
    ax::Menu* _slotsMenu{nullptr};            // 0xf4
    PROVerticalScroller* _scroller{nullptr};  // 0xf8
    ax::Sprite* _selectionBox{nullptr};       // 0xfc
    int _chosenIndex{};                       // 0x100
    bool _usingIPad{};                        // 0x104
};
}  // namespace mm
