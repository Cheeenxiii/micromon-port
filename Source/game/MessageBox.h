#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MessageBox : public ax::Layer
{
public:
    MessageBox()           = default;
    ~MessageBox() override = default;

    bool initAtPosition(const std::string& position0);  // -[MessageBox initAtPosition:]
    void createButton();                                // -[MessageBox createButton]
    void updateButton();                                // -[MessageBox updateButton]
    void generateLabels();                              // -[MessageBox generateLabels]
    void positionLabels();                              // -[MessageBox positionLabels]
    void write();                                       // -[MessageBox write]
    void setText(const ax::ValueVector& text0);         // -[MessageBox setText:]
    void toggleVisible();                               // -[MessageBox toggleVisible]
    void show();                                        // -[MessageBox show]
    void hide();                                        // -[MessageBox hide]
    bool active() const { return _active; }             // PORT: -[MessageBox active] (generated)
    void setActive(bool v) { _active = v; }             // PORT: -[MessageBox setActive:] (generated)

protected:
    ax::Sprite* _bg{nullptr};      // 0xec
    ax::Sprite* _button{nullptr};  // 0xf0
    int _buttonIndex{};            // 0xf4
    ax::ValueVector _lines{};      // 0xf8
    bool _active{};                // 0xfc
};
}  // namespace mm
