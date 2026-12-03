#include "game/CurrencyView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CurrencyView init]
// PORT-AUTO
bool CurrencyView::init()
{
    if (!ax::Layer::init())
        return false;
    {
        auto IVar1          = GameData::sharedData();
        auto iVar2          = (IVar1)->diamonds();
        _displayingDiamonds = iVar2;
        _displayedTotalEggs = 0;
        _pressAble          = 1;
        this->loadMenu();
        this->updateCurrencyLabels();
        this->schedule([this](float dt) {
            (void)dt;
            updateCurrencyLabels();
        }, 0.09f, "updateCurrencyLabels");
        this->loadEggsIndicator();
    }
    return true;
}

// PORT: -[CurrencyView onEnter]  @ 0x00127d64
void CurrencyView::onEnter()
{
    ax::Layer::onEnter();
    _pressAble          = true;
    _displayingDiamonds = GameData::sharedData()->diamonds();
    if (_specialCurrencyLabel)
        _specialCurrencyLabel->setString(nsformat("%d", _displayingDiamonds));
}

// PORT: -[CurrencyView loadMenu]  @ 0x00127e2c
void CurrencyView::loadMenu()
{
    // iPhone layout only (iVar12 == 1 in the original; the iPad branches are dropped).
    _menu = ax::Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 2);
    auto gd      = GameData::sharedData();
    bool iphone5 = gd->iphone5();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    auto shop = ax::MenuItemImage::create("CurrencyViewShop1.png", "CurrencyViewShop2.png",
                                          [this](ax::Object*) { shopButtonPressed(); });
    shop->setPosition(Vec2(iphone5 ? 345.0f : 335.0f, 294.0f));
    _menu->addChild(shop, 0);
    auto wheel = ax::MenuItemImage::create("CurrencyViewWheel1.png", "CurrencyViewWheel2.png",
                                           [this](ax::Object*) { wheelButtonPressed(); });
    wheel->setPosition(Vec2(iphone5 ? 265.0f : 240.0f, 294.0f));
    _menu->addChild(wheel, 0);
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);

    auto slots = ax::Sprite::create("CurrencySlots.png");
    slots->setAnchorPoint(Vec2(0.0f, 1.0f));
    addChild(slots, 1000);
    slots->setTag(0x9dd);
    _basicCurrencyLabel = ax::Label::createWithBMFont("KarnivoreNumbers.fnt", "0");
    _basicCurrencyLabel->setAnchorPoint(Vec2::ZERO);
    _basicCurrencyLabel->setPosition(Vec2(30.0f, 24.0f));
    slots->addChild(_basicCurrencyLabel, 1);
    _specialCurrencyLabel = ax::Label::createWithBMFont("KarnivoreNumbers.fnt", "0");
    _specialCurrencyLabel->setAnchorPoint(Vec2::ZERO);
    _specialCurrencyLabel->setPosition(Vec2(30.0f, 3.0f));
    slots->addChild(_specialCurrencyLabel, 1);

    auto buy = ax::MenuItemImage::create("CurrencySlotsBuy1.png", "CurrencySlotsBuy2.png",
                                         [this](ax::Object*) { diamondsButtonPressed(); });
    _menu->addChild(buy, 0);
    auto buy2 = ax::MenuItemImage::create("CurrencySlotsBuy1.png", "CurrencySlotsBuy2.png",
                                          [this](ax::Object*) { diamondsButtonPressed(); });
    _menu->addChild(buy2, 0);
    buy2->setScaleX(2.0f);
    buy2->setOpacity(0);
    if (!iphone5)
    {
        slots->setPosition(Vec2(62.0f, winSize().height - 5.0f));
        buy->setPosition(Vec2(163.0f, 295.0f));
        buy2->setPosition(Vec2(105.0f, 295.0f));
    }
    else
    {
        slots->setPosition(Vec2(10.0f, winSize().height - 5.0f));
        buy->setPosition(Vec2(108.0f, 295.0f));
        buy2->setPosition(Vec2(45.0f, 295.0f));
        auto online = ax::MenuItemImage::create("CurrencyViewOnline1.png", "CurrencyViewOnline2.png",
                                                [this](ax::Object*) { onlineButtonPressed(); });
        online->setPosition(Vec2(190.0f, 295.0f));
        // The lifted call is garbled (z is "/*?*/"); the button is added to the menu.
        _menu->addChild(online, 0);
    }
}

// PORT: -[CurrencyView loadEggsIndicator]  @ 0x00128508
void CurrencyView::loadEggsIndicator()
{
    _eggsIndicatorSprite = ax::Sprite::create("EggsIndicator.png");
    addChild(_eggsIndicatorSprite, 100);
    _eggsIndicatorLabel = ax::Label::createWithBMFont("KarnivoreRegular17White.fnt", "0");
    _eggsIndicatorSprite->addChild(_eggsIndicatorLabel, 0);
    _eggsIndicatorSprite->runAction(ax::RepeatForever::create(
        ax::Sequence::create(ax::ScaleTo::create(0.55f, 1.08f), ax::ScaleTo::create(0.55f, 1.0f), nullptr)));
    // iPhone layout only.
    float x = GameData::sharedData()->iphone5() ? 295.0f : 275.0f;
    _eggsIndicatorSprite->setPosition(_menu->getPosition() + Vec2(x, 281.0f));
    const Size& cs = _eggsIndicatorSprite->getContentSize();
    _eggsIndicatorLabel->setPosition(Vec2(cs.width * 0.5f - 0.5f, cs.height * 0.5f));
}

