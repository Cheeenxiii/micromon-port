#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Selida : public ax::Layer
{
public:
    Selida()           = default;
    ~Selida() override = default;

    bool initWithData(ax::ValueMap& data0);            // -[Selida initWithData:]
    void loadBackground();                             // -[Selida loadBackground]
    void loadMicromonWithData(ax::ValueMap& data0);    // -[Selida loadMicromonWithData:]
    void loadNameWithData(ax::ValueMap& data0);        // -[Selida loadNameWithData:]
    void loadTypeWithData(ax::ValueMap& data0);        // -[Selida loadTypeWithData:]
    void loadLevelWithData(ax::ValueMap& data0);       // -[Selida loadLevelWithData:]
    void loadHPWithData(ax::ValueMap& data0);          // -[Selida loadHPWithData:]
    void loadStaminaWithData(ax::ValueMap& data0);     // -[Selida loadStaminaWithData:]
    void loadMovePoolWithData(ax::ValueMap& data0);    // -[Selida loadMovePoolWithData:]
    void loadStatsWithData(ax::ValueMap& data0);       // -[Selida loadStatsWithData:]
    void loadExperienceWithData(ax::ValueMap& data0);  // -[Selida loadExperienceWithData:]
    ax::Label* labelWithStringAndFontAndSizeAtPosition(
        const std::string& string0,
        const std::string& font1,
        float size2,
        const ax::Vec2& position3);  // -[Selida labelWithString:andFont:andSize:atPosition:]

protected:
    ax::Sprite* _dialog{nullptr};  // 0xec
};
}  // namespace mm
