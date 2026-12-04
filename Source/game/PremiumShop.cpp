#include "game/PremiumShop.h"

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

// Removes a child that may be in the middle of one of its own callbacks: it stays alive until the end of the frame.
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

void setChildrenEnabled(ax::Menu* menu, bool enabled)
{
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(enabled);
}
}  // namespace

// PORT: -[PremiumShop dealloc]  @ 0x001d1fe8
PremiumShop::~PremiumShop()
{
    GameData::sharedData()->setPremiumShopPushed(false);
    // [CCTextureCache stopDisposalPoolNamed:@"PremiumShop"]: Axmol has no disposal pools.
}

// PORT: -[PremiumShop init]  @ 0x001cf3ac
bool PremiumShop::init()
{
    if (!ax::Layer::init())
        return false;
    _enteredOnce = false;
    auto* gd     = GameData::sharedData();
    _usingIPad   = gd->ipad();
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    // [CCTextureCache startDisposalPoolNamed:@"PremiumShop"]: Axmol has no disposal pools.
    _savedSong = gd->tempBGMBeingPlayed();
    if (_savedSong != "ShopBGM1.mp3")
    {
        Audio::shared().playBackgroundMusic("ShopBGM1.mp3", true);
        gd->setTempBGMBeingPlayed("ShopBGM1.mp3");
    }
    loadBackground();
    loadBackIcons();
    loadBars();
    loadMenu();
    return true;
}

// PORT: -[PremiumShop initWithPromoOffer:]  @ 0x001cf598
bool PremiumShop::initWithPromoOffer(const ax::ValueMap& offer0)
{
    if (!ax::Layer::init())
        return false;
    _enteredOnce = false;
    auto* gd     = GameData::sharedData();
    _usingIPad   = gd->ipad();
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    // [CCTextureCache startDisposalPoolNamed:@"PremiumShop"]: Axmol has no disposal pools.
    _savedSong = gd->tempBGMBeingPlayed();
    if (_savedSong != "ShopBGM1.mp3")
    {
        Audio::shared().playBackgroundMusic("ShopBGM1.mp3", true);
        gd->setTempBGMBeingPlayed("ShopBGM1.mp3");
    }
    _promoOfferData = offer0;
    // This path does not load the scrolling background icons.
    loadBackground();
    loadBars();
    loadMenu();

    if (_promoOfferData.empty())
        return true;
    const Value& discountsValue = at(_promoOfferData, "Discounts (Percentages)");
    if (discountsValue.isNull())
        return true;
    const ValueMap& discounts = asMap(discountsValue);

    // The shop jumps to a category only when exactly one discount is above zero.
    int positive = 0;
    for (const auto& entry : discounts)
        if (objc::floatValue(entry.second) > 0.0f)
            ++positive;
    std::string key;
    if (positive == 1)
    {
        for (const auto& entry : discounts)
        {
            if (objc::floatValue(entry.second) > 0.0f)
            {
                key = entry.first;
                break;
            }
        }
    }
    if (key.empty() || positive != 1)
        return true;

    const std::string lowered = lowercase(key);
    if (lowered == "gold packs discount %")
        goToBuyGold();
    else if (lowered == "silver eggs discount %")
        goToBuySilverEggs();
    else if (lowered == "golden eggs discount %")
        goToBuyGoldenEggs();
    else if (lowered == "master chips discount %")
        goToBuyMasterChips();
    else if (lowered == "avatars discount %")
        goToBuyAvatars();
    else if (lowered == "pets discount %")
        goToBuyPets();
    else if (lowered == "vehicle discount %")
        goToBuyVehicle();
    return true;
}