// PORT: -[CurrencyView updateCurrencyLabels]  @ 0x00128a18
void CurrencyView::updateCurrencyLabels()
{
    auto gd = GameData::sharedData();
    _basicCurrencyLabel->setString(nsformat("%d", gd->gold()));
    int diamonds = gd->diamonds();
    if (_displayingDiamonds != diamonds)
    {
        if (_displayingDiamonds < diamonds)
        {
            int n = diamonds;
            if (diamonds - (_displayingDiamonds + 12) < 1001)
                n = _displayingDiamonds + 12;
            _displayingDiamonds = n;
            Audio::shared().playEffect("Chiching SFX.wav");
            if (_displayingDiamonds > diamonds)
                _displayingDiamonds = diamonds;
        }
        else if (diamonds < _displayingDiamonds)
        {
            int n = diamonds;
            if ((_displayingDiamonds - 12) - diamonds < 1001)
                n = _displayingDiamonds - 12;
            _displayingDiamonds = n;
            Audio::shared().playEffect("Chiching SFX.wav");
            if (diamonds > _displayingDiamonds)
                _displayingDiamonds = diamonds;
        }
    }
    if (_specialCurrencyLabel)
        _specialCurrencyLabel->setString(nsformat("%d", _displayingDiamonds));
    int eggs = gd->silverEggs() + gd->goldenEggs();
    if (eggs < 1)
    {
        // The lifted call is garbled; the indicator is hidden when there are no eggs.
        // (init runs this before loadEggsIndicator: nil messages in the original.)
        if (_eggsIndicatorSprite)
            _eggsIndicatorSprite->setVisible(false);
    }
    else
    {
        if (_eggsIndicatorSprite)
            _eggsIndicatorSprite->setVisible(true);
        if (_eggsIndicatorLabel)
            _eggsIndicatorLabel->setString(nsformat("%d", eggs));
    }
}

// PORT: -[CurrencyView disable]  @ 0x00128da4
void CurrencyView::disable()
{
    for (auto child : _menu->getChildren())
        if (auto item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(false);
}

// PORT: -[CurrencyView hideEverythingButNumbers]  @ 0x00128e7c
void CurrencyView::hideEverythingButNumbers()
{
    for (auto child : getChildren())
        if (child->getTag() != 0x9dd)
            child->setVisible(false);
}

// PORT: -[CurrencyView showEverything]  @ 0x00128f5c
void CurrencyView::showEverything()
{
    for (auto child : getChildren())
        child->setVisible(true);
}

// PORT: -[CurrencyView enable]  @ 0x00129024
void CurrencyView::enable()
{
    for (auto child : _menu->getChildren())
        if (auto item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(true);
}

// PORT: -[CurrencyView goldButtonPressed]  @ 0x001290fc
void CurrencyView::goldButtonPressed()
{
    if (!_pressAble)
        return;
    if (GameData::sharedData()->shoppingTutorialStage() > 0)
        return;
    if (dynamic_cast<Game*>(getParent()) && dynamic_cast<Game*>(getParent())->movieMode())
        return;
    _pressAble = false;
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->savePlayerPosition();
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto* scene = PremiumShop::sceneForBuyingGold())  // nullptr until PremiumShop is ported
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: -[CurrencyView diamondsButtonPressed]  @ 0x00129214
void CurrencyView::diamondsButtonPressed()
{
    if (!_pressAble)
        return;
    if (GameData::sharedData()->shoppingTutorialStage() > 0)
        return;
    if (dynamic_cast<Game*>(getParent()) && dynamic_cast<Game*>(getParent())->movieMode())
        return;
    _pressAble = false;
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->savePlayerPosition();
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())  // nullptr until PremiumShop is ported
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: -[CurrencyView shopButtonPressed]  @ 0x0012932c
void CurrencyView::shopButtonPressed()
{
    if (!_pressAble)
        return;
    int stage = GameData::sharedData()->shoppingTutorialStage();
    if (stage > 0 && stage != 3)
        return;
    if (dynamic_cast<Game*>(getParent()) && dynamic_cast<Game*>(getParent())->movieMode() &&
        GameData::sharedData()->shoppingTutorialStage() < 1)
        return;
    _pressAble = false;
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->savePlayerPosition();
    ax::Director::getInstance()->pushScene(PremiumShop::scene());
}

// PORT: -[CurrencyView wheelButtonPressed]  @ 0x00129488
void CurrencyView::wheelButtonPressed()
{
    if (!_pressAble)
        return;
    int stage = GameData::sharedData()->shoppingTutorialStage();
    if (stage > 0 && stage != 0x14)
        return;
    if (dynamic_cast<Game*>(getParent()) && dynamic_cast<Game*>(getParent())->movieMode() &&
        GameData::sharedData()->shoppingTutorialStage() < 1)
        return;
    _pressAble = false;
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->savePlayerPosition();
    ax::Director::getInstance()->pushScene(stage == 0x14 ? MicroWheel::sceneWithEggType(1)
                                                         : MicroWheelSelection::scene());
}

// PORT: -[CurrencyView onlineButtonPressed]
// PORT-AUTO
void CurrencyView::onlineButtonPressed()
{
    auto IVar1 = ax::Director::getInstance();
    auto IVar2 = OnlineArena::scene();
    (IVar1)->pushScene(IVar2);
    return;
}

}  // namespace mm
