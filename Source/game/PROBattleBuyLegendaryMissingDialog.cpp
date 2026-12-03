#include "game/PROBattleBuyLegendaryMissingDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuyLegendaryMissingDialog init]  @ 0x001bbce0
bool PROBattleBuyLegendaryMissingDialog::init()
{
    if (!ax::Layer::init())
        return false;
    loadDialog();
    loadMenu();
    return true;
}

// PORT: -[PROBattleBuyLegendaryMissingDialog loadDialog]  @ 0x001bbd38
void PROBattleBuyLegendaryMissingDialog::loadDialog()
{
    _dialog = Sprite::create("PROBattleBuyLegendaryMissingBG.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_dialog, 0);
    // The dialog pops open from half size.
    _dialog->setScale(0.5f);
    _dialog->runAction(ScaleTo::create(0.07f, 1.0f));
}

// PORT: -[PROBattleBuyLegendaryMissingDialog loadMenu]  @ 0x001bbe90
void PROBattleBuyLegendaryMissingDialog::loadMenu()
{
    auto* yes = MenuItemImage::create("PROBattleBuyLegendaryMissingYes1.png", "PROBattleBuyLegendaryMissingYes2.png",
                                      [this](ax::Object*) { yesPressed(); });
    auto* no  = MenuItemImage::create("PROBattleBuyLegendaryMissingNo1.png", "PROBattleBuyLegendaryMissingNo2.png",
                                      [this](ax::Object*) { noPressed(); });
    const float centerX = _dialog->getContentSize().width * 0.5f;
    yes->setPosition(Vec2(centerX, 80.0f));
    no->setPosition(Vec2(centerX, 35.0f));
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2::ZERO);
    _dialog->addChild(menu, 0);
}

// PORT: -[PROBattleBuyLegendaryMissingDialog yesPressed]  @ 0x001bc004
void PROBattleBuyLegendaryMissingDialog::yesPressed()
{
    // Buying diamonds is free in this port and the original only plays the sound here.
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[PROBattleBuyLegendaryMissingDialog noPressed]  @ 0x001bc044
void PROBattleBuyLegendaryMissingDialog::noPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    if (auto* parent = dynamic_cast<PROBattleBuyLegendary*>(getParent()))
        parent->cancelMissingDialog();
}

}  // namespace mm
