#include "game/PROBattlePartyIndicator.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattlePartyIndicator init]
// PORT-AUTO
bool PROBattlePartyIndicator::init()
{
    if (!ax::Node::init())
        return false;
    {
        auto IVar2 = GameData::sharedData();
        auto cVar1 = (IVar2)->ipad();
        _usingIPad = cVar1;
        this->loadBackground();
    }
    return true;
}

// PORT: -[PROBattlePartyIndicator loadBackground]  @ 0x00122460
void PROBattlePartyIndicator::loadBackground()
{
    _background = Sprite::create("PROBattlePartyIndicatorBG.png");
    _background->setPosition(Vec2::ZERO);
    _background->setOpacity(0xff);
    addChild(_background, 0);
}

// PORT: -[PROBattlePartyIndicator refreshWithSlots:andAlive:]  @ 0x001224f0
void PROBattlePartyIndicator::refreshWithSlotsAndAlive(int slots0, int alive1)
{
    // Horizontal offsets of the six party lights, in iPhone points.
    static const int x[6] = {7, 18, 29, 40, 51, 62};
    const int scale       = _usingIPad ? 2 : 1;
    const float y         = _background->getContentSize().height * 0.5f + (_usingIPad ? 1.0 : 0.5);

    _background->removeAllChildrenWithCleanup(true);
    for (int i = 0; i < slots0 && i < 6; i++)
    {
        auto* slot = Sprite::create("PROBattlePartyIndicatorSlot.png");
        slot->setPosition(Vec2(static_cast<float>(scale * x[i]), y));
        _background->addChild(slot, 0);
    }
    for (int i = 0; i < alive1 && i < 6; i++)
    {
        auto* light = Sprite::create("PROBattlePartyIndicatorLight.png");
        light->setPosition(Vec2(static_cast<float>(scale * x[i]), y));
        _background->addChild(light, 1);
    }
}

}  // namespace mm
