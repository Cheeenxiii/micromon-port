#include "game/ItemDexViewerPageIndicator.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ItemDexViewerPageIndicator initWithNumberOfSlots:]  @ 0x00125644
bool ItemDexViewerPageIndicator::initWithNumberOfSlots(int slots0)
{
    if (!ax::Node::init())
        return false;
    {
        _numberOfSlots = slots0;
        this->loadSlots();
        this->setSlotWhiteAtIndex(0);
    }
    return true;
}

// PORT: -[ItemDexViewerPageIndicator loadSlots]  @ 0x001256ac
void ItemDexViewerPageIndicator::loadSlots()
{
    for (int i = 0; i < _numberOfSlots; ++i)
    {
        auto* slot = Sprite::create("BackpackPageIndicatorSlot1.png");
        // Slots are spaced by their width plus 5 and centered on the screen; every step is truncated to a whole point.
        const float half = static_cast<float>(static_cast<int>(winSize().width * 0.5f));
        const float cell = slot->getContentSize().width + 5.0f;
        const float start =
            static_cast<float>(static_cast<int>(half + cell * static_cast<float>(_numberOfSlots) * -0.5f));
        const float x = static_cast<float>(static_cast<int>(start + static_cast<float>(i) * cell));
        slot->setPosition(Vec2(x, 60.0f));
        addChild(slot, 0);
        slot->setTag(i);
    }
}

// PORT: -[ItemDexViewerPageIndicator setAllSlotsToBlack]  @ 0x00125890
void ItemDexViewerPageIndicator::setAllSlotsToBlack()
{
    for (auto* child : getChildren())
        static_cast<Sprite*>(child)->setTexture(Sprite::create("BackpackPageIndicatorSlot1.png")->getTexture());
}

// PORT: -[ItemDexViewerPageIndicator setSlotWhiteAtIndex:]  @ 0x00125994
void ItemDexViewerPageIndicator::setSlotWhiteAtIndex(int index0)
{
    static_cast<Sprite*>(getChildByTag(index0))
        ->setTexture(Sprite::create("BackpackPageIndicatorSlot2.png")->getTexture());
}

}  // namespace mm
