#include "game/HatcheryCurrencyView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryCurrencyView init]  @ 0x00149dc0
bool HatcheryCurrencyView::init()
{
    if (!ax::Node::init())
        return false;
    loadLabels();
    updateLabels();
    return true;
}

// PORT: -[HatcheryCurrencyView loadLabels]  @ 0x00149e18
void HatcheryCurrencyView::loadLabels()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 10);

    auto* plusGoldItem    = MenuItemImage::create("CurrencyViewPlus1New.png", "CurrencyViewPlus2New.png",
                                                  [this](ax::Object*) { plusGold(); });
    auto* plusDiamondItem = MenuItemImage::create("CurrencyViewPlus1New.png", "CurrencyViewPlus2New.png",
                                                  [this](ax::Object*) { plusDiamond(); });
    plusGoldItem->setPosition(Vec2(329.0f, 308.0f));
    plusDiamondItem->setPosition(Vec2(464.0f, 308.0f));
    _menu->addChild(plusGoldItem, 0);
    _menu->addChild(plusDiamondItem, 0);

    auto* goldBackground    = Sprite::create("CurrencyViewBackgroundNew.png");
    auto* diamondBackground = Sprite::create("CurrencyViewBackgroundNew.png");
    diamondBackground->setAnchorPoint(Vec2(0.5f, 1.0f));
    goldBackground->setAnchorPoint(Vec2(0.5f, 1.0f));
    goldBackground->setPosition(Vec2(295.0f, 320.0f));
    diamondBackground->setPosition(Vec2(430.0f, 320.0f));
    addChild(goldBackground, 5);
    addChild(diamondBackground, 5);

    _goldLabel    = Label::createWithBMFont("Karnivore24.fnt", "");
    _specialLabel = Label::createWithBMFont("Karnivore24.fnt", "");
    _goldLabel->setAnchorPoint(Vec2::ZERO);
    _specialLabel->setAnchorPoint(Vec2::ZERO);
    _goldLabel->setPosition(Vec2(15.0f, 6.0f));
    _specialLabel->setPosition(Vec2(15.0f, 6.0f));
    goldBackground->addChild(_goldLabel, 0);
    diamondBackground->addChild(_specialLabel, 0);

    auto* goldIcon    = Sprite::create("General_Gold.png");
    auto* diamondIcon = Sprite::create("General_Diamond.png");
    diamondIcon->setAnchorPoint(Vec2(1.0f, 0.0f));
    goldIcon->setAnchorPoint(Vec2(1.0f, 0.0f));
    diamondIcon->setPosition(Vec2(12.0f, -3.0f));
    goldIcon->setPosition(Vec2(12.0f, -3.0f));
    goldBackground->addChild(goldIcon, 100);
    diamondBackground->addChild(diamondIcon, 100);
}

// PORT: -[HatcheryCurrencyView plusGold]  @ 0x0014a16c
void HatcheryCurrencyView::plusGold()
{
    // The plus buttons exist in the original but do nothing.
}

// PORT: -[HatcheryCurrencyView plusDiamond]  @ 0x0014a170
void HatcheryCurrencyView::plusDiamond() {}

// PORT: -[HatcheryCurrencyView deactivate]  @ 0x0014a174
void HatcheryCurrencyView::deactivate()
{
    if (!_menu)
        return;
    for (auto* child : _menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(false);
}

// PORT: -[HatcheryCurrencyView activate]  @ 0x0014a24c
void HatcheryCurrencyView::activate()
{
    if (!_menu)
        return;
    for (auto* child : _menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(true);
}

// PORT: -[HatcheryCurrencyView updateLabels]  @ 0x0014a324
void HatcheryCurrencyView::updateLabels()
{
    _goldLabel->setString(nsformat("%d", GameData::sharedData()->gold()));
    _specialLabel->setString(nsformat("%d", GameData::sharedData()->diamonds()));
}

}  // namespace mm
