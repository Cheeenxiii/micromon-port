#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryCurrencyView : public ax::Node
{
public:
    HatcheryCurrencyView()           = default;
    ~HatcheryCurrencyView() override = default;

    bool init() override;  // -[HatcheryCurrencyView init]
    void loadLabels();     // -[HatcheryCurrencyView loadLabels]
    void plusGold();       // -[HatcheryCurrencyView plusGold]
    void plusDiamond();    // -[HatcheryCurrencyView plusDiamond]
    void deactivate();     // -[HatcheryCurrencyView deactivate]
    void activate();       // -[HatcheryCurrencyView activate]
    void updateLabels();   // -[HatcheryCurrencyView updateLabels]

protected:
    ax::Label* _goldLabel{nullptr};     // 0xe8
    ax::Label* _specialLabel{nullptr};  // 0xec
    ax::Menu* _menu{nullptr};           // 0xf0
};
}  // namespace mm
