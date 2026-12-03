#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class BalanceInterface : public ax::Node
{
public:
    BalanceInterface()           = default;
    ~BalanceInterface() override = default;

    bool initWithAxis(ax::Object* axis0);                   // -[BalanceInterface initWithAxis:]
    void updateAxisWithAxis(ax::Object* axis0);             // -[BalanceInterface updateAxisWithAxis:]
    void loadHorizontalBG();                                // -[BalanceInterface loadHorizontalBG]
    void loadVerticalBG();                                  // -[BalanceInterface loadVerticalBG]
    void loadHorizontalArrow();                             // -[BalanceInterface loadHorizontalArrow]
    void loadVerticalArrow();                               // -[BalanceInterface loadVerticalArrow]
    void updateArrowWithAcceleration(float acceleration0);  // -[BalanceInterface updateArrowWithAcceleration:]
    void loadDirectionMenuWithDirections(
        const std::string& directions0);                     // -[BalanceInterface loadDirectionMenuWithDirections:]
    void directionOptionChosen(const std::string& chosen0);  // -[BalanceInterface directionOptionChosen:]
    int getLoseStatus();                                     // -[BalanceInterface getLoseStatus]
    int getLoseStatusFromDeathArea();                        // -[BalanceInterface getLoseStatusFromDeathArea]

protected:
    ax::Sprite* _bg{nullptr};     // 0xe8
    ax::Sprite* _arrow{nullptr};  // 0xec
    ax::Sprite* _face{nullptr};   // 0xf0
    std::string _axis{};          // 0xf4
    float _deathTimer{};          // 0xf8
    bool _deathArea{};            // 0xfc
};
}  // namespace mm
