#include "game/NameSelection.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[NameSelection init]
bool NameSelection::init()
{
    if (!ax::Layer::init())
        return false;
    {
        this->loadBackground();
        this->loadTextField();
        this->loadButton();
    }
    return true;
}

// PORT: -[NameSelection loadBackground]  @ 0x00196fa0
void NameSelection::loadBackground()
{
    _box = Sprite::create("PROBattlePostScreenNamingBox.png");
    _box->setPosition(Vec2(240.0f, 245.0f));
    addChild(_box, 0);
}

// PORT: -[NameSelection loadTextField]  @ 0x00197014
void NameSelection::loadTextField()
{
    // Nicknames are at most 8 characters.
    _field = TextField::create(Size(320.0f, 30.0f), "Arial", 22.0f);
    _field->setMaxLength(8);
    _field->setPosition(Vec2(20.0f, 20.0f));
    _box->addChild(_field, 1);
}

// PORT: -[NameSelection loadButton]  @ 0x001970bc
void NameSelection::loadButton()
{
    auto* confirm =
        MenuItemImage::create("PROBattlePostScreenNamingConfirm1.png", "PROBattlePostScreenNamingConfirm2.png",
                              [this](ax::Object*) { buttonPressed(); });
    confirm->setPosition(Vec2(310.0f, -20.0f));
    auto* menu = Menu::create(confirm, nullptr);
    menu->setPosition(Vec2::ZERO);
    _box->addChild(menu, 0);
}

// PORT: -[NameSelection textField]  @ 0x00197194
TextField* NameSelection::textField()
{
    return _field;
}

// PORT: -[NameSelection buttonPressed]  @ 0x001971a4
void NameSelection::buttonPressed()
{
    // An empty name is refused: the button does nothing.
    const std::string name = _field->text();
    if (name.empty())
        return;
    _field->resign();
    if (auto* screen = dynamic_cast<PROBattlePostScreen*>(getParent()))
        screen->nameChosen(name);
}

}  // namespace mm
