#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ItemPage : public ax::Node
{
public:
    ItemPage()           = default;
    ~ItemPage() override = default;

    bool initWithItems(const ax::ValueVector& items0);  // -[ItemPage initWithItems:]
    void loadBackground();                              // -[ItemPage loadBackground]
    void loadItems();                                   // -[ItemPage loadItems]
    void loadArrowsMenu();                              // -[ItemPage loadArrowsMenu]
    void buttonPressed(ax::Object* pressed0);           // -[ItemPage buttonPressed:]
    void rightArrowPressed();                           // -[ItemPage rightArrowPressed]
    void leftArrowPressed();                            // -[ItemPage leftArrowPressed]
    ax::MenuItemImage* itemButtonForItemWithTag(const std::string& item0,
                                                int tag1);  // -[ItemPage itemButtonForItem:withTag:]
    void setMenuActive(bool active0);                       // -[ItemPage setMenuActive:]
    ax::Node* backpackScene();                              // -[ItemPage backpackScene]
    std::string getFirstItemName();                         // -[ItemPage getFirstItemName]
    std::string getCurrentItemName();                       // -[ItemPage getCurrentItemName]
    ax::Object* getRightArrow();                            // -[ItemPage getRightArrow]
    ax::Object* getLeftArrow();                             // -[ItemPage getLeftArrow]

protected:
    ax::Sprite* _background{nullptr};         // 0xe8
    ax::Menu* _menu{nullptr};                 // 0xec
    ax::Sprite* _selectionBox{nullptr};       // 0xf0
    ax::ValueVector _itemsToDisplay{};        // 0xf4
    int _selectedItem{};                      // 0xf8
    ax::Menu* _arrowsMenu{nullptr};           // 0xfc
    ax::MenuItemImage* _rightArrow{nullptr};  // 0x100
    ax::MenuItemImage* _leftArrow{nullptr};   // 0x104
    bool _usingIPad{};                        // 0x108
};
}  // namespace mm
