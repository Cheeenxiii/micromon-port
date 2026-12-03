#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HatcheryHatchDialog : public ax::Layer
{
public:
    HatcheryHatchDialog()           = default;
    ~HatcheryHatchDialog() override = default;

    bool initWithItemAndTimeString(const ax::ValueVector& item0,
                                   const std::string& string1);  // -[HatcheryHatchDialog initWithItem:andTimeString:]
    void loadBackground();                                       // -[HatcheryHatchDialog loadBackground]
    void loadButtons();                                          // -[HatcheryHatchDialog loadButtons]
    void drawItemIcon();                                         // -[HatcheryHatchDialog drawItemIcon]
    void drawTimeString();                                       // -[HatcheryHatchDialog drawTimeString]
    void yes();                                                  // -[HatcheryHatchDialog yes]
    void no();                                                   // -[HatcheryHatchDialog no]

protected:
    ax::Sprite* _background{nullptr};  // 0xec
    std::string _itemName{};           // 0xf0
    std::string _timeString{};         // 0xf4
};
}  // namespace mm
