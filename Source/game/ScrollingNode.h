#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ScrollingNode : public ax::Node
{
public:
    ScrollingNode()           = default;
    ~ScrollingNode() override = default;

    void scrollViewDidScroll(ax::Object* scroll0);                      // -[ScrollingNode scrollViewDidScroll:]
    void onEnter() override;                                            // -[ScrollingNode onEnter]
    void onExit() override;                                             // -[ScrollingNode onExit]
    bool init() override;                                               // -[ScrollingNode init]
    void* /*UIScrollView*/ scrollView() const { return _scrollView_; }  // PORT: -[ScrollingNode scrollView] (generated)

protected:
    void* /*UIScrollView*/ _scrollView_{};  // 0xe8
};
}  // namespace mm