// PORT: -[PremiumShop updateTrainerTimers]  @ 0x001cfac0
void PremiumShop::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[PremiumShop onEnter]  @ 0x001cfb20
void PremiumShop::onEnter()
{
    ax::Layer::onEnter();
    auto* gd = GameData::sharedData();
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    gd->setGameState(1);
    _bars->updateData();
    if (!_enteredOnce)
    {
        if (gd->shoppingTutorialStage() == 3)
        {
            _dialogManager = mm::create<DialogManager>();
            _dialogManager->setPosition(Vec2::ZERO);
            addChild(_dialogManager, 5000);
            showDialogForCurrentShoppingTutorialStage();
        }
        _enteredOnce = true;
    }
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[PremiumShop onExit]
void PremiumShop::onExit()
{
    ax::Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[PremiumShop goToBuyDiamonds]
void PremiumShop::goToBuyDiamonds()
{
    loadViewForButtonTagAtPage(0, 0);
}

// PORT: -[PremiumShop goToBuyGold]
void PremiumShop::goToBuyGold()
{
    GameData::sharedData()->setToBuyGold(true);
    loadViewForButtonTagAtPage(0, 3);
}

// PORT: -[PremiumShop goToBuySilverEggs]
void PremiumShop::goToBuySilverEggs()
{
    loadViewForButtonTagAtPage(1, 1);
}

// PORT: -[PremiumShop goToBuyGoldenEggs]
void PremiumShop::goToBuyGoldenEggs()
{
    loadViewForButtonTagAtPage(1, 0);
}

// PORT: -[PremiumShop goToBuyMasterChips]
void PremiumShop::goToBuyMasterChips()
{
    loadViewForButtonTagAtPage(2, 0);
}

// PORT: -[PremiumShop goToBuyAvatars]
void PremiumShop::goToBuyAvatars()
{
    loadViewForButtonTagAtPage(3, 0);
}

// PORT: -[PremiumShop goToBuyPets]
void PremiumShop::goToBuyPets()
{
    loadViewForButtonTagAtPage(4, 0);
}

// PORT: -[PremiumShop goToBuyVehicle]
void PremiumShop::goToBuyVehicle()
{
    loadViewForButtonTagAtPage(6, 0);
}

// PORT: -[PremiumShop loadBackground]  @ 0x001cfe0c
void PremiumShop::loadBackground()
{
    auto* background = Sprite::create("PremiumShopBG.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.2f);
}

// PORT: -[PremiumShop loadBackIcons]  @ 0x001cfecc
void PremiumShop::loadBackIcons()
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

// PORT: -[PremiumShop loadBars]  @ 0x001d00f8
void PremiumShop::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 100);
    _bars->setBottomText("Please select an item to display more information.");

    auto* title = Sprite::create("PremiumShopTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    addChild(title, 101);
}

// PORT: -[PremiumShop loadMenu]  @ 0x001d0268
void PremiumShop::loadMenu()
{
    auto* gd = GameData::sharedData();
    _menu    = Menu::create();
    if (_usingIPad)
        _menu->setPosition(Vec2(36.0f, 45.0f));
    else
        _menu->setPosition(Vec2(gd->iphone5() ? 45.0f : 13.0f, 0.0f));
    addChild(_menu, 2);

    // Two rows of buttons: four categories, then three. The tags are the category indexes of PremiumView.
    static const char* const names[] = {"PremiumShopButtonCredits", "PremiumShopButtonEggs", "PremiumShopButtonChips",
                                        "PremiumShopButtonAvatars", "PremiumShopButtonPets", "PremiumShopButtonOffers",
                                        "PremiumShopButtonOther"};
    int index                        = 0;
    for (int row = 0; row < 2; ++row)
    {
        const int columns = row == 0 ? 4 : 3;
        for (int column = 0; column < columns; ++column, ++index)
        {
            auto* item = MenuItemImage::create(nsformat("%@1.png", names[index]), nsformat("%@2.png", names[index]),
                                               [this](ax::Object* sender) { categoryPressed(sender); });
            item->setTag(index);
            item->setAnchorPoint(Vec2::ZERO);
            const Size size = item->getContentSize();
            const float x   = (_usingIPad ? 26.0f : 13.0f) +
                            static_cast<float>(column) * (size.width + (_usingIPad ? -6.0f : -3.0f)) +
                            (row >= 1 ? (_usingIPad ? 82.0f : 38.0f) : -22.0f);
            const float y = (_usingIPad ? 310.0f : 155.0f) +
                            static_cast<float>(-row) * (size.height + (_usingIPad ? 30.0f : 15.0f));
            item->setPosition(Vec2(x, y));
            _menu->addChild(item, 0);
            if (gd->shoppingTutorialStage() == 3)
                item->setEnabled(false);

            if (index != 5)
                continue;
            // The offers button carries a badge with the number of unseen news and offers.
            _newsIndicator = Sprite::create("EggsIndicator.png");
            item->addChild(_newsIndicator, 100);
            const int unseenNews   = gd->unseenNews();
            const int unseenOffers = gd->unseenOffers();
            _newsIndicatorLabel =
                Label::createWithBMFont("KarnivoreRegular17White.fnt", nsformat("%d", unseenOffers + unseenNews));
            _newsIndicator->addChild(_newsIndicatorLabel, 0);
            _newsIndicator->runAction(RepeatForever::create(
                Sequence::create(ScaleTo::create(0.55f, 1.08f), ScaleTo::create(0.55f, 1.0f), nullptr)));
            _newsIndicator->setPosition(Vec2(_usingIPad ? 30.0f : 15.0f, size.height - (_usingIPad ? 10.0f : 5.0f)));
            const Size badge = _newsIndicator->getContentSize();
            if (gd->ipad())
                _newsIndicatorLabel->setPosition(Vec2(badge.width * 0.5f - 1.0f, badge.height * 0.5f));
            else
                _newsIndicatorLabel->setPosition(Vec2(badge.width * 0.5f - 0.5f, badge.height * 0.5f));
            _newsIndicator->setVisible(unseenOffers + unseenNews > 0);
        }
    }
}

// PORT: -[PremiumShop loadViewForButtonTag:atPage:]  @ 0x001d0b14
void PremiumShop::loadViewForButtonTagAtPage(int tag0, int page1)
{
    _menu->setVisible(false);
    detach(_view);
    _view = mm::create<PremiumView>([&](PremiumView* o) { return o->initWithCategoryIndexAtPage(tag0, page1); });
    _view->setPosition(Vec2::ZERO);
    addChild(_view, 200);
}

// PORT: -[PremiumShop categoryPressed:]  @ 0x001d0bf4
void PremiumShop::categoryPressed(ax::Object* pressed0)
{
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() > 0 && gd->shoppingTutorialStage() != 5)
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (tag == 5)
    {
        if (gd->shoppingTutorialStage() < 1)
        {
            // The offers button opens the promotions screen (CPScene), which needs the online promotion service.
        }
        return;
    }
    loadViewForButtonTagAtPage(tag, 0);
    if (gd->shoppingTutorialStage() == 5)
    {
        killShoppingArrow();
        gd->setShoppingTutorialStage(6);
        showDialogForCurrentShoppingTutorialStage();
        _view->disable();
    }
}

// PORT: -[PremiumShop repositionScrollingTexture]  @ 0x001d0da4
void PremiumShop::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[PremiumShop barsCloseButtonPressed]  @ 0x001d0e80
void PremiumShop::barsCloseButtonPressed()
{
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() > 0)
    {
        if (gd->shoppingTutorialStage() != 0x10)
            return;
        if (_menu)
        {
            if (auto* item = dynamic_cast<ax::MenuItem*>(_menu->getChildByTag(2)))
                item->setEnabled(false);
        }
    }
    Audio::shared().playEffect("UI Back.wav");
    if (!_view)
    {
        // The original fades out over 0.6 s while popping; Axmol's popScene has no transition.
        Director::getInstance()->popScene();
        return;
    }
    _view->removeFromParentAndCleanup(true);
    _view = nullptr;
    _menu->setVisible(true);
}

