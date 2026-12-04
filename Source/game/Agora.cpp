#include "game/Agora.h"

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

// Removes a node whose own callback may still be running (a button of the node asked the shop to close it). The
// node stays alive until the end of the frame.
template <class T>
void detach(T*& node)
{
    if (node)
    {
        node->retain();
        node->removeFromParentAndCleanup(true);
        node->autorelease();
        node = nullptr;
    }
}
}  // namespace

// PORT: -[Agora init]  @ 0x0013bc08
bool Agora::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"agora"]: Axmol has no disposal pools.
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadBackIcons();
    loadBars();
    loadMainMenu();
    loadDescriptionLabelWithText("Description bar");
    return true;
}

// PORT: -[Agora updateTrainerTimers]  @ 0x0013bd10
void Agora::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[Agora onEnter]  @ 0x0013bd70
void Agora::onEnter()
{
    ax::Layer::onEnter();
    GameData::sharedData()->setGameState(1);
    GameData::sharedData()->setComingFromShop(true);
    _bars->updateData();
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[Agora onExit]  @ 0x0013be28
void Agora::onExit()
{
    ax::Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[Agora loadBackground]  @ 0x0013be74
void Agora::loadBackground()
{
    _background = Sprite::create("PremiumShopBG.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (_usingIPad)
        _background->setScale(1.2f);

    auto* title = Sprite::create("AgoraTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height));
    addChild(title, 2000);
}

// PORT: -[Agora loadBackIcons]  @ 0x0013bfe0
void Agora::loadBackIcons()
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

// PORT: -[Agora repositionScrollingTexture]  @ 0x0013c20c
void Agora::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[Agora loadCurrencyView]  @ 0x0013c2e8
void Agora::loadCurrencyView()
{
    _currencyView = mm::create<HatcheryCurrencyView>();
    _currencyView->setPosition(Vec2(GameData::sharedData()->iphone5() ? 60.0f : 0.0f, 0.0f));
    addChild(_currencyView, 3);
}

// PORT: -[Agora loadMainMenu]  @ 0x0013c3a4
void Agora::loadMainMenu()
{
    detach(_mainMenu);
    _mainMenu = Menu::create();
    _mainMenu->setPosition(Vec2::ZERO);
    addChild(_mainMenu, 3);

    _buyButton  = MenuItemImage::create("AgoraBuy100.png", "AgoraBuy50.png",
                                        [this](ax::Object* sender) { mainMenuButtonPressed(sender); });
    _sellButton = MenuItemImage::create("AgoraSell100.png", "AgoraSell50.png",
                                        [this](ax::Object* sender) { mainMenuButtonPressed(sender); });
    _buyButton->setTag(1);
    _sellButton->setTag(2);

    const float k = _usingIPad ? 2.0f : 1.0f;
    _buyButton->setPosition(Vec2(40.0f * k, 240.0f * k));
    _sellButton->setPosition(Vec2(40.0f * k, 200.0f * k));
    _mainMenu->addChild(_buyButton, 0);
    _mainMenu->addChild(_sellButton, 0);
    _mainMenu->setVisible(false);
    // The shop opens on the buy list.
    mainMenuButtonPressed(_buyButton);
}

// PORT: -[Agora loadBackMenu]  @ 0x0013c5c0
void Agora::loadBackMenu()
{
    detach(_backMenu);
    _backMenu = Menu::create();
    _backMenu->setPosition(Vec2::ZERO);
    addChild(_backMenu, 3);

    auto* back =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { backButtonPressed(); });
    const Size size = back->getContentSize();
    back->setPosition(Vec2(winSize().width - size.width * 0.5f, size.height * 0.5f));
    _backMenu->addChild(back, 0);
}

// PORT: -[Agora loadItemViewerWithMode:]  @ 0x0013c770
void Agora::loadItemViewerWithMode(const std::string& mode0)
{
    detach(_itemViewer);
    _itemViewer = mm::create<AgoraItemViewer>([&](AgoraItemViewer* o) { return o->initWithMode(mode0); });
    _itemViewer->setPosition(Vec2::ZERO);
    addChild(_itemViewer, 100);
}

// PORT: -[Agora loadDescriptionLabelWithText:]  @ 0x0013c828
void Agora::loadDescriptionLabelWithText(const std::string& text0)
{
    _bars->setBottomText(text0);
}

// PORT: -[Agora loadBars]  @ 0x0013c848
void Agora::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 100);
}

// PORT: -[Agora mainMenuButtonPressed:]  @ 0x0013c8b8
void Agora::mainMenuButtonPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (tag == 2)
    {
        // Selling needs loot to sell.
        if (GameData::sharedData()->amountForCategory(3) < 1)
        {
            Audio::shared().playEffect("UI Error.wav");
            showMessageDialogWithText("You don't have any loot!");
            return;
        }
        Audio::shared().playEffect("UI Select.wav");
        loadItemViewerWithMode("SELL");
        _buyButton->setNormalImage(Sprite::create("AgoraBuy50.png"));
        _buyButton->setSelectedImage(Sprite::create("AgoraBuy15.png"));
        _sellButton->setNormalImage(Sprite::create("AgoraSell100.png"));
        _sellButton->setSelectedImage(Sprite::create("AgoraSell50.png"));
    }
    else if (tag == 1)
    {
        Audio::shared().playEffect("UI Select.wav");
        loadItemViewerWithMode("BUY");
        _buyButton->setNormalImage(Sprite::create("AgoraBuy100.png"));
        _buyButton->setSelectedImage(Sprite::create("AgoraBuy50.png"));
        _sellButton->setNormalImage(Sprite::create("AgoraSell50.png"));
        _sellButton->setSelectedImage(Sprite::create("AgoraSell15.png"));
    }
}

