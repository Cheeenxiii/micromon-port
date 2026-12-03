#include "game/PROBattleChipsCurrencies.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleChipsCurrencies init]  @ 0x001bd038
bool PROBattleChipsCurrencies::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadButton();
    loadLabels();
    updateLabels();
    return true;
}

// PORT: -[PROBattleChipsCurrencies loadBackground]  @ 0x001bd0f0
void PROBattleChipsCurrencies::loadBackground()
{
    _goldSlot = Sprite::create("PROBattleChipsCurrenciesBase.png");
    _goldSlot->setAnchorPoint(Vec2(0.5f, 1.0f));
    addChild(_goldSlot, 0);
    _diamondSlot = Sprite::create("PROBattleChipsCurrenciesBase.png");
    _diamondSlot->setAnchorPoint(Vec2(0.5f, 1.0f));
    addChild(_diamondSlot, 0);
    auto* goldIcon    = Sprite::create("General_Gold.png");
    auto* diamondIcon = Sprite::create("General_Diamond.png");
    addChild(goldIcon, 1);
    addChild(diamondIcon, 1);

    const float height = winSize().height;
    if (GameData::sharedData()->iphone5())
    {
        _goldSlot->setPosition(Vec2(340.0f, height - 5.0f));
        _diamondSlot->setPosition(Vec2(450.0f, height - 5.0f));
        goldIcon->setPosition(Vec2(290.0f, height - 12.0f));
        diamondIcon->setPosition(Vec2(400.0f, height - 12.0f));
    }
    else if (!_usingIPad)
    {
        _goldSlot->setPosition(Vec2(290.0f, height - 5.0f));
        _diamondSlot->setPosition(Vec2(395.0f, height - 5.0f));
        goldIcon->setPosition(Vec2(240.0f, height - 12.0f));
        diamondIcon->setPosition(Vec2(345.0f, height - 12.0f));
    }
    else
    {
        _goldSlot->setPosition(Vec2(575.0f, height - 10.0f));
        _diamondSlot->setPosition(Vec2(790.0f, height - 10.0f));
        goldIcon->setPosition(Vec2(480.0f, height - 24.0f));
        diamondIcon->setPosition(Vec2(690.0f, height - 24.0f));
    }
    goldIcon->setScale(1.2f);
    diamondIcon->setScale(1.15f);
}

// PORT: -[PROBattleChipsCurrencies loadButton]  @ 0x001bd66c
void PROBattleChipsCurrencies::loadButton()
{
    _plus            = MenuItemImage::create("PROBattleChipsCurrenciesPlus1.png", "PROBattleChipsCurrenciesPlus2.png",
                                             [this](ax::Object*) { plusPressed(); });
    const float unit = _usingIPad ? 2.0f : 1.0f;
    _plus->setPosition(Vec2(90.0f * unit, 9.0f * unit));
    auto* menu = Menu::create(_plus, nullptr);
    menu->setPosition(Vec2::ZERO);
    _diamondSlot->addChild(menu, 0);
}

// PORT: -[PROBattleChipsCurrencies loadLabels]  @ 0x001bd780
void PROBattleChipsCurrencies::loadLabels()
{
    const float unit = _usingIPad ? 2.0f : 1.0f;
    _goldLabel       = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _goldLabel->setPosition(Vec2(33.0f * unit, 9.0f * unit));
    _goldSlot->addChild(_goldLabel, 0);
    _diamondLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _diamondLabel->setPosition(Vec2(33.0f * unit, 9.0f * unit));
    _diamondSlot->addChild(_diamondLabel, 0);
}

// PORT: -[PROBattleChipsCurrencies updateLabels]  @ 0x001bd8d0
void PROBattleChipsCurrencies::updateLabels()
{
    GameData* data = GameData::sharedData();
    _goldLabel->setString(nsformat("%d", data->gold()));
    _diamondLabel->setString(nsformat("%d", data->diamonds()));
}

// PORT: -[PROBattleChipsCurrencies plusPressed]  @ 0x001bd9ac
void PROBattleChipsCurrencies::plusPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    // Real-money purchases are free in this port; PremiumShop is not ported yet.
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: -[PROBattleChipsCurrencies disable]  @ 0x001bda38
void PROBattleChipsCurrencies::disable()
{
    _plus->setEnabled(false);
}

// PORT: -[PROBattleChipsCurrencies enable]  @ 0x001bda58
void PROBattleChipsCurrencies::enable()
{
    _plus->setEnabled(true);
}

}  // namespace mm
