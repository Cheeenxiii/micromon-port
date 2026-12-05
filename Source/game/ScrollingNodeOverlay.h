#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "ui/UIScrollView.h"

namespace mm
{
// The original subclasses UIScrollView. An ax::ui::ScrollView stands in for it.
class ScrollingNodeOverlay : public ax::ui::ScrollView
{
public:
    ScrollingNodeOverlay()           = default;
    ~ScrollingNodeOverlay() override = default;

    bool initWithFrame(const ax::Rect& frame);  // -[UIScrollView initWithFrame:]

    bool onTouchBegan(ax::Touch* touch, ax::Event* event) override;  // -[ScrollingNodeOverlay touchesBegan:withEvent:]
    void onTouchCancelled(ax::Touch* touch,
                          ax::Event* event) override;  // -[ScrollingNodeOverlay touchesCancelled:withEvent:]
    void onTouchEnded(ax::Touch* touch, ax::Event* event) override;  // -[ScrollingNodeOverlay touchesEnded:withEvent:]
};
}  // namespace mm
