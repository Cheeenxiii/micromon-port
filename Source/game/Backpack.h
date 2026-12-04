#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/ItemPage.h"

namespace mm
{
class Backpack : public ax::Layer
{
public:
    Backpack()           = default;
    ~Backpack() override = default;

    bool init() override;                                            // -[Backpack init]
    void updateTrainerTimers();                                      // -[Backpack updateTrainerTimers]
    void onEnter() override;                                         // -[Backpack onEnter]
    void onExit() override;                                          // -[Backpack onExit]
    void loadBars();                                                 // -[Backpack loadBars]
    void loadBackground();                                           // -[Backpack loadBackground]
    void loadDescriptionBar();                                       // -[Backpack loadDescriptionBar]
    void loadMenu();                                                 // -[Backpack loadMenu]
    void loadBackButton();                                           // -[Backpack loadBackButton]
    void loadItemPagesForCategory(const std::string& category0);     // -[Backpack loadItemPagesForCategory:]
    void loadPageIndicator();                                        // -[Backpack loadPageIndicator]
    void loadItemDialogForItem(const std::string& item0);            // -[Backpack loadItemDialogForItem:]
    void categoryButtonPressed(ax::Object* pressed0);                // -[Backpack categoryButtonPressed:]
    void cancelItemDialog();                                         // -[Backpack cancelItemDialog]
    void loadBlackScreen();                                          // -[Backpack loadBlackScreen]
    void movePages(const ax::Vec2& pages0);                          // -[Backpack movePages:]
    void arrowButtonPressed(ax::Object* pressed0);                   // -[Backpack arrowButtonPressed:]
    void updateArrowButtonAvailability();                            // -[Backpack updateArrowButtonAvailability]
    void finishedMovingPages();                                      // -[Backpack finishedMovingPages]
    void itemConfirmed(const std::string& confirmed0);               // -[Backpack itemConfirmed:]
    void itemSelected(const std::string& selected0);                 // -[Backpack itemSelected:]
    void refreshCategoryPages();                                     // -[Backpack refreshCategoryPages]
    ax::ValueVector itemsForCategory(const std::string& category0);  // -[Backpack itemsForCategory:]
    ax::ValueVector itemPageDistributionForCategory(
        const std::string& category0);                              // -[Backpack itemPageDistributionForCategory:]
    void backButtonPressed();                                       // -[Backpack backButtonPressed]
    void disableMenu();                                             // -[Backpack disableMenu]
    void enableMenu();                                              // -[Backpack enableMenu]
    void itemWasUsed();                                             // -[Backpack itemWasUsed]
    void modifyMenuWithEnabledValue(ax::Node* menu0, bool value1);  // -[Backpack modifyMenu:withEnabledValue:]
    void mlinkerPartyCancel();                                      // -[Backpack mlinkerPartyCancel]
    BackpackItemDialog* itemDialog() const { return _itemDialog; }  // PORT: -[Backpack itemDialog] (generated)
    void setItemDialog(BackpackItemDialog* v) { _itemDialog = v; }  // PORT: -[Backpack setItemDialog:] (generated)
    static ax::Scene* scene();                                      // +[Backpack scene]

protected:
    int _categoryIndex{};                                 // 0xec
    int _pageIndex{};                                     // 0xf0
    ax::Menu* _menu{nullptr};                             // 0xf4
    BackpackItemDescription* _descriptionBar{nullptr};    // 0xf8
    ItemDexViewerPageIndicator* _pageIndicator{nullptr};  // 0xfc
    BackpackItemDialog* _itemDialog{nullptr};             // 0x100
    ax::Sprite* _blackScreen{nullptr};                    // 0x104
    ax::Vector<ItemPage*> _itemPages{};                   // 0x108
    ax::ValueVector _systemCategoryNames{};               // 0x10c
    std::string _lastCategoryName{};                      // 0x110
    std::string _source{};                                // 0x114
    ax::MenuItemImage* _backButton{nullptr};              // 0x118
    ax::MenuItemImage* _chipsButton{nullptr};             // 0x11c
    ax::MenuItemImage* _lootButton{nullptr};              // 0x120
    ax::MenuItemImage* _itemsButton{nullptr};             // 0x124
    ax::MenuItemImage* _otherButton{nullptr};             // 0x128
    ShoppingBars* _bars{nullptr};                         // 0x12c
    bool _usingIPad{};                                    // 0x130
};
}  // namespace mm
