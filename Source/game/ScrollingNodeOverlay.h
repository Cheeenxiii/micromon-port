#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ScrollingNodeOverlay : public ax::Object
{
public:
    ScrollingNodeOverlay()           = default;
    ~ScrollingNodeOverlay() override = default;

    void touchesBeganWithEvent(ax::Object* began0,
                               const ax::ValueVector& event1);  // -[ScrollingNodeOverlay touchesBegan:withEvent:]
    void touchesCancelledWithEvent(
        ax::Object* cancelled0,
        const ax::ValueVector& event1);  // -[ScrollingNodeOverlay touchesCancelled:withEvent:]
    void touchesEndedWithEvent(ax::Object* ended0,
                               const ax::ValueVector& event1);  // -[ScrollingNodeOverlay touchesEnded:withEvent:]

protected:
    // (no ivars)
};
}  // namespace mm
