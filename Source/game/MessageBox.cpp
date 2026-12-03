#include "game/MessageBox.h"

using namespace ax;

namespace mm
{
// PORT: -[MessageBox initAtPosition:]  @ 0x000b5f50
bool MessageBox::initAtPosition(const std::string& position0)
{
    if (!Layer::init())
        return false;
    _active = false;
    _lines.clear();
    // Note: MessageBoxBG.png and Font1.fnt are not present in the converted
    // assets (this class looks unused by the shipped game); names kept as in
    // the original.
    _bg = Sprite::create("MessageBoxBG.png");
    if (!_bg)
        _bg = Sprite::create();  // keep the node tree valid when the art is missing
    const Size cs = _bg->getContentSize();
    if (position0 == "BOTTOM")
        _bg->setPosition(Vec2(240.0f, cs.height * 0.5f));
    else if (position0 == "TOP")
        // Quirk kept: 480 is the portrait height; on the 320-high landscape
        // screen this puts the box above the top edge.
        _bg->setPosition(Vec2(240.0f, 480.0f - cs.height * 0.5f));
    else if (position0 == "CENTER")
        _bg->setPosition(Vec2(240.0f, 160.0f));
    setVisible(false);
    addChild(_bg, 0);
    generateLabels();
    createButton();
    show();
    return true;
}

// PORT: -[MessageBox createButton]  @ 0x000b616c
void MessageBox::createButton()
{
    _button = Sprite::create("MessageBoxButton1.png");
    _bg->addChild(_button, 1);
    _buttonIndex = 1;
    schedule([this](float) { updateButton(); }, 0.5f, "updateButton");
}

// PORT: -[MessageBox updateButton]  @ 0x000b6200
void MessageBox::updateButton()
{
    int next = _buttonIndex + 1;
    if (_buttonIndex > 1)
        next = 1;
    _buttonIndex = next;
    auto* tmp    = Sprite::create(nsformat("MessageBoxButton%d.png", _buttonIndex));
    if (_button && tmp)
        _button->setTexture(tmp->getTexture());
}

// PORT: -[MessageBox generateLabels]  @ 0x000b62a4
void MessageBox::generateLabels()
{
    for (int i = 6; i != 0; --i)
    {
        auto* label = Label::createWithBMFont("Font1.fnt", " ");
        if (label)
            _bg->addChild(label, 0);
    }
    positionLabels();
}

// PORT: -[MessageBox positionLabels]  @ 0x000b632c
void MessageBox::positionLabels()
{
    const Size bgs = _bg ? _bg->getContentSize() : Size::ZERO;
    // Iterates every child of the bg, including the button once it exists
    // (the button is then repositioned below), as the original does.
    int i = 0;
    for (auto* child : _bg->getChildren())
    {
        const Size cs = child->getContentSize();
        // Quirk kept: the line step is half a label height (checked in the
        // disassembly: i * (h * 0.5)).
        child->setPosition(Vec2(cs.width * 0.5f + 15.0f,
                                bgs.height - cs.height * 0.5f - static_cast<float>(i) * (cs.height * 0.5f) + -5.0f));
        ++i;
    }
    if (_button)
    {
        const Size bs = _button->getContentSize();
        _button->setPosition(Vec2(bgs.width + bs.width * -0.5f + -5.0f, bs.height * 0.5f + 8.0f));
    }
}

// PORT: -[MessageBox write]  @ 0x000b65dc
void MessageBox::write()
{
    int i = 0;
    for (auto* child : _bg->getChildren())
    {
        if (i > 5)
            break;
        auto* label            = dynamic_cast<Label*>(child);
        const std::string text = static_cast<size_t>(i) < _lines.size()
                                     ? at(_lines, i).asString()
                                     : std::string("                                      ");  // 38 spaces
        if (label)
            label->setString(text);
        ++i;
    }
    positionLabels();
}

// PORT: -[MessageBox setText:]  @ 0x000b6730
void MessageBox::setText(const ax::ValueVector& text0)
{
    _lines = text0;
    write();
}

// PORT: -[MessageBox toggleVisible]  @ 0x000b6750
void MessageBox::toggleVisible()
{
    if (!isVisible())
    {
        setVisible(true);
        return;
    }
    setVisible(false);
}

// PORT: -[MessageBox show]  @ 0x000b6794
void MessageBox::show()
{
    _bg->setScale(0.01f);
    toggleVisible();
    _bg->runAction(ScaleTo::create(0.2f, 1.0f));
}

// PORT: -[MessageBox hide]  @ 0x000b6814
void MessageBox::hide()
{
    _bg->setScale(1.0f);
    _bg->runAction(
        Sequence::create(ScaleTo::create(0.2f, 0.01f), CallFunc::create([this] { toggleVisible(); }), nullptr));
}

}  // namespace mm
