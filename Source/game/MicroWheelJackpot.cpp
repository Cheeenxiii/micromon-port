#include "game/MicroWheelJackpot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelJackpot initWithMonsters:andInitialLevel:andInitialGrowth:]  @ 0x001c2038
bool MicroWheelJackpot::initWithMonstersAndInitialLevelAndInitialGrowth(const ax::ValueVector& monsters0,
                                                                        int level1,
                                                                        int growth2)
{
    if (!Layer::init())
        return false;
    _monsters      = monsters0;
    _initialLevel  = level1;
    _initialGrowth = growth2;
    _usingIPad     = GameData::sharedData()->ipad();
    loadHeader();
    loadSlots();
    return true;
}

// PORT: -[MicroWheelJackpot reloadWithMonsters:]  @ 0x001c2134
void MicroWheelJackpot::reloadWithMonsters(const ax::ValueVector& monsters0)
{
    _monsters = monsters0;
    loadSlots();
}

// PORT: -[MicroWheelJackpot reloadWithMonsters:withEnterAnimation:]  @ 0x001c21a0
void MicroWheelJackpot::reloadWithMonstersWithEnterAnimation(const ax::ValueVector& monsters0, bool animation1)
{
    _monsters = monsters0;
    loadSlotsWithEnterAnimation(animation1);
}

// PORT: -[MicroWheelJackpot onEnter]  @ 0x001c2218
void MicroWheelJackpot::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelJackpot loadHeader]  @ 0x001c2244
void MicroWheelJackpot::loadHeader()
{
    const int k = _usingIPad ? 2 : 1;
    _header     = Sprite::create("MicroWheelJackpotHeader.png");
    _header->setAnchorPoint(Vec2::ZERO);
    _header->setPosition(Vec2(static_cast<float>(k * -115), static_cast<float>(k * 225)));
    addChild(_header, 0);
}

// PORT: -[MicroWheelJackpot loadSlots]  @ 0x001c22f8
void MicroWheelJackpot::loadSlots()
{
    loadSlotsWithEnterAnimation(false);
}

// PORT: -[MicroWheelJackpot loadSlotsWithEnterAnimation:]  @ 0x001c2310
void MicroWheelJackpot::loadSlotsWithEnterAnimation(bool animation0)
{
    // The original removes at most five old slots (tag 25) before laying out the new three.
    for (int i = 1; getChildByTag(0x19) != nullptr; ++i)
    {
        removeChildByTag(0x19, true);
        if (i > 4)
            break;
    }
    // On the wheel screen each slot shows the level and growth the wheel would give that monster; on its own
    // the jackpot uses the initial values.
    auto* wheel = dynamic_cast<MicroWheel*>(getParent());
    for (int i = 0; i < 3; ++i)
    {
        const std::string name = objc::str(at(_monsters, 2 - i));
        int level              = _initialLevel;
        int growth             = _initialGrowth;
        if (getParent())
        {
            level  = wheel ? wheel->levelForMonster(name) : 0;
            growth = wheel ? wheel->growthForMonster(name) : 0;
        }
        auto* slot = mm::create<MicroWheelJackpotSlot>([&](MicroWheelJackpotSlot* o) {
            return o->initWithMonsterAndIndexWithLevelAndGrowth(name, i, level, growth);
        });
        if (!slot)
            continue;
        const int k   = _usingIPad ? 2 : 1;
        const float y = static_cast<float>((177 - 70 * i) * k);
        if (!animation0)
        {
            slot->setPosition(Vec2(static_cast<float>(k * 76), y));
        }
        else
        {
            // Slots slide in from the left one after another, 0.35 s apart.
            slot->setPosition(Vec2(static_cast<float>(k * -150), y));
            slot->runAction(Sequence::create(DelayTime::create(static_cast<float>(i * 0.35)),
                                             MoveTo::create(1.0f, Vec2(_usingIPad ? 152.0f : 76.0f, y)), nullptr));
        }
        addChild(slot, 1);
        slot->setTag(0x19);
    }
}

}  // namespace mm
