#include "game/ScrollingNodeOverlay.h"

using namespace ax;

namespace mm
{
// The original is a UIScrollView subclass that hands touches that did not start a drag on to the next
// UIResponder (so the cocos2d view below still receives taps). Axmol has no responder chain: touches already
// reach the scene's listeners, so there is nothing to forward.

// PORT: -[ScrollingNodeOverlay touchesBegan:withEvent:]  @ 0x0011fae8
void ScrollingNodeOverlay::touchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    // Original: [super touchesBegan:...]; if (!self.isDragging) [self.nextResponder touchesBegan:...].
    TODO_PORT();
}

// PORT: -[ScrollingNodeOverlay touchesCancelled:withEvent:]  @ 0x0011fb58
void ScrollingNodeOverlay::touchesCancelledWithEvent(ax::Object* cancelled0, const ax::ValueVector& event1)
{
    // Original: [super touchesCancelled:...]; [self.nextResponder touchesCancelled:...] (always forwarded).
    TODO_PORT();
}

// PORT: -[ScrollingNodeOverlay touchesEnded:withEvent:]  @ 0x0011fbb0
void ScrollingNodeOverlay::touchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    // Original: [super touchesEnded:...]; if (!self.isDragging) [self.nextResponder touchesEnded:...].
    TODO_PORT();
}

}  // namespace mm
