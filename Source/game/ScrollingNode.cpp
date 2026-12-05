#include "game/ScrollingNode.h"

using namespace ax;

namespace mm
{
// PORT: -[ScrollingNode scrollViewDidScroll:]  @ 0x0011f8e0
void ScrollingNode::scrollViewDidScroll(const ax::Vec2& contentOffset)
{
    // The node follows the scroll view's content offset.
    setPosition(contentOffset);
}

// PORT: -[ScrollingNode onEnter]  @ 0x0011f924
void ScrollingNode::onEnter()
{
    ax::Node::onEnter();
    // Missing: the original adds its UIScrollView to the GL view here. UIKit has no equivalent in Axmol.
    TODO_PORT();
}

// PORT: -[ScrollingNode onExit]  @ 0x0011f99c
void ScrollingNode::onExit()
{
    // Missing: the original removes its UIScrollView from the GL view here (see onEnter).
    TODO_PORT();
    ax::Node::onExit();
}

// PORT: -[ScrollingNode init]  @ 0x0011f9e8
bool ScrollingNode::init()
{
    if (!ax::Node::init())
        return false;
    // Missing: the original creates a 960x640 ScrollingNodeOverlay (a UIScrollView) with this node as its
    // delegate. UIKit has no equivalent in Axmol, so _scrollView_ stays null.
    TODO_PORT();
    return true;
}

}  // namespace mm