// PORT: -[Agora backButtonPressed]  @ 0x0013cb84
void Agora::backButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    Director::getInstance()->popScene();
}

// PORT: -[Agora updateCurrency]  @ 0x0013cbf0
void Agora::updateCurrency()
{
    _bars->updateData();
}

// PORT: -[Agora showMessageDialogWithText:]  @ 0x0013cc10
void Agora::showMessageDialogWithText(const std::string& text0)
{
    detach(_messageDialog);
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _messageDialog = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _messageDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_messageDialog, 10000);

    auto* label           = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    const Size dialogSize = _messageDialog->getContentSize();
    label->setScale(0.65f);
    label->setPosition(Vec2(dialogSize.width * 0.5f - (_usingIPad ? 10.0f : 5.0f),
                            dialogSize.height * 0.5f + (_usingIPad ? 20.0f : 10.0f)));
    _messageDialog->addChild(label, 0);

    // The shop is locked for a second while the message shows.
    schedule([this](float) { removeMessageDialog(); }, 1.0f, "removeMessageDialog");
    gd->setMenuToEnabledValue(_mainMenu, false);
    gd->setMenuToEnabledValue(_backMenu, false);
}

// PORT: -[Agora removeMessageDialog]  @ 0x0013cf58
void Agora::removeMessageDialog()
{
    unschedule("removeMessageDialog");
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_mainMenu, true);
    gd->setMenuToEnabledValue(_backMenu, true);
    if (!_messageDialog)
        return;
    Audio::shared().playEffect("UI Back.wav");
    detach(_messageDialog);
    if (_itemViewer)
        _itemViewer->messageDialogGone();
}

// PORT: -[Agora closeItemViewer]  @ 0x0013d070
void Agora::closeItemViewer()
{
    if (!_itemViewer)
        return;
    Audio::shared().playEffect("UI Back.wav");
    detach(_itemViewer);
    GameData::sharedData()->setMenuToEnabledValue(_mainMenu, true);
    loadDescriptionLabelWithText("Description bar");
}

// PORT: -[Agora getBackButton]  @ 0x0013d134
ax::MenuItem* Agora::getBackButton()
{
    // The back menu is only built by loadBackMenu, which the shop does not call: the original gets nil here.
    if (!_backMenu || _backMenu->getChildren().empty())
        return nullptr;
    return static_cast<ax::MenuItem*>(_backMenu->getChildren().at(0));
}

// PORT: -[Agora getBuyButton]  @ 0x0013d16c
ax::MenuItemImage* Agora::getBuyButton()
{
    return _buyButton;
}

// PORT: -[Agora getSellButton]  @ 0x0013d17c
ax::MenuItemImage* Agora::getSellButton()
{
    return _sellButton;
}

// PORT: -[Agora getCurrencyView]  @ 0x0013d18c
HatcheryCurrencyView* Agora::getCurrencyView()
{
    // Like the back menu, the currency view is never built by the shop.
    return _currencyView;
}

// PORT: -[Agora barsCloseButtonPressed]  @ 0x0013d19c
void Agora::barsCloseButtonPressed()
{
    backButtonPressed();
}

// PORT: -[Agora barsWantToBuyDiamonds]  @ 0x0013d1ac
void Agora::barsWantToBuyDiamonds()
{
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[Agora barsWantToBuyGold]  @ 0x0013d204
void Agora::barsWantToBuyGold()
{
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[Agora getBars]  @ 0x0013d25c
ShoppingBars* Agora::getBars()
{
    return _bars;
}

// PORT: -[Agora loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x0013d26c
void Agora::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                          std::function<void()> yes1,
                                                          std::function<void()> no2)
{
    _bars->disable();
    detach(_prompt);
    _prompt = mm::create<MicroWheelPrompt>([&](MicroWheelPrompt* o) {
        return o->initWithTextAndYesSelectorAndNoSelectorForTarget(text0, std::move(yes1), std::move(no2));
    });
    _prompt->setPosition(Vec2::ZERO);
    addChild(_prompt, 100);
}

// PORT: -[Agora yesBuyMoreGold]  @ 0x0013d360
void Agora::yesBuyMoreGold()
{
    detach(_prompt);
    _bars->enable();
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_mainMenu, true);
    gd->setMenuToEnabledValue(_backMenu, true);
    if (_itemViewer)
        _itemViewer->messageDialogGone();
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[Agora noBuyMoreGold]  @ 0x0013d4bc
void Agora::noBuyMoreGold()
{
    detach(_prompt);
    _bars->enable();
    Audio::shared().playEffect("UI Back.wav");
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_mainMenu, true);
    gd->setMenuToEnabledValue(_backMenu, true);
    if (_itemViewer)
        _itemViewer->messageDialogGone();
}

// PORT: -[Agora ccTouchesEnded:withEvent:]  @ 0x0013d5c8
void Agora::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1) {}

// PORT: +[Agora scene]  @ 0x0013bbb8
ax::Scene* Agora::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<Agora>());
    return scene;
}

}  // namespace mm
