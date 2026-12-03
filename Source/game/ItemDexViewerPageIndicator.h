#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ItemDexViewerPageIndicator : public ax::Node
{
public:
    ItemDexViewerPageIndicator()           = default;
    ~ItemDexViewerPageIndicator() override = default;

    bool initWithNumberOfSlots(int slots0);  // -[ItemDexViewerPageIndicator initWithNumberOfSlots:]
    void loadSlots();                        // -[ItemDexViewerPageIndicator loadSlots]
    void setAllSlotsToBlack();               // -[ItemDexViewerPageIndicator setAllSlotsToBlack]
    void setSlotWhiteAtIndex(int index0);    // -[ItemDexViewerPageIndicator setSlotWhiteAtIndex:]

protected:
    int _numberOfSlots{};  // 0xe8
};
}  // namespace mm
