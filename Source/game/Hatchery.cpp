#include "game/Hatchery.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[Hatchery init]  @ 0x0013d680
bool Hatchery::init()
{
    if (!ax::Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _usingIPad = GameData::sharedData()->ipad();
    // [CCTextureCache startDisposalPoolNamed:@"hatchery"]: Axmol has no disposal pools.
    Audio::shared().playBackgroundMusic("HatcherySong.mp3", true);
    GameData::sharedData()->setTempBGMBeingPlayed("HatcherySong.mp3");
    loadBackground();
    loadBackIcons();
    loadBars();
    loadNavigation();
    loadCurrencyView();
    // Opens on the "den" tab: the first button of the main menu.
    _navigation->buttonPressed(_navigation->menu()->getChildByTag(1));
    return true;
}

// PORT: -[Hatchery onEnter]  @ 0x0013d83c
void Hatchery::onEnter()
{
    ax::Layer::onEnter();
    GameData::sharedData()->setGameState(1);
    GameData::sharedData()->setComingFromShop(true);
    _bars->updateData();
}

// PORT: -[Hatchery loadBackground]  @ 0x0013d8d4
void Hatchery::loadBackground()
{
    auto* background = Sprite::create("MicroWheelSilverBG.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.3f);

    auto* buttonBase = Sprite::create("HatcheryButtonBase.png");
    buttonBase->setAnchorPoint(Vec2::ZERO);
    buttonBase->setPosition(Vec2(0.0f, _usingIPad ? 40.0f : 20.0f));
    addChild(buttonBase, 2);
}

// PORT: -[Hatchery loadBackIcons]  @ 0x0013d9f4
void Hatchery::loadBackIcons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    // A huge tiled copy of the texture that scrolls diagonally behind the screen.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
    Director::getInstance()->getTextureCache()->removeTextureForKey("MicroWheelScrollTexture.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[Hatchery repositionScrollingTexture]  @ 0x0013dc20
void Hatchery::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[Hatchery loadBars]  @ 0x0013dcfc
void Hatchery::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
    _bars->setBottomText("Welcome to the Hatching Center");

    auto* title = Sprite::create("HatcheryTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    _bars->addChild(title, 1001);
}

// PORT: -[Hatchery loadNavigation]  @ 0x0013de74
void Hatchery::loadNavigation()
{
    _navigation = mm::create<HatcheryNavigation>();
    addChild(_navigation, 43);
}

// PORT: -[Hatchery loadListWithMode:]  @ 0x0013dee4
void Hatchery::loadListWithMode(const std::string& mode0)
{
    if (_list)
    {
        _list->removeFromParentAndCleanup(true);
        _list = nullptr;
    }
    _list = mm::create<HatcheryList>([&](HatcheryList* o) { return o->initWithMode(mode0); });
    _list->setPosition(Vec2::ZERO);
    addChild(_list, 100);
}

// PORT: -[Hatchery loadMainScene]  @ 0x0013df9c
void Hatchery::loadMainScene()
{
    _navigation->loadMainMenu();
    if (_list)
    {
        _list->removeFromParentAndCleanup(true);
        _list = nullptr;
    }
    _currencyView->setVisible(false);
}

// PORT: -[Hatchery loadCurrencyView]  @ 0x0013e00c
void Hatchery::loadCurrencyView()
{
    _currencyView = mm::create<HatcheryCurrencyView>();
    _currencyView->setPosition(Vec2::ZERO);
    addChild(_currencyView, 100000);
    _currencyView->setVisible(false);
}

// PORT: -[Hatchery showDialogWithText:]  @ 0x0013e0b8
void Hatchery::showDialogWithText(const std::string& text0)
{
    auto* gd = GameData::sharedData();
    if (_messageDialog)
    {
        _messageDialog->removeFromParentAndCleanup(true);
        _messageDialog = nullptr;
    }
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _messageDialog = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _messageDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_messageDialog, 10000);
    if (_usingIPad)
        _messageDialog->setScale(1.2f);

    auto* label           = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    const Size dialogSize = _messageDialog->getContentSize();
    label->setPosition(Vec2(dialogSize.width * 0.5f, dialogSize.height * 0.5f + (_usingIPad ? 22.0f : 11.0f)));
    label->setScale(0.8f);
    label->setTag(10);
    _messageDialog->addChild(label, 0);

    // The screen is locked until the dialog goes away (a second later, or on touch).
    gd->setMenuToEnabledValue(_navigation->menu(), false);
    if (_navigation->subMenu())
        gd->setMenuToEnabledValue(_navigation->subMenu(), false);
    schedule([this](float) { removeMessageDialog(); }, 1.0f, "removeMessageDialog");
    gd->setMenuToEnabledValue(_navigation->backMenu(), false);
    if (_list && _list->menu())
        gd->setMenuToEnabledValue(_list->menu(), false);
    if (_list && _list->scroller())
        gd->setMenuToEnabledValue(_list->scroller()->menu(), false);
    _bars->disable();
}

// PORT: -[Hatchery showConfirmationDialog:]  @ 0x0013e53c
void Hatchery::showConfirmationDialog(const std::string& dialog0)
{
    auto* gd = GameData::sharedData();
    if (_confirmationDialog)
    {
        _confirmationDialog->removeFromParentAndCleanup(true);
        _confirmationDialog = nullptr;
    }
    gd->setMenuToEnabledValue(_navigation->backMenu(), false);
    _confirmationDialog = Sprite::create("HatcheryReleaseDialog.png");
    _confirmationDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_confirmationDialog, 10000);

    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* menu    = Menu::create();
    menu->setPosition(Vec2::ZERO);
    _confirmationDialog->addChild(menu, 0);

    auto* buyItem =
        MenuItemImage::create("HatcheryBuyDialogBuy1.png", "HatcheryBuyDialogBuy2.png",
                              [this](ax::Object* sender) { confirmationButton(static_cast<ax::Node*>(sender)); });
    buyItem->setTag(0);
    buyItem->setPosition(Vec2(374.0f * k, 100.0f * k));
    menu->addChild(buyItem);

    auto* cancelItem =
        MenuItemImage::create("HatcheryBuyDialogCancel1.png", "HatcheryBuyDialogCancel2.png",
                              [this](ax::Object* sender) { confirmationButton(static_cast<ax::Node*>(sender)); });
    cancelItem->setTag(1);
    cancelItem->setPosition(Vec2(264.0f * k, 100.0f * k));
    menu->addChild(cancelItem);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", dialog0);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(224.0f * k, 157.0f * k));
    _confirmationDialog->addChild(label, 1000);

    if (auto* element = Sprite::create(nsformat("%@_ATB.png", dialog0)))
    {
        element->setPosition(Vec2(183.0f * k, 169.0f * k));
        element->setScale(1.5f);
        _confirmationDialog->addChild(element, 100);
    }
    if (_usingIPad)
        _confirmationDialog->setScale(1.2f);
}

// PORT: -[Hatchery askForHatchingEggItemNamed:withTimeString:]  @ 0x0013e990
void Hatchery::askForHatchingEggItemNamedWithTimeString(const std::string& named0, const std::string& string1)
{
    GameData::sharedData()->setMenuToEnabledValue(_navigation->backMenu(), false);
    if (_hatchDialog)
    {
        _hatchDialog->removeFromParentAndCleanup(true);
        _hatchDialog = nullptr;
    }
    _hatchDialog = mm::create<HatcheryHatchDialog>(
        [&](HatcheryHatchDialog* o) { return o->initWithItemAndTimeString(named0, string1); });
    _hatchDialog->setPosition(Vec2::ZERO);
    addChild(_hatchDialog, 1000);
}

// PORT: -[Hatchery hatchDialogYes]  @ 0x0013ea90
void Hatchery::hatchDialogYes()
{
    auto* gd = GameData::sharedData();
    _navigation->resetSubMenuButtons();
    if (_list)
        _list->acceptHatchEgg();
    gd->setMenuToEnabledValue(_navigation->subMenu(), true);
    if (_list)
    {
        gd->setMenuToEnabledValue(_list->menu(), true);
        if (_list->scroller())
            gd->setMenuToEnabledValue(_list->scroller()->menu(), true);
    }
    gd->setMenuToEnabledValue(_navigation->backMenu(), true);
    if (_hatchDialog)
    {
        _hatchDialog->removeFromParentAndCleanup(true);
        _hatchDialog = nullptr;
    }
}

// PORT: -[Hatchery hatchDialogNo]  @ 0x0013ec04
void Hatchery::hatchDialogNo()
{
    auto* gd = GameData::sharedData();
    _navigation->resetSubMenuButtons();
    gd->setMenuToEnabledValue(_navigation->subMenu(), true);
    if (_list)
    {
        gd->setMenuToEnabledValue(_list->menu(), true);
        if (_list->scroller())
            gd->setMenuToEnabledValue(_list->scroller()->menu(), true);
    }
    gd->setMenuToEnabledValue(_navigation->backMenu(), true);
    if (_hatchDialog)
    {
        _hatchDialog->removeFromParentAndCleanup(true);
        _hatchDialog = nullptr;
    }
}

// PORT: -[Hatchery confirmationButton:]  @ 0x0013ed4c
void Hatchery::confirmationButton(ax::Node* button0)
{
    auto* gd = GameData::sharedData();
    _navigation->resetSubMenuButtons();
    const int tag = button0->getTag();
    if (tag == 1)
    {
        Audio::shared().playEffect("UI Back.wav");
    }
    else if (tag == 0)
    {
        Audio::shared().playEffect("UI Select.wav");
        if (_navigation->myDen() && _list)
            _list->denReleaseMicromon();
    }
    removeConfirmationDialog();
    gd->setMenuToEnabledValue(_navigation->subMenu(), true);
    if (_list)
    {
        gd->setMenuToEnabledValue(_list->menu(), true);
        if (_list->scroller())
            gd->setMenuToEnabledValue(_list->scroller()->menu(), true);
    }
    gd->setMenuToEnabledValue(_navigation->backMenu(), true);
}

// PORT: -[Hatchery removeMessageDialog]  @ 0x0013ef4c
void Hatchery::removeMessageDialog()
{
    auto* gd = GameData::sharedData();
    if (_list)
    {
        // Swapping with an empty slot leaves the sub menu buttons as they were.
        std::string text;
        if (_messageDialog)
            if (auto* label = dynamic_cast<ax::Label*>(_messageDialog->getChildByTag(10)))
                text = label->getString();
        if (text != "You can't swap an empty slot!")
            _navigation->resetSubMenuButtons();
    }
    unschedule("removeMessageDialog");
    if (_messageDialog)
    {
        _messageDialog->removeFromParentAndCleanup(true);
        _messageDialog = nullptr;
    }
    const bool denSwapping = _list && _list->denSwapping();
    if (!denSwapping)
        gd->setMenuToEnabledValue(_navigation->subMenu(), true);
    if (_list)
    {
        gd->setMenuToEnabledValue(_list->menu(), true);
        if (_list->scroller())
            gd->setMenuToEnabledValue(_list->scroller()->menu(), true);
    }
    gd->setMenuToEnabledValue(_navigation->backMenu(), true);
    if (_navigation->subMenu())
        gd->setMenuToEnabledValue(_navigation->subMenu(), true);
    if (_list && _list->menu())
        gd->setMenuToEnabledValue(_list->menu(), true);
    if (_list && _list->scroller())
        gd->setMenuToEnabledValue(_list->scroller()->menu(), true);
    _bars->enable();
}

// PORT: -[Hatchery removeConfirmationDialog]  @ 0x0013f2ac
void Hatchery::removeConfirmationDialog()
{
    if (!_confirmationDialog)
        return;
    _confirmationDialog->removeFromParentAndCleanup(true);
    _confirmationDialog = nullptr;
}

// PORT: -[Hatchery updateHatchingEggs]  @ 0x0013f2e0
void Hatchery::updateHatchingEggs()
{
    GameData::sharedData()->updateEggHatchingCounters();
}

// PORT: -[Hatchery hideUIForPartySelection]  @ 0x0013f314
void Hatchery::hideUIForPartySelection()
{
    _bars->setVisible(false);
}

// PORT: -[Hatchery recoverUIFromPartySelection]  @ 0x0013f334
void Hatchery::recoverUIFromPartySelection()
{
    _bars->setVisible(true);
}

// PORT: -[Hatchery ccTouchesEnded:withEvent:]  @ 0x0013f354
void Hatchery::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_messageDialog)
        return;
    if (_list && _list->infoDialog())
    {
        _navigation->resetSubMenuButtons();
        if (auto* menu = _navigation->menu())
            for (auto* child : menu->getChildren())
                if (auto* item = dynamic_cast<ax::MenuItem*>(child))
                    item->setEnabled(true);
    }
    removeMessageDialog();
}

// PORT: -[Hatchery barsCloseButtonPressed]  @ 0x0013f4a0
void Hatchery::barsCloseButtonPressed()
{
    auto* closeButton = ax::Node::create();
    closeButton->setTag(99);
    _navigation->buttonPressed(closeButton);
}

// PORT: -[Hatchery barsWantToBuyDiamonds]  @ 0x0013f4fc
void Hatchery::barsWantToBuyDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())  // nullptr until PremiumShop is ported
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: -[Hatchery barsWantToBuyGold]  @ 0x0013f588
void Hatchery::barsWantToBuyGold()
{
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto* scene = PremiumShop::sceneForBuyingGold())  // nullptr until PremiumShop is ported
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: +[Hatchery scene]  @ 0x0013d630
ax::Scene* Hatchery::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<Hatchery>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
