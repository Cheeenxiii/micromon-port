#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class BackpackItemDiscardDialog : public ax::Node
{
public:
    BackpackItemDiscardDialog()           = default;
    ~BackpackItemDiscardDialog() override = default;

    bool initWithItem(const ax::ValueVector& item0);  // -[BackpackItemDiscardDialog initWithItem:]
    void onEnter() override;                          // -[BackpackItemDiscardDialog onEnter]
    void calculateMaxQuantityToDiscardValue();        // -[BackpackItemDiscardDialog calculateMaxQuantityToDiscardValue]
    void loadDialogWindow();                          // -[BackpackItemDiscardDialog loadDialogWindow]
    void loadItemIcon();                              // -[BackpackItemDiscardDialog loadItemIcon]
    void loadItemName();                              // -[BackpackItemDiscardDialog loadItemName]
    void loadItemDescription();                       // -[BackpackItemDiscardDialog loadItemDescription]
    void loadItemQuantity();                          // -[BackpackItemDiscardDialog loadItemQuantity]
    void loadItemQuantityToDiscard();                 // -[BackpackItemDiscardDialog loadItemQuantityToDiscard]
    void loadActionButtons();                         // -[BackpackItemDiscardDialog loadActionButtons]
    void loadArrowButton(ax::Object* button0);        // -[BackpackItemDiscardDialog loadArrowButton:]
    void loadDiscardButton();                         // -[BackpackItemDiscardDialog loadDiscardButton]
    void loadCancelButton();                          // -[BackpackItemDiscardDialog loadCancelButton]
    void arrowButtonPressed(ax::Object* pressed0);    // -[BackpackItemDiscardDialog arrowButtonPressed:]
    void discardButtonPressed(ax::Object* pressed0);  // -[BackpackItemDiscardDialog discardButtonPressed:]
    void cancelButtonPressed(ax::Object* pressed0);   // -[BackpackItemDiscardDialog cancelButtonPressed:]
    void updateArrows();                              // -[BackpackItemDiscardDialog updateArrows]

protected:
    ax::Menu* _menu{nullptr};                  // 0xe8
    ax::Sprite* _dialog{nullptr};              // 0xec
    ax::Label* _itemsToDiscardLabel{nullptr};  // 0xf0
    std::string _item{};                       // 0xf4
    int _quantityToDiscard{};                  // 0xf8
    int _maxQuantity{};                        // 0xfc
    bool _usingIPad{};                         // 0x100
};
}  // namespace mm
