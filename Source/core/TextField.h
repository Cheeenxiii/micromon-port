#pragma once

#include "axmol.h"

#include <string>

namespace mm
{
// Stands in for CCTextField, the small library the game used for text input: a black label of a fixed
// size that opens the keyboard when touched. The original kept a hidden UIKit field off screen and only
// copied its text into the label when editing ended; here the label is the field, so typing shows live.
class TextField : public ax::Node, public ax::TextFieldDelegate
{
public:
    static TextField* create(const ax::Size& fieldSize, std::string_view fontName, float fontSize);

    bool init(const ax::Size& fieldSize, std::string_view fontName, float fontSize);
    void onEnter() override;
    void onExit() override;

    // -[CCTextField setText:] only sets the stored text, not the label: a prefilled name is what you get
    // if you confirm without touching the field, but the box itself starts empty.
    void setText(std::string_view text);
    std::string text() const;
    void setMaxLength(int length) { _maxLength = length; }
    void setTextColor(const ax::Color3B& color);
    // [[field textField] resignFirstResponder]: closes the keyboard.
    void resign();

    bool onTextFieldInsertText(ax::TextFieldTTF* sender, const char* text, size_t length) override;
    bool onTextFieldDetachWithIME(ax::TextFieldTTF* sender) override;

private:
    bool touchBegan(ax::Touch* touch);

    ax::TextFieldTTF* _label{};
    ax::EventListenerTouchOneByOne* _listener{};
    std::string _text;
    int _maxLength{};
    bool _editing{};
    bool _touchedOnce{};
};
}  // namespace mm
