#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryNavigation : public ax::Layer
{
public:
    HatcheryNavigation()           = default;
    ~HatcheryNavigation() override = default;

    bool init() override;                             // -[HatcheryNavigation init]
    void loadMainMenu();                              // -[HatcheryNavigation loadMainMenu]
    void loadMyDenMenu();                             // -[HatcheryNavigation loadMyDenMenu]
    void loadHatchingMenu();                          // -[HatcheryNavigation loadHatchingMenu]
    void loadBuyingMenu();                            // -[HatcheryNavigation loadBuyingMenu]
    void loadBackMenu();                              // -[HatcheryNavigation loadBackMenu]
    void restoreButtons();                            // -[HatcheryNavigation restoreButtons]
    void clearMenu();                                 // -[HatcheryNavigation clearMenu]
    ax::Object* buttonWithTag(int tag0);              // -[HatcheryNavigation buttonWithTag:]
    void buttonPressed(ax::Object* pressed0);         // -[HatcheryNavigation buttonPressed:]
    ax::Object* hatcheryScene();                      // -[HatcheryNavigation hatcheryScene]
    std::string baseButtonNameForTag(int tag0);       // -[HatcheryNavigation baseButtonNameForTag:]
    void resetMenuButtons();                          // -[HatcheryNavigation resetMenuButtons]
    void resetSubMenuButtons();                       // -[HatcheryNavigation resetSubMenuButtons]
    ax::Menu* menu() const { return _menu; }          // PORT: -[HatcheryNavigation menu] (generated)
    void setMenu(ax::Menu* v) { _menu = v; }          // PORT: -[HatcheryNavigation setMenu:] (generated)
    ax::Menu* subMenu() const { return _subMenu; }    // PORT: -[HatcheryNavigation subMenu] (generated)
    void setSubMenu(ax::Menu* v) { _subMenu = v; }    // PORT: -[HatcheryNavigation setSubMenu:] (generated)
    ax::Menu* backMenu() const { return _backMenu; }  // PORT: -[HatcheryNavigation backMenu] (generated)
    void setBackMenu(ax::Menu* v) { _backMenu = v; }  // PORT: -[HatcheryNavigation setBackMenu:] (generated)
    bool myDen() const { return _myDen; }             // PORT: -[HatcheryNavigation myDen] (generated)
    void setMyDen(bool v) { _myDen = v; }             // PORT: -[HatcheryNavigation setMyDen:] (generated)
    bool hatching() const { return _hatching; }       // PORT: -[HatcheryNavigation hatching] (generated)
    void setHatching(bool v) { _hatching = v; }       // PORT: -[HatcheryNavigation setHatching:] (generated)
    bool buying() const { return _buying; }           // PORT: -[HatcheryNavigation buying] (generated)
    void setBuying(bool v) { _buying = v; }           // PORT: -[HatcheryNavigation setBuying:] (generated)

protected:
    ax::Menu* _menu{nullptr};      // 0xec
    ax::Menu* _subMenu{nullptr};   // 0xf0
    ax::Menu* _backMenu{nullptr};  // 0xf4
    bool _myDen{};                 // 0xf8
    bool _hatching{};              // 0xf9
    bool _buying{};                // 0xfa
    bool _usingIPad{};             // 0xfb
};
}  // namespace mm