// PORT: -[PremiumShop barsWantToBuyDiamonds]  @ 0x001d0ffc
void PremiumShop::barsWantToBuyDiamonds()
{
    if (GameData::sharedData()->shoppingTutorialStage() < 1)
    {
        Audio::shared().playEffect("UI Select Option.wav");
        goToBuyDiamonds();
    }
}

// PORT: -[PremiumShop barsWantToBuyGold]  @ 0x001d1080
void PremiumShop::barsWantToBuyGold()
{
    if (GameData::sharedData()->shoppingTutorialStage() < 1)
    {
        Audio::shared().playEffect("UI Select Option.wav");
        goToBuyGold();
    }
}

// PORT: -[PremiumShop getBars]
ShoppingBars* PremiumShop::getBars()
{
    return _bars;
}

// PORT: -[PremiumShop showDialogForCurrentShoppingTutorialStage]  @ 0x001d1114
void PremiumShop::showDialogForCurrentShoppingTutorialStage()
{
    _dialogManager->clearExistingDialogs();
    std::string text;
    switch (GameData::sharedData()->shoppingTutorialStage())
    {
    case 3:
        text = "There are many items available at the store, make sure you check them out later ok?";
        break;
    case 4:
        text = "Let's look for digital eggs.";
        break;
    case 5:
        text = "Go ahead and tap the eggs category.";
        break;
    case 6:
        text = "There are different kinds of eggs.";
        break;
    case 7:
        text = "There's the golden egg and the silver one.";
        break;
    case 8:
        text =
            "Both of them are used to spin the wheel, however, the golden egg will give you higher quality and rarer "
            "Micromon than the Silver Egg. These rare Micromon are normally harder to find and capture in the wild.";
        break;
    case 9:
        text = "Ok let's try with a Golden Egg first, you should have enough Diamonds to buy one.";
        break;
    case 0xd:
        text = "Excellent! Now you have a golden egg in your inventory. ";
        break;
    case 0xe:
        text =
            "Remember that you can access the store whenever you want and for better Micromon go always for the "
            "golden egg!";
        break;
    case 0xf:
        text = "Ok let's exit the store for now, you can check on the rest of the items later.";
        break;
    default:
        return;
    }
    _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(text, "Bottom", "", "Malk",
                                                                                           "Left");
}

