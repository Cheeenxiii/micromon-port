#include "game/ScrollingNode.h"

#include "game/ScrollingNodeOverlay.h"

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
    // The original adds the scroll view to the GL view, above everything cocos2d draws.
    if (Scene* scene = getScene())
        scene->addChild(_scrollView_, std::numeric_limits<int>::max());
}

// PORT: -[ScrollingNode onExit]  @ 0x0011f99c
void ScrollingNode::onExit()
{
    ax::Node::onExit();
    _scrollView_->removeFromParent();
}

// PORT: -[ScrollingNode init]  @ 0x0011f9e8
bool ScrollingNode::init()
{
    if (!ax::Node::init())
        return false;
    _scrollView_ = new ScrollingNodeOverlay();
    _scrollView_->initWithFrame(Rect(0, 0, 960, 640));
    // Delegate: UIKit's content offset is how far the content has moved up and left.
    _scrollView_->addEventListener([this](Object*, ui::ScrollView::EventType type) {
        if (type == ui::ScrollView::EventType::CONTAINER_MOVED)
        {
            const Vec2 inner = _scrollView_->getInnerContainerPosition();
            const float top  = _scrollView_->getContentSize().height - _scrollView_->getInnerContainerSize().height;
            scrollViewDidScroll(Vec2(-inner.x, inner.y - top));
        }
    });
    return true;
}

// PORT: -[ScrollingNode dealloc]  @ 0x0011fa8c
ScrollingNode::~ScrollingNode()
{
    AX_SAFE_RELEASE(_scrollView_);
}

}  // namespace mm
