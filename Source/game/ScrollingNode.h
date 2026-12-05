#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ScrollingNode : public ax::Node
{
public:
    ScrollingNode() = default;
    ~ScrollingNode() override;  // -[ScrollingNode dealloc]

    // -[ScrollingNode scrollViewDidScroll:] receives the UIScrollView; its content offset is passed instead.
    void scrollViewDidScroll(const ax::Vec2& contentOffset);
    void onEnter() override;                                           // -[ScrollingNode onEnter]
    void onExit() override;                                            // -[ScrollingNode onExit]
    bool init() override;                                              // -[ScrollingNode init]
    ScrollingNodeOverlay* scrollView() const { return _scrollView_; }  // PORT: -[ScrollingNode scrollView] (generated)

protected:
    ScrollingNodeOverlay* _scrollView_{};  // 0xe8
};
}  // namespace mm