// PORT: -[PremiumShop ccTouchesEnded:withEvent:]  @ 0x001d134c
void PremiumShop::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() > 0)
    {
        // A dialog that is still typing swallows the tap.
        if (_dialogManager->isActive() && _dialogManager->isDialogActive())
            return;
        switch (gd->shoppingTutorialStage())
        {
        case 3:
            gd->setShoppingTutorialStage(4);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 4:
        {
            gd->setShoppingTutorialStage(5);
            showDialogForCurrentShoppingTutorialStage();
            auto* eggs = dynamic_cast<ax::MenuItem*>(_menu->getChildByTag(1));
            eggs->setEnabled(true);
            const Vec2 base = _menu->getPosition() + eggs->getPosition();
            if (!_usingIPad && !gd->iphone5())
                showShoppingArrowAt(Vec2(base.x + 60.0f, base.y + 5.0f));
            else
                showShoppingArrowAt(Vec2(base.x + (_usingIPad ? 28.0f : 14.0f), base.y + (_usingIPad ? 10.0f : 5.0f)));
            break;
        }
        case 6:
            gd->setShoppingTutorialStage(7);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 7:
            gd->setShoppingTutorialStage(8);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 8:
            gd->setShoppingTutorialStage(9);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 9:
            killShoppingArrow();
            showShoppingArrowAt(_usingIPad ? Vec2(170.0f, 130.0f) : Vec2(110.0f, 48.0f));
            gd->setShoppingTutorialStage(0xb);
            _dialogManager->clearExistingDialogs();
            _view->enable();
            break;
        case 0xd:
            gd->setShoppingTutorialStage(0xe);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 0xe:
            gd->setShoppingTutorialStage(0xf);
            showDialogForCurrentShoppingTutorialStage();
            break;
        case 0xf:
            gd->setShoppingTutorialStage(0x10);
            _dialogManager->clearExistingDialogs();
            if (gd->iphone5())
                showShoppingArrowAt(Vec2(500.0f, 275.0f));
            else if (_usingIPad)
                showShoppingArrowAt(Vec2(895.0f, 670.0f));
            else
                showShoppingArrowAt(Vec2(458.0f, 275.0f));
            break;
        default:
            break;
        }
    }
    if (_message)
        closeMessageDialog();
}

