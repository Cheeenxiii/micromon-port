#include "game/Dialog.h"

using namespace ax;

namespace mm
{
// PORT: -[Dialog initWithText:andPosition:andPortrait:]  @ 0x000bb9a4
bool Dialog::initWithTextAndPositionAndPortrait(const std::string& text0,
                                                const std::string& position1,
                                                const std::string& portrait2)
{
    if (!Node::init())
        return false;
    _rawText    = text0;
    _bgPosition = position1;
    _portrait   = portrait2;  // stored but never used by the original
    loadBG();
    positionBG();
    loadLines();
    return true;
}

// PORT: -[Dialog loadBG]  @ 0x000bba3c
void Dialog::loadBG()
{
    // Note: DialogBG.png is not present in the converted assets (this class
    // looks unused by the shipped game); the name is kept as in the original.
    _bg = Sprite::create("DialogBG.png");
    if (_bg)
    {
        _bg->setPosition(Vec2::ZERO);
        addChild(_bg, 0);
    }
}

// PORT: -[Dialog positionBG]  @ 0x000bbab4
void Dialog::positionBG()
{
    if (!_bg)
        return;
    const Size cs = _bg->getContentSize();
    // The constants (x = 160 centre, y = 480 top) are the original portrait
    // layout values; kept as in the original.
    if (_bgPosition == "Top")
        _bg->setPosition(Vec2(cs.width * 0.5f + 6.0f, 480.0f - cs.height * 0.5f + -7.0f));
    else if (_bgPosition == "Center")
        _bg->setPosition(Vec2(cs.width * 0.5f + 6.0f, 160.0f));
    else if (_bgPosition == "Bottom")
        _bg->setPosition(Vec2(cs.width * 0.5f + 6.0f, cs.height * 0.5f + 7.0f));
}

// PORT: -[Dialog loadLines]  @ 0x000bbcb4
void Dialog::loadLines()
{
    // The separator really is the literal "<N>" (checked in the binary's CFString).
    _lines = split(_rawText, "<N>");
    for (size_t i = 0; i < _lines.size(); ++i)
    {
        // Original: [CCLabelTTF labelWithString:fontName:@"Arial" fontSize:13.5].
        // Arial is an iOS system font (not shipped with the game), so use the
        // platform system font of that name.
        auto* label    = Label::createWithSystemFont(_lines[i], "Arial", 13.5f);
        const Size ls  = label->getContentSize();
        const Size bgs = _bg ? _bg->getContentSize() : Size::ZERO;
        label->setPosition(
            Vec2(ls.width * 0.5f + 5.0f, bgs.height - ls.height * 0.5f + -5.0f - static_cast<float>(i) * ls.height));
        label->setColor(Color3B(0, 0, 0));
        if (_bg)
            _bg->addChild(label, 0);
    }
}

}  // namespace mm
