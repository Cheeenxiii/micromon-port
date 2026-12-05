#include "game/ScrollingNodeOverlay.h"

using namespace ax;

namespace mm
{
// UIKit frames have their origin at the top left; the frame is placed the same way on the screen.
bool ScrollingNodeOverlay::initWithFrame(const ax::Rect& frame)
{
    if (!ui::ScrollView::init())
        return false;
    const Size win = Director::getInstance()->getWinSize();
    setContentSize(frame.size);
    setPosition(Vec2(frame.origin.x, win.height - frame.origin.y - frame.size.height));
    // The original never sets a content size, so the view cannot scroll and never starts a drag.
    setInnerContainerSize(frame.size);
    setBounceEnabled(false);
    return true;
}

// The original hands touches that did not start a drag on to the next UIResponder, so the cocos2d view
// below still receives them. Not swallowing the touch does the same here.

// PORT: -[ScrollingNodeOverlay touchesBegan:withEvent:]  @ 0x0011fae8
bool ScrollingNodeOverlay::onTouchBegan(ax::Touch* touch, ax::Event* event)
{
    setSwallowTouches(false);
    return ui::ScrollView::onTouchBegan(touch, event);
}

// PORT: -[ScrollingNodeOverlay touchesCancelled:withEvent:]  @ 0x0011fb58
void ScrollingNodeOverlay::onTouchCancelled(ax::Touch* touch, ax::Event* event)
{
    ui::ScrollView::onTouchCancelled(touch, event);
}

// PORT: -[ScrollingNodeOverlay touchesEnded:withEvent:]  @ 0x0011fbb0
void ScrollingNodeOverlay::onTouchEnded(ax::Touch* touch, ax::Event* event)
{
    ui::ScrollView::onTouchEnded(touch, event);
}

}  // namespace mm
