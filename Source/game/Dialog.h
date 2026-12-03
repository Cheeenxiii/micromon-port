#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Dialog : public ax::Node
{
public:
    Dialog()           = default;
    ~Dialog() override = default;

    bool initWithTextAndPositionAndPortrait(
        const std::string& text0,
        const std::string& position1,
        const std::string& portrait2);  // -[Dialog initWithText:andPosition:andPortrait:]
    void loadBG();                      // -[Dialog loadBG]
    void positionBG();                  // -[Dialog positionBG]
    void loadLines();                   // -[Dialog loadLines]

protected:
    ax::Sprite* _bg{nullptr};           // 0xe8
    std::string _rawText{};             // 0xec
    std::string _bgPosition{};          // 0xf0
    std::string _portrait{};            // 0xf4
    std::vector<std::string> _lines{};  // 0xf8
};
}  // namespace mm
