#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattlePartySelector : public ax::Layer
{
public:
    PROBattlePartySelector()           = default;
    ~PROBattlePartySelector() override = default;

    bool initWithMode(const std::string& mode0);  // -[PROBattlePartySelector initWithMode:]
    void onEnter() override;                      // -[PROBattlePartySelector onEnter]
    void loadBackground();                        // -[PROBattlePartySelector loadBackground]
    void loadMonsters();                          // -[PROBattlePartySelector loadMonsters]
    void refreshBars();                           // -[PROBattlePartySelector refreshBars]
    void killSprite(ax::Node* sprite0);           // -[PROBattlePartySelector killSprite:]
    void showHandCursorOnAllSlots();              // -[PROBattlePartySelector showHandCursorOnAllSlots]
    void destroy();                               // -[PROBattlePartySelector destroy]
    void loadMenu();                              // -[PROBattlePartySelector loadMenu]
    ax::MenuItemImage* slotForMonsterData(const ax::ValueMap& data0);  // -[PROBattlePartySelector slotForMonsterData:]
    void monsterSlotPressed(ax::Object* pressed0);                     // -[PROBattlePartySelector monsterSlotPressed:]
    void backButtonPressed();                                          // -[PROBattlePartySelector backButtonPressed]
    void showMessageWithText(const std::string& text0);                // -[PROBattlePartySelector showMessageWithText:]
    PROBattleMenu* battleMenu();                                       // -[PROBattlePartySelector battleMenu]
    PROBattleScene* battleScene();                                     // -[PROBattlePartySelector battleScene]
    void setItemName(const std::string& name0);                        // -[PROBattlePartySelector setItemName:]
    void showConfirmationWithText(const ax::ValueVector& text0);  // -[PROBattlePartySelector showConfirmationWithText:]
    void confirmationYesPressed();                                // -[PROBattlePartySelector confirmationYesPressed]
    void confirmationNoPressed();                                 // -[PROBattlePartySelector confirmationNoPressed]
    void closeConfirmationBox();                                  // -[PROBattlePartySelector closeConfirmationBox]
    ax::Menu* getMenu();                                          // -[PROBattlePartySelector getMenu]
    const std::string& mode() const { return _mode; }
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PROBattlePartySelector ccTouchesEnded:withEvent:]
    void modifyMenuWithEnabledValue(ax::Menu* menu0,
                                    bool value1);  // -[PROBattlePartySelector modifyMenu:withEnabledValue:]

protected:
    ax::Sprite* _background{nullptr};     // 0xec
    ax::Menu* _menu{nullptr};             // 0xf0
    std::string _mode{};                  // 0xf4
    ax::ValueVector* _monsters{nullptr};  // 0xf8, the battle scene's party list (shared, not copied)
    ax::Sprite* _msg{nullptr};            // 0xfc
    std::string _itemName{};              // 0x100
    ax::Sprite* _confirmation{nullptr};   // 0x104
    bool _usingIPad{};                    // 0x108
    bool _loadedOnce{};                   // 0x109
};
}  // namespace mm
