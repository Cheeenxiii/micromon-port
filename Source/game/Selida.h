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

    bool initWithData(const ax::ValueMap& data0);            // -[Selida initWithData:]
    void loadBackground();                                   // -[Selida loadBackground]
    void loadMicromonWithData(const ax::ValueMap& data0);    // -[Selida loadMicromonWithData:]
    void loadNameWithData(const ax::ValueMap& data0);        // -[Selida loadNameWithData:]
    void loadTypeWithData(const ax::ValueMap& data0);        // -[Selida loadTypeWithData:]
    void loadLevelWithData(const ax::ValueMap& data0);       // -[Selida loadLevelWithData:]
    void loadHPWithData(const ax::ValueMap& data0);          // -[Selida loadHPWithData:]
    void loadStaminaWithData(const ax::ValueMap& data0);     // -[Selida loadStaminaWithData:]
    void loadMovePoolWithData(const ax::ValueMap& data0);    // -[Selida loadMovePoolWithData:]
    void loadStatsWithData(const ax::ValueMap& data0);       // -[Selida loadStatsWithData:]
    void loadExperienceWithData(const ax::ValueMap& data0);  // -[Selida loadExperienceWithData:]
    std::string labelWithStringAndFontAndSizeAtPosition(
        const std::string& string0,
        ax::Object* font1,
        float size2,
        const ax::Vec2& position3);  // -[Selida labelWithString:andFont:andSize:atPosition:]

protected:
    ax::Sprite* _dialog{nullptr};  // 0xec
};
}  // namespace mm
