#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AgoraItemViewer : public ax::Layer
{
public:
    AgoraItemViewer()           = default;
    ~AgoraItemViewer() override = default;

    bool initWithMode(const std::string& mode0);  // -[AgoraItemViewer initWithMode:]
    void onEnter() override;                      // -[AgoraItemViewer onEnter]
    void loadCategoryMenu();                      // -[AgoraItemViewer loadCategoryMenu]
    void loadSlots();                             // -[AgoraItemViewer loadSlots]
    void loadSlotCursorAtIndex(int index0);       // -[AgoraItemViewer loadSlotCursorAtIndex:]
    void loadScroller();                          // -[AgoraItemViewer loadScroller]
    void loadBuyDialog();                         // -[AgoraItemViewer loadBuyDialog]
    void loadSellDialog();                        // -[AgoraItemViewer loadSellDialog]
    std::string categoryTabWithNameAndTag(const std::string& name0,
                                          int tag1);          // -[AgoraItemViewer categoryTabWithName:andTag:]
    void categoryButtonPressed(const std::string& pressed0);  // -[AgoraItemViewer categoryButtonPressed:]
    void slotPressed(ax::Object* pressed0);                   // -[AgoraItemViewer slotPressed:]
    void attachInfoToSlotFromItem(const ax::ValueVector& slot0,
                                  const ax::ValueVector& item1);      // -[AgoraItemViewer attachInfoToSlot:fromItem:]
    int numberOfScrollerSteps();                                      // -[AgoraItemViewer numberOfScrollerSteps]
    void upButton();                                                  // -[AgoraItemViewer upButton]
    void downButton();                                                // -[AgoraItemViewer downButton]
    ax::ValueMap currentItemData();                                   // -[AgoraItemViewer currentItemData]
    void itemBoughtOrSold();                                          // -[AgoraItemViewer itemBoughtOrSold]
    void messageDialogGone();                                         // -[AgoraItemViewer messageDialogGone]
    void cancelButtonPressed();                                       // -[AgoraItemViewer cancelButtonPressed]
    void modifyMenuWithEnabledValue(ax::Object* menu0, bool value1);  // -[AgoraItemViewer modifyMenu:withEnabledValue:]

protected:
    std::string _mode{};                          // 0xec
    ax::ValueVector _itemsToDisplay{};            // 0xf0
    ax::Menu* _categoryMenu{nullptr};             // 0xf4
    ax::Menu* _slotsMenu{nullptr};                // 0xf8
    ax::Sprite* _slotsBox{nullptr};               // 0xfc
    int _scrollbarIndex{};                        // 0x100
    int _categoryIndex{};                         // 0x104
    int _slotIndex{};                             // 0x108
    int _numberOfItemsBeingDisplayed{};           // 0x10c
    int _totalNumberOfItems{};                    // 0x110
    ax::Sprite* _slotCursor{nullptr};             // 0x114
    PROVerticalScroller* _scroller{nullptr};      // 0x118
    AgoraBuySellDialog* _buySellDialog{nullptr};  // 0x11c
    bool _usingIPad{};                            // 0x120
};
}  // namespace mm
