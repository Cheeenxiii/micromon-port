#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LootLayer : public ax::Layer
{
public:
    LootLayer()           = default;
    ~LootLayer() override = default;

    bool initWithRewardWithHPValueAndStaminaValue(
        int reward0,
        int value1,
        int value2);           // -[LootLayer initWithReward:withHPValue:andStaminaValue:]
    void onEnter() override;   // -[LootLayer onEnter]
    void loadGoldBar();        // -[LootLayer loadGoldBar]
    void calculateLoot();      // -[LootLayer calculateLoot]
    void throwLoot();          // -[LootLayer throwLoot]
    void loadNextButton();     // -[LootLayer loadNextButton]
    void loadAllButton();      // -[LootLayer loadAllButton]
    void nextButtonPressed();  // -[LootLayer nextButtonPressed]
    void allButtonPressed();   // -[LootLayer allButtonPressed]
    void removeLootFromWithPriceHigherThan(ax::ValueVector& from0,
                                           int than1);  // -[LootLayer removeLootFrom:withPriceHigherThan:]
    ax::ValueVector getCheapestItemsFrom(int cheapest0,
                                         const ax::ValueVector& from1);  // -[LootLayer getCheapest:itemsFrom:]
    int cheapestItemIndexFrom(const ax::ValueVector& from0);             // -[LootLayer cheapestItemIndexFrom:]
    std::string mostExpensiveLootWithPriceLowerThan(int than0);  // -[LootLayer mostExpensiveLootWithPriceLowerThan:]
    void ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0,
                                 ax::Event* event1);  // -[LootLayer ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0,
                                 ax::Event* event1);  // -[LootLayer ccTouchesMoved:withEvent:]
    void consumeSprite(ax::Node* sprite0);            // -[LootLayer consumeSprite:]
    void updateGoldBar();                             // -[LootLayer updateGoldBar]
    void coinSplashAt(const ax::Vec2& at0);           // -[LootLayer coinSplashAt:]
    void wantToBuyDiamonds();                         // -[LootLayer wantToBuyDiamonds]
    void wantToBuyGold();                             // -[LootLayer wantToBuyGold]
    void killSprite(ax::Node* sprite0);               // -[LootLayer killSprite:]

protected:
    // Sends a loot sprite to where it is collected: items to the top of the screen, orbs to the party bar.
    void flyToCollector(ax::Sprite* sprite);
    void collectSpriteAt(const ax::Vec2& location);

    int _targetReward{};                      // 0xec
    ax::ValueVector _lootItems{};             // 0xf0
    ax::ValueVector _itemsToThrow{};          // 0xf4
    ax::Vector<ax::Sprite*> _sprites{};       // 0xf8
    ax::Label* _goldLabel{nullptr};           // 0xfc
    ax::Label* _diamondLabel{nullptr};        // 0x100
    ax::MenuItemImage* _nextButton{nullptr};  // 0x104
    ax::MenuItemImage* _allButton{nullptr};   // 0x108
    int _hpValue{};                           // 0x10c
    int _staminaValue{};                      // 0x110
    int _hpValuePerOrb{};                     // 0x114
    int _staminaValuePerOrb{};                // 0x118
    int _orbsToThrow{};                       // 0x11c
    int _displayedGold{};                     // 0x120
    int _displayedDiamonds{};                 // 0x124
    bool _usingIPad{};                        // 0x128
};
}  // namespace mm
