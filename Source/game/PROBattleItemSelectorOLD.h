#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleItemSelectorOLD : public ax::Node
{
public:
    PROBattleItemSelectorOLD()           = default;
    ~PROBattleItemSelectorOLD() override = default;

    bool init() override;                                    // -[PROBattleItemSelectorOLD init]
    void loadItemsMenu();                                    // -[PROBattleItemSelectorOLD loadItemsMenu]
    void loadCategoryMenu();                                 // -[PROBattleItemSelectorOLD loadCategoryMenu]
    void loadBackMenu();                                     // -[PROBattleItemSelectorOLD loadBackMenu]
    ax::Object* slotForItemNamed(ax::Object* named0);        // -[PROBattleItemSelectorOLD slotForItemNamed:]
    void itemSlotPressed(ax::Object* pressed0);              // -[PROBattleItemSelectorOLD itemSlotPressed:]
    void loadConfirmationMenu();                             // -[PROBattleItemSelectorOLD loadConfirmationMenu]
    void confirmationMenuYes(ax::Object* yes0);              // -[PROBattleItemSelectorOLD confirmationMenuYes:]
    void confirmationMenuNo(ax::Object* no0);                // -[PROBattleItemSelectorOLD confirmationMenuNo:]
    void closeConfirmationMenu();                            // -[PROBattleItemSelectorOLD closeConfirmationMenu]
    void itemsCategoryPressed(const std::string& pressed0);  // -[PROBattleItemSelectorOLD itemsCategoryPressed:]
    void chipsCategoryPressed(const std::string& pressed0);  // -[PROBattleItemSelectorOLD chipsCategoryPressed:]
    void scrollLayerMoved(ax::Object* moved0);               // -[PROBattleItemSelectorOLD scrollLayerMoved:]
    void updateScrollBar();                                  // -[PROBattleItemSelectorOLD updateScrollBar]
    void backButtonPressed(ax::Object* pressed0);            // -[PROBattleItemSelectorOLD backButtonPressed:]
    ax::Object* battleMenu();                                // -[PROBattleItemSelectorOLD battleMenu]
    ax::Object* battleScene();                               // -[PROBattleItemSelectorOLD battleScene]

protected:
    ax::Node* /*CCScrollLayer*/ _scrollLayer{};  // 0xe8
    ax::Menu* _itemsMenu{nullptr};               // 0xec
    ax::Menu* _categoryMenu{nullptr};            // 0xf0
    ax::Menu* _backMenu{nullptr};                // 0xf4
    ax::Sprite* _slotOverlay{nullptr};           // 0xf8
    std::string _category{};                     // 0xfc
    ax::Sprite* _confirmationBG{nullptr};        // 0x100
    ax::Menu* _confirmationMenu{nullptr};        // 0x104
    PROScrollBar* _scrollBar{nullptr};           // 0x108
    ax::ValueVector _itemNames{};                // 0x10c
    ax::Node* _selectedItemSlot{nullptr};        // 0x110
};
}  // namespace mm
