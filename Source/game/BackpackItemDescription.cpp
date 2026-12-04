#include "game/BackpackItemDescription.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[BackpackItemDescription init]
bool BackpackItemDescription::init()
{
    if (!ax::Node::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadLabel();
    return true;
}

// PORT: -[BackpackItemDescription loadBackground]  @ 0x0012feb8
void BackpackItemDescription::loadBackground()
{
    _background = Sprite::create("General_CommentBar.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.0f));
    _background->setPosition(Vec2(winSize().width - (_usingIPad ? 148.0f : 74.0f), 0.0f));
    addChild(_background, 0);
}

// PORT: -[BackpackItemDescription loadLabel]  @ 0x0012ffb8
void BackpackItemDescription::loadLabel()
{
    _label = Label::createWithBMFont("KarnivoreBlack22.fnt", "");
    _label->setAnchorPoint(Vec2::ZERO);
    const int s = _usingIPad ? 2 : 1;
    _label->setPosition(Vec2(static_cast<float>(s * 5), static_cast<float>(s * 3)));
    _label->setScale(0.7f);
    addChild(_label, 10);
}

// PORT: -[BackpackItemDescription setDescriptionForItem:]  @ 0x00130090
void BackpackItemDescription::setDescriptionForItem(const std::string& item0)
{
    // No item (empty page) clears the bar.
    if (item0.empty())
        setText("");
    else
        setText(nsformat("%@: %@", item0, descriptionForItem(item0)));
}

// PORT: -[BackpackItemDescription setText:]  @ 0x00130104
void BackpackItemDescription::setText(const std::string& text0)
{
    _label->setString(text0);
}

// PORT: -[BackpackItemDescription descriptionForItem:]  @ 0x00130124
std::string BackpackItemDescription::descriptionForItem(const std::string& item0)
{
    return at(asMap(at(GameData::sharedData()->itemsData(), item0)), "Description").asString();
}

}  // namespace mm
