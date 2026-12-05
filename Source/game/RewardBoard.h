#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/RewardBox.h"

namespace mm
{
class RewardBoard : public ax::Layer
{
public:
    RewardBoard()           = default;
    ~RewardBoard() override = default;

    bool init() override;                      // -[RewardBoard init]
    void onEnter() override;                   // -[RewardBoard onEnter]
    void loadBackground();                     // -[RewardBoard loadBackground]
    void loadBackgroundIcons();                // -[RewardBoard loadBackgroundIcons]
    void loadBars();                           // -[RewardBoard loadBars]
    void loadInitialMenu();                    // -[RewardBoard loadInitialMenu]
    void loadMenu();                           // -[RewardBoard loadMenu]
    void loadArrows();                         // -[RewardBoard loadArrows]
    void buttonPressed(ax::Object* pressed0);  // -[RewardBoard buttonPressed:]
    void toRewardsPressed();                   // -[RewardBoard toRewardsPressed]
    void toArenaPressed();                     // -[RewardBoard toArenaPressed]
    void rightPressed();                       // -[RewardBoard rightPressed]
    void leftPressed();                        // -[RewardBoard leftPressed]
    void repositionScrollingTexture();         // -[RewardBoard repositionScrollingTexture]
    void barsWantToBuyDiamonds();              // -[RewardBoard barsWantToBuyDiamonds]
    void barsWantToBuyGold();                  // -[RewardBoard barsWantToBuyGold]
    void barsCloseButtonPressed();             // -[RewardBoard barsCloseButtonPressed]
    static ax::Scene* scene();                 // +[RewardBoard scene]

protected:
    bool _usingIPad{};                        // 0xea
    bool _usingOnlineArena{};                 // 0xeb
    ax::Sprite* _background{nullptr};         // 0xec
    ax::Sprite* _scrollingTexture{nullptr};   // 0xf0
    ShoppingBars* _bars{nullptr};             // 0xf4
    ax::Vector<RewardBox*> _slots{};          // 0xf8
    int _totalRewards{};                      // 0xfc
    int _firstIndexBeingDisplayed{};          // 0x100
    int _lastIndexBeingDisplayed{};           // 0x104
    ax::MenuItemImage* _rightArrow{nullptr};  // 0x108
    ax::MenuItemImage* _leftArrow{nullptr};   // 0x10c
    ax::Menu* _initialMenu{nullptr};          // 0x110
    ax::Menu* _arrowsMenu{nullptr};           // 0x114
    std::string _savedBGM{};                  // 0x118
};
}  // namespace mm
