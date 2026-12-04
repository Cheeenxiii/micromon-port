#include "game/HatcheryHatchDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryHatchDialog initWithItem:andTimeString:]  @ 0x00194590
bool HatcheryHatchDialog::initWithItemAndTimeString(const std::string& item0, const std::string& string1)
{
    if (!ax::Layer::init())
        return false;
    _itemName   = item0;
    _timeString = string1;
    loadBackground();
    loadButtons();
    drawTimeString();
    return true;
}

// PORT: -[HatcheryHatchDialog loadBackground]  @ 0x00194618
void HatcheryHatchDialog::loadBackground()
{
    auto* blackScreen = Sprite::create("BlackScreen.png");
    blackScreen->setPosition(Vec2(240.0f, 160.0f));
    blackScreen->setOpacity(170);
    addChild(blackScreen, 0);

    _background = Sprite::create("HatcheryHatchDialog.png");
    _background->setPosition(Vec2(240.0f, 160.0f));
    addChild(_background, 1);

    // The egg shows the element of the micromon inside.
    auto* gd                       = GameData::sharedData();
    const std::string micromonName = at(asMap(at(gd->itemsData(), _itemName)), "MicromonName").asString();
    const std::string element      = at(asMap(at(gd->mobimon(), micromonName)), "Element").asString();
    auto* egg                      = Sprite::create(nsformat("Egg_%@.png", element));
    egg->setPosition(Vec2(43.0f, 54.0f));
    egg->setScale(0.8f);
    _background->addChild(egg, 1000);
}

// PORT: -[HatcheryHatchDialog loadButtons]  @ 0x00194808
void HatcheryHatchDialog::loadButtons()
{
    auto* yesItem = MenuItemImage::create("HatcheryHatchDialogYes1.png", "HatcheryHatchDialogYes2.png",
                                          [this](ax::Object*) { yes(); });
    auto* noItem  = MenuItemImage::create("HatcheryHatchDialogNo1.png", "HatcheryHatchDialogNo2.png",
                                          [this](ax::Object*) { no(); });
    auto* menu    = Menu::create(yesItem, noItem, nullptr);
    menu->alignItemsHorizontallyWithPadding(8.0f);
    menu->setPosition(Vec2(300.0f, 110.0f));
    addChild(menu, 2);
}

// PORT: -[HatcheryHatchDialog drawItemIcon]  @ 0x00194904
void HatcheryHatchDialog::drawItemIcon() {}

// PORT: -[HatcheryHatchDialog drawTimeString]  @ 0x00194908
void HatcheryHatchDialog::drawTimeString()
{
    auto* label = Label::createWithBMFont("Karnivore24.fnt", _timeString);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(110.0f, 22.0f));
    _background->addChild(label, 100);
}

// PORT: -[HatcheryHatchDialog yes]  @ 0x001949a0
void HatcheryHatchDialog::yes()
{
    if (auto* hatchery = dynamic_cast<Hatchery*>(getParent()))
        hatchery->hatchDialogYes();
}

// PORT: -[HatcheryHatchDialog no]  @ 0x001949c8
void HatcheryHatchDialog::no()
{
    if (auto* hatchery = dynamic_cast<Hatchery*>(getParent()))
        hatchery->hatchDialogNo();
}

}  // namespace mm
