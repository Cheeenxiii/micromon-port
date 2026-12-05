#include "game/FastTravel.h"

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

// Removes the prompt from inside one of its own button callbacks: the node stays alive until the end of the frame.
void detach(MicroWheelPrompt*& node)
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

// PORT: -[FastTravel init]  @ 0x0011fc70
bool FastTravel::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"fasttravel"]: Axmol has no disposal pools.
    _usingIPad = GameData::sharedData()->ipad();
    _price     = 300;
    _lastIndex = 0;
    loadBackground();
    loadBackgroundIcons();
    loadBars();
    loadMenu();
    return true;
}

// PORT: -[FastTravel loadBackground]  @ 0x0011fd80
void FastTravel::loadBackground()
{
    _background = Sprite::create("PremiumShopBG.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (_usingIPad)
        _background->setScale(1.3f);
}

// PORT: -[FastTravel loadBackgroundIcons]  @ 0x0011fe4c
void FastTravel::loadBackgroundIcons()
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
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[FastTravel loadBars]  @ 0x00120044
void FastTravel::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);

    auto* header = Sprite::create("ManualHeader.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));
    header->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 14.0f : 7.0f)));
    addChild(header, 2000);
    _bars->setBottomText("Teleporting costs 300 coins. More locations are unlocked as you find them!");
}

// PORT: -[FastTravel loadMenu]  @ 0x001201dc
void FastTravel::loadMenu()
{
    int last = 0;
    _menu    = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 10);

    // One more destination opens up at each story step.
    auto* gd = GameData::sharedData();
    if (gd->boolForSwitch("TalkedWithMalkNavia"))
    {
        if (!gd->boolForSwitch("EnteredMagma"))
            last = 1;
        else if (!gd->boolForSwitch("GotBothTornadoes"))
            last = 2;
        else
            last = gd->boolForSwitch("AutoBotMineraliaAdvice") ? 4 : 3;
    }

    if (gd->lowQualityMode())
        setAlphaFormat(1);
    int tag = -1;
    do
    {
        auto* item = MenuItemImage::create(nsformat("tele_button%d_normal.png", tag + 2),
                                           nsformat("tele_button%d_pressed.png", tag + 2),
                                           [this](ax::Object* sender) { buttonPressed(sender); });
        ++tag;
        item->setTag(tag);
        _menu->addChild(item, 0);
        _menu->alignItemsVerticallyWithPadding(12.0f);
        const Size ws = winSize();
        _menu->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f - 10.0f));
    } while (tag < last);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[FastTravel buttonPressed:]  @ 0x00120520
void FastTravel::buttonPressed(ax::Object* pressed0)
{
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_menu, false);
    _lastIndex                        = static_cast<ax::Node*>(pressed0)->getTag();
    static const char* const names[5] = {"The research center", "Navia's town", "Magma's town", "Aera's town",
                                         "Mineralia's town"};
    if (gd->gold() < _price)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(
            nsformat("Not enough coins. You need %d. Would you like to get more coins?", _price),
            [this] { yesBuyCoins(); }, [this] { noBuyCoins(); });
    }
    else
    {
        Audio::shared().playEffect("UI Select Option.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(nsformat("Go to %s for %d coins?", names[_lastIndex], _price),
                                                      [this] { yesTravel(); }, [this] { noTravel(); });
    }
}

// PORT: -[FastTravel loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x00120728
void FastTravel::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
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

// PORT: -[FastTravel yesTravel]  @ 0x0012081c
void FastTravel::yesTravel()
{
    detach(_prompt);
    _bars->enable();
    auto* gd = GameData::sharedData();
    gd->setMenuToEnabledValue(_menu, true);
    Audio::shared().playEffect("UI Select Option.wav");
    gd->setGold(gd->gold() - _price);
    Guardian::sharedGuardian()->addGold(-_price);
    _bars->updateData();
    gd->setFastTraveling(true);
    gd->setFastTravelIndex(_lastIndex);
    Director::getInstance()->popScene();
}

// PORT: -[FastTravel noTravel]  @ 0x001209ec
void FastTravel::noTravel()
{
    detach(_prompt);
    _bars->enable();
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
    Audio::shared().playEffect("UI Back.wav");
}

// PORT: -[FastTravel yesBuyCoins]  @ 0x00120aac
void FastTravel::yesBuyCoins()
{
    detach(_prompt);
    _bars->enable();
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[FastTravel noBuyCoins]  @ 0x00120bbc
void FastTravel::noBuyCoins()
{
    detach(_prompt);
    _bars->enable();
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
    Audio::shared().playEffect("UI Back.wav");
}

// PORT: -[FastTravel repositionScrollingTexture]  @ 0x00120c7c
void FastTravel::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[FastTravel barsWantToBuyDiamonds]  @ 0x00120d58
void FastTravel::barsWantToBuyDiamonds()
{
    Audio::shared().playEffect("UI Open Menu.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[FastTravel barsWantToBuyGold]  @ 0x00120de4
void FastTravel::barsWantToBuyGold()
{
    Audio::shared().playEffect("UI Open Menu.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[FastTravel barsCloseButtonPressed]  @ 0x00120e70
void FastTravel::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Close Menu.wav");
    Director::getInstance()->popScene();
}

// PORT: +[FastTravel scene]  @ 0x0011fc20
ax::Scene* FastTravel::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<FastTravel>());
    return scene;
}

}  // namespace mm
