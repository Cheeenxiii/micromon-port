#include "game/LootLayer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LootLayer initWithReward:withHPValue:andStaminaValue:]  @ 0x001d5370
bool LootLayer::initWithRewardWithHPValueAndStaminaValue(int reward0, int value1, int value2)
{
    TODO_PORT(); return {};
}

// PORT: -[LootLayer onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void LootLayer::onEnter()
{
  ax::Layer::onEnter();
  return;
}

// PORT: -[LootLayer loadGoldBar]  @ 0x001d5558
void LootLayer::loadGoldBar()
{
    TODO_PORT();
}

// PORT: -[LootLayer calculateLoot]  @ 0x001d5a60
void LootLayer::calculateLoot()
{
    TODO_PORT();
}

// PORT: -[LootLayer throwLoot]  @ 0x001d60f0
void LootLayer::throwLoot()
{
    TODO_PORT();
}

// PORT: -[LootLayer loadNextButton]  @ 0x001d661c
void LootLayer::loadNextButton()
{
    TODO_PORT();
}

// PORT: -[LootLayer loadAllButton]  @ 0x001d6810
void LootLayer::loadAllButton()
{
    TODO_PORT();
}

// PORT: -[LootLayer nextButtonPressed]  @ 0x001d6a04
void LootLayer::nextButtonPressed()
{
    TODO_PORT();
}

// PORT: -[LootLayer allButtonPressed]  @ 0x001d6b00
void LootLayer::allButtonPressed()
{
    TODO_PORT();
}

// PORT: -[LootLayer removeLootFrom:withPriceHigherThan:]  @ 0x001d6ed8
void LootLayer::removeLootFromWithPriceHigherThan(ax::Object* from0, int than1)
{
    TODO_PORT();
}

// PORT: -[LootLayer getCheapest:itemsFrom:]  @ 0x001d70c8
ax::Object* LootLayer::getCheapestItemsFrom(int cheapest0, ax::Object* from1)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[LootLayer cheapestItemIndexFrom:]  @ 0x001d7184
int LootLayer::cheapestItemIndexFrom(ax::Object* from0)
{
    TODO_PORT(); return {};
}

// PORT: -[LootLayer mostExpensiveLootWithPriceLowerThan:]  @ 0x001d72c8
ax::Object* LootLayer::mostExpensiveLootWithPriceLowerThan(int than0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[LootLayer ccTouchesBegan:withEvent:]  @ 0x001d740c
void LootLayer::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[LootLayer ccTouchesMoved:withEvent:]  @ 0x001d78cc
void LootLayer::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[LootLayer consumeSprite:]  @ 0x001d7d8c
void LootLayer::consumeSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[LootLayer updateGoldBar]  @ 0x001d8090
void LootLayer::updateGoldBar()
{
    TODO_PORT();
}

// PORT: -[LootLayer coinSplashAt:]  @ 0x001d8210
void LootLayer::coinSplashAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[LootLayer wantToBuyDiamonds]  @ 0x001d84b8
void LootLayer::wantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[LootLayer wantToBuyGold]  @ 0x001d8510
void LootLayer::wantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[LootLayer killSprite:]  @ 0x001d8568
void LootLayer::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

}  // namespace mm
