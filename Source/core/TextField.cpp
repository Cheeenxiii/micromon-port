#include "core/TextField.h"

using namespace ax;

namespace mm
{
namespace
{
size_t utf8Length(std::string_view text)
{
    size_t count = 0;
    for (unsigned char c : text)
        if ((c & 0xc0) != 0x80)
            ++count;
    return count;
}
}  // namespace

TextField* TextField::create(const Size& fieldSize, std::string_view fontName, float fontSize)
{
    auto* field = new TextField();
    if (field->init(fieldSize, fontName, fontSize))
    {
        field->autorelease();
        return field;
    }
    delete field;
    return nullptr;
}

bool TextField::init(const Size& fieldSize, std::string_view fontName, float fontSize)
{
    if (!Node::init())
        return false;
    _label = TextFieldTTF::textFieldWithPlaceHolder("", Vec2(fieldSize.width, fieldSize.height), TextHAlignment::LEFT,
                                                    fontName, fontSize);
    _label->setTextColor(Color4B::BLACK);
    // While typing, the original showed a UIKit text field, which centres its line vertically.
    _label->setVerticalAlignment(TextVAlignment::CENTER);
    _label->setCursorEnabled(true);
    _label->setDelegate(this);
    // The touch area is the field size the game asked for; an empty label reports no size.
    setContentSize(fieldSize);
    _label->setPosition(Vec2(fieldSize.width * 0.5f, fieldSize.height * 0.5f));
    addChild(_label);
    return true;
}

void TextField::onEnter()
{
    Node::onEnter();
    // Touches are taken at priority 0 and swallowed, as the original registered itself.
    _listener = EventListenerTouchOneByOne::create();
    _listener->setSwallowTouches(true);
    _listener->onTouchBegan = [this](Touch* touch, Event*) { return touchBegan(touch); };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_listener, this);
}

void TextField::onExit()
{
    resign();
    if (_listener)
        _eventDispatcher->removeEventListener(_listener);
    _listener = nullptr;
    Node::onExit();
}

void TextField::setText(std::string_view text)
{
    _text = text;
}

std::string TextField::text() const
{
    return _editing ? std::string(_label->getString()) : _text;
}

void TextField::setTextColor(const Color3B& color)
{
    _label->setTextColor(Color4B(color));
}

void TextField::resign()
{
    if (_editing)
        _label->detachWithIME();
}

bool TextField::touchBegan(Touch* touch)
{
    const Vec2 local = convertToNodeSpace(touch->getLocation());
    if (!Rect(Vec2::ZERO, getContentSize()).containsPoint(local))
        return false;
    // The first touch makes the field the keyboard's delegate and reloads the text from the label, so a
    // prefilled text that was never shown is dropped.
    if (!_touchedOnce)
    {
        _touchedOnce = true;
        _text        = std::string(_label->getString());
    }
    _label->setString(_text);
    _editing = true;
    _label->attachWithIME();
    return true;
}

bool TextField::onTextFieldInsertText(TextFieldTTF* sender, const char* text, size_t length)
{
    // Return ends editing; TextFieldTTF detaches itself when it sees the newline.
    if (length == 1 && text[0] == '\n')
        return false;
    if (_maxLength > 0 &&
        utf8Length(sender->getString()) + utf8Length(std::string_view(text, length)) > static_cast<size_t>(_maxLength))
        return true;
    return false;
}

bool TextField::onTextFieldDetachWithIME(TextFieldTTF* sender)
{
    if (_editing)
        _text = std::string(sender->getString());
    _editing = false;
    return false;
}
}  // namespace mm