// PORT: -[PremiumShop showShoppingArrowAt:]  @ 0x001d1898
void PremiumShop::showShoppingArrowAt(const ax::Vec2& at0)
{
    auto* gd = GameData::sharedData();
    float x  = at0.x;
    if (gd->iphone5())
        x += 44.0f;
    if (_usingIPad)
        x += gd->ipad() ? 88.0f : 44.0f;
    removeChildByTag(0x20bf, true);
    auto* arrow = Sprite::create("ApostoliMoreUpArrow.png");
    arrow->setTag(0x20bf);
    addChild(arrow, 10000);
    // The arrow bobs up and down.
    arrow->runAction(RepeatForever::create(Sequence::create(
        MoveBy::create(0.1f, Vec2(0.0f, _usingIPad ? -30.0f : -15.0f)),
        MoveBy::create(0.1f, Vec2(0.0f, _usingIPad ? 30.0f : 15.0f)), DelayTime::create(0.3f), nullptr)));
    arrow->setPosition(Vec2(x, at0.y));
}

// PORT: -[PremiumShop killShoppingArrow]  @ 0x001d1ac8
void PremiumShop::killShoppingArrow()
{
    removeChildByTag(0x20bf, true);
}

// PORT: -[PremiumShop loadMessageWithText:]  @ 0x001d1ae0
void PremiumShop::loadMessageWithText(const std::string& text0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _message = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _message->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    if (_usingIPad)
        _message->setScale(1.2f);
    addChild(_message, 1000);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    label->setScale(0.8f);
    const float k = _usingIPad ? 2.0f : 1.0f;
    label->setPosition(Vec2(282.0f * k, 170.0f * k));
    _message->addChild(label, 0);

    if (_view)
        _view->disable();
    _bars->disable();
    setChildrenEnabled(_menu, false);
}

// PORT: -[PremiumShop closeMessageDialog]  @ 0x001d1e64
void PremiumShop::closeMessageDialog()
{
    Audio::shared().playEffect("UI Back.wav");
    if (_message)
    {
        _message->removeFromParentAndCleanup(true);
        _message = nullptr;
    }
    if (_view)
        _view->enable();
    _bars->enable();
    setChildrenEnabled(_menu, true);
}

// PORT: -[PremiumShop getPromoData]
ax::ValueMap PremiumShop::getPromoData()
{
    return _promoOfferData;
}

// PORT: +[PremiumShop scene]  @ 0x001cef9c
ax::Scene* PremiumShop::scene()
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>();
    scene->addChild(shop);
    return scene;
}

// PORT: +[PremiumShop sceneForBuyingDiamonds]  @ 0x001cf034
ax::Scene* PremiumShop::sceneForBuyingDiamonds()
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>();
    scene->addChild(shop);
    shop->goToBuyDiamonds();
    return scene;
}

// PORT: +[PremiumShop sceneForBuyingGold]  @ 0x001cf0e0
ax::Scene* PremiumShop::sceneForBuyingGold()
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>();
    scene->addChild(shop);
    shop->goToBuyGold();
    return scene;
}

// PORT: +[PremiumShop sceneForBuyingSilverEggs]  @ 0x001cf18c
ax::Scene* PremiumShop::sceneForBuyingSilverEggs()
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>();
    scene->addChild(shop);
    shop->goToBuySilverEggs();
    return scene;
}

// PORT: +[PremiumShop sceneForBuyingGoldenEggs]  @ 0x001cf238
ax::Scene* PremiumShop::sceneForBuyingGoldenEggs()
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>();
    scene->addChild(shop);
    shop->goToBuyGoldenEggs();
    return scene;
}

// PORT: +[PremiumShop sceneWithPromoOffer:]  @ 0x001cf2e4
ax::Scene* PremiumShop::sceneWithPromoOffer(const ax::ValueMap& offer0)
{
    auto* gd = GameData::sharedData();
    gd->setPremiumShopPushed(true);
    gd->setToBuyGold(false);
    auto* scene = Scene::create();
    auto* shop  = mm::create<PremiumShop>([&](PremiumShop* o) { return o->initWithPromoOffer(offer0); });
    scene->addChild(shop);
    return scene;
}

}  // namespace mm
