#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
// Developer overlay of the battle scene that shows whose turn it is.
class PRODebugWindow : public ax::Node
{
public:
    PRODebugWindow()           = default;
    ~PRODebugWindow() override = default;

    bool init() override;                                            // -[PRODebugWindow init]
    void loadBackground();                                           // -[PRODebugWindow loadBackground]
    void loadLabels();                                               // -[PRODebugWindow loadLabels]
    void refresh();                                                  // -[PRODebugWindow refresh]
    const std::string& currentTurn() const { return _currentTurn; }  // -[PRODebugWindow currentTurn]
    void setCurrentTurn(const std::string& v) { _currentTurn = v; }  // -[PRODebugWindow setCurrentTurn:]

protected:
    ax::Sprite* _background{nullptr};       // 0xe8
    std::string _currentTurn{};             // 0xec
    ax::Label* _currentTurnLabel{nullptr};  // 0xf0
};
}  // namespace mm
