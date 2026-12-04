#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class StoryTellerDialog : public ax::Layer
{
public:
    StoryTellerDialog()           = default;
    ~StoryTellerDialog() override = default;

    bool init() override;                       // -[StoryTellerDialog init]
    void loadBox();                             // -[StoryTellerDialog loadBox]
    void loadLabels();                          // -[StoryTellerDialog loadLabels]
    void write(const ax::ValueVector& lines0);  // -[StoryTellerDialog write:]

protected:
    ax::Sprite* _box{nullptr};         // 0xec
    ax::Vector<ax::Label*> _labels{};  // 0xf0
    ax::ValueVector _linesToWrite{};   // 0xf4
};
}  // namespace mm
