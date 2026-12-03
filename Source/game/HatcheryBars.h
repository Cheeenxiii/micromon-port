#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryBars : public ax::Layer
{
public:
    HatcheryBars()           = default;
    ~HatcheryBars() override = default;

    bool init() override;                                          // -[HatcheryBars init]
    void loadBars();                                               // -[HatcheryBars loadBars]
    void loadLabels();                                             // -[HatcheryBars loadLabels]
    ax::Label* bottomBarLabel() const { return _bottomBarLabel; }  // PORT: -[HatcheryBars bottomBarLabel] (generated)
    void setBottomBarLabel(ax::Label* v)
    {
        _bottomBarLabel = v;
    }  // PORT: -[HatcheryBars setBottomBarLabel:] (generated)

protected:
    ax::Label* _bottomBarLabel{nullptr};  // 0xec
};
}  // namespace mm
