#include "game/MicroWheelSelection.h"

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

// PORT: -[MicroWheelSelection init]  @ 0x001c77f0
bool MicroWheelSelection::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"MicroWheelSelection"]: Axmol has no disposal pools.
    Audio::shared().playBackgroundMusic("NewMicroWheelBGM.mp3", true);
    GameData::sharedData()->setTempBGMBeingPlayed("NewMicroWheelBGM.mp3");
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadBackIcons();
    loadBars();
    loadCover();
    loadSlots();
    return true;
}

// PORT: -[MicroWheelSelection onEnter]  @ 0x001c794c
void MicroWheelSelection::onEnter()
{
    ax::Layer::onEnter();
    _bars->updateData();
    loadSlots();
}

// PORT: -[MicroWheelSelection loadBackground]  @ 0x001c79ac
void MicroWheelSelection::loadBackground()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.2f);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[MicroWheelSelection loadBackIcons]  @ 0x001c7afc
void MicroWheelSelection::loadBackIcons()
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

// PORT: -[MicroWheelSelection loadBars]  @ 0x001c7d28
void MicroWheelSelection::loadBars()
{
    _bars = mm::create<MicroWheelBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 100);
    _bars->setBottomText("Please select an egg! Remember that golden eggs have better odds!");
}

// PORT: -[MicroWheelSelection loadCover]  @ 0x001c7db4
void MicroWheelSelection::loadCover()
{
    auto* cover = Sprite::create("MicroWheelSelectionCover.png");
    cover->setAnchorPoint(Vec2::ZERO);
    cover->setPosition(Vec2(0.0f, _usingIPad ? 62.0f : -10.0f));
    addChild(cover, 3);
}

// PORT: -[MicroWheelSelection loadSlots]  @ 0x001c7e50
void MicroWheelSelection::loadSlots()
{
    // Called again when the screen is entered, so the previous slots and buy/use buttons go first.
    for (int i = 0; i < 5; ++i)
    {
        auto* old = getChildByTag(0x46);
        if (old == nullptr)
            break;
        removeChild(old, true);
    }
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    auto* silverSlot = MenuItemImage::create("MicroWheelSelectionSilverEgg1.png", "MicroWheelSelectionSilverEgg2.png",
                                             [this](ax::Object*) { silverSlotPressed(); });
    auto* goldSlot   = MenuItemImage::create("MicroWheelSelectionGoldenEgg1.png", "MicroWheelSelectionGoldenEgg2.png",
                                             [this](ax::Object*) { goldSlotPressed(); });
    if (gd->lowQualityMode())
        setAlphaFormat(7);

    const Size ws = winSize();
    if (!_usingIPad)
    {
        silverSlot->setPosition(Vec2(ws.width * 0.5f - 100.0f, 173.0f));
        goldSlot->setPosition(Vec2(ws.width * 0.5f + 100.0f, 173.0f));
    }
    else
    {
        silverSlot->setPosition(Vec2(ws.width * 0.5f - 200.0f, 450.0f));
        goldSlot->setPosition(Vec2(ws.width * 0.5f + 200.0f, 450.0f));
    }
    _slotsMenu = Menu::create(silverSlot, goldSlot, nullptr);
    _slotsMenu->setPosition(Vec2::ZERO);
    addChild(_slotsMenu, 4);

    const int silverEggs = gd->silverEggs();
    int goldenEggs       = gd->goldenEggs();
    _menu                = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 100);

    // Under each slot: a button to use an egg when the player has one, else to buy one with the price on it.
    const float scale = _usingIPad ? 2.0f : 1.0f;
    MenuItemImage* silverButton;
    std::string silverText;
    if (silverEggs < 1)
    {
        silverButton = MenuItemImage::create("MicroWheelBuyEgg1.png", "MicroWheelBuyEgg2.png",
                                             [this](ax::Object*) { getSilverEggsPressed(); });
        silverText   = nsformat("%d", gd->silverEggPrice());
    }
    else
    {
        silverButton = MenuItemImage::create("MicroWheelUseEgg1.png", "MicroWheelUseEgg2.png",
                                             [this](ax::Object*) { useSilverEggsPressed(); });
        silverText   = nsformat("%d", silverEggs);
    }
    auto* silverLabel = Label::createWithBMFont("Karnivore28White.fnt", silverText);
    silverLabel->setPosition(Vec2(118.0f * scale, 29.0f * scale));
    silverButton->addChild(silverLabel, 0);

    MenuItemImage* goldButton;
    if (goldenEggs < 1)
    {
        goldButton = MenuItemImage::create("MicroWheelBuyEgg1.png", "MicroWheelBuyEgg2.png",
                                           [this](ax::Object*) { getGoldenEggsPressed(); });
        goldenEggs = gd->goldenEggPrice();
    }
    else
    {
        goldButton = MenuItemImage::create("MicroWheelUseEgg1.png", "MicroWheelUseEgg2.png",
                                           [this](ax::Object*) { useGoldenEggsPressed(); });
    }
    auto* goldLabel = Label::createWithBMFont("Karnivore28White.fnt", nsformat("%d", goldenEggs));
    goldLabel->setPosition(Vec2(118.0f * scale, 29.0f * scale));
    goldButton->addChild(goldLabel, 0);

    const float buttonY = _usingIPad ? 230.0f : 73.0f;
    silverButton->setPosition(Vec2(silverSlot->getPosition().x, buttonY));
    goldButton->setPosition(Vec2(goldSlot->getPosition().x, buttonY));
    _menu->addChild(silverButton, 0);
    _menu->addChild(goldButton, 0);
    _slotsMenu->setTag(0x46);
    _menu->setTag(0x46);
}

// PORT: -[MicroWheelSelection loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001c862c
void MicroWheelSelection::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                                        std::function<void()> yes1,
                                                                        std::function<void()> no2)
{
    detach(_prompt);
    _prompt = mm::create<MicroWheelPrompt>([&](MicroWheelPrompt* o) {
        return o->initWithTextAndYesSelectorAndNoSelectorForTarget(text0, std::move(yes1), std::move(no2));
    });
    _prompt->setPosition(Vec2::ZERO);
    addChild(_prompt, 100);
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0x50);
}

// PORT: -[MicroWheelSelection goldSlotPressed]  @ 0x001c8730
void MicroWheelSelection::goldSlotPressed()
{
    if (GameData::sharedData()->goldenEggs() < 1)
        getGoldenEggsPressed();
    else
        useGoldenEggsPressed();
}

// PORT: -[MicroWheelSelection silverSlotPressed]  @ 0x001c8788
void MicroWheelSelection::silverSlotPressed()
{
    if (GameData::sharedData()->silverEggs() < 1)
        getSilverEggsPressed();
    else
        useSilverEggsPressed();
}

// PORT: -[MicroWheelSelection getSilverEggsPressed]  @ 0x001c87e0
void MicroWheelSelection::getSilverEggsPressed()
{
    _bars->disable();
    disableMenu();
    const int diamonds = GameData::sharedData()->diamonds();
    const int price    = GameData::sharedData()->silverEggPrice();
    if (diamonds < price)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector("Not enough diamonds to buy eggs. Get more diamonds?", [this] {
            getMoreDiamondsPromptYesPressed();
        }, [this] { getMoreDiamondsPromptNoPressed(); });
    }
    else
    {
        Audio::shared().playEffect("UI Select Option.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(nsformat("Purchase a silver egg for %d diamonds?", price),
                                                      [this] { buySilverEggsForDiamondsYesPressed(); },
                                                      [this] { buySilverEggsForDiamondsNoPressed(); });
    }
}

// PORT: -[MicroWheelSelection getGoldenEggsPressed]  @ 0x001c8940
void MicroWheelSelection::getGoldenEggsPressed()
{
    _bars->disable();
    disableMenu();
    const int diamonds = GameData::sharedData()->diamonds();
    const int price    = GameData::sharedData()->goldenEggPrice();
    if (diamonds < price)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector("Not enough diamonds to buy eggs. Get more diamonds?", [this] {
            getMoreDiamondsPromptYesPressed();
        }, [this] { getMoreDiamondsPromptNoPressed(); });
    }
    else
    {
        Audio::shared().playEffect("UI Select Option.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(nsformat("Purchase a golden egg for %d diamonds?", price),
                                                      [this] { buyGoldenEggsForDiamondsYesPressed(); },
                                                      [this] { buyGoldenEggsForDiamondsNoPressed(); });
    }
}

// PORT: -[MicroWheelSelection barsWantToBuyDiamonds]  @ 0x001c8aa0
void MicroWheelSelection::barsWantToBuyDiamonds()
{
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[MicroWheelSelection useSilverEggsPressed]  @ 0x001c8af8
void MicroWheelSelection::useSilverEggsPressed()
{
    Director::getInstance()->replaceScene(MicroWheel::sceneWithEggType(0));
}

// PORT: -[MicroWheelSelection useGoldenEggsPressed]  @ 0x001c8b50
void MicroWheelSelection::useGoldenEggsPressed()
{
    Director::getInstance()->replaceScene(MicroWheel::sceneWithEggType(1));
}

// PORT: -[MicroWheelSelection barsWantToBuySilverEgg]  @ 0x001c8ba8
void MicroWheelSelection::barsWantToBuySilverEgg()
{
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingSilverEggs());
}

// PORT: -[MicroWheelSelection barsWantToBuyGoldenEgg]  @ 0x001c8c00
void MicroWheelSelection::barsWantToBuyGoldenEgg()
{
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGoldenEggs());
}

// PORT: -[MicroWheelSelection barsCloseButtonPressed]  @ 0x001c8c58
void MicroWheelSelection::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    // The original leaves with a 0.6 second fade; Axmol's popScene has no transition.
    Director::getInstance()->popScene();
}

// PORT: -[MicroWheelSelection getMoreDiamondsPromptYesPressed]  @ 0x001c8cec
void MicroWheelSelection::getMoreDiamondsPromptYesPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_prompt);
    _bars->enable();
    enableMenu();
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheelSelection getMoreDiamondsPromptNoPressed]  @ 0x001c8df4
void MicroWheelSelection::getMoreDiamondsPromptNoPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    enableMenu();
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheelSelection buyGoldenEggsForDiamondsYesPressed]  @ 0x001c8eac
void MicroWheelSelection::buyGoldenEggsForDiamondsYesPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd           = GameData::sharedData();
    const int diamonds = gd->diamonds();
    const int price    = gd->goldenEggPrice();
    gd->setDiamonds(diamonds - price);
    Guardian::sharedGuardian()->addDiamonds(-price);
    gd->setGoldenEggs(gd->goldenEggs() + 1);
    _bars->updateData();
    // [CCDirector drawScene] omitted: it only forced a redraw before the scene was replaced.
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
    _bars->instant();
    Audio::shared().playEffect("Chiching SFX.wav");
    Director::getInstance()->replaceScene(MicroWheel::sceneWithEggType(1));
}

// PORT: -[MicroWheelSelection buyGoldenEggsForDiamondsNoPressed]  @ 0x001c90b8
void MicroWheelSelection::buyGoldenEggsForDiamondsNoPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    enableMenu();
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheelSelection buySilverEggsForDiamondsYesPressed]  @ 0x001c9170
void MicroWheelSelection::buySilverEggsForDiamondsYesPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd           = GameData::sharedData();
    const int diamonds = gd->diamonds();
    const int price    = gd->silverEggPrice();
    gd->setDiamonds(diamonds - price);
    Guardian::sharedGuardian()->addDiamonds(-price);
    gd->setSilverEggs(gd->silverEggs() + 1);
    _bars->updateData();
    // [CCDirector drawScene] omitted: it only forced a redraw before the scene was replaced.
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
    _bars->instant();
    Audio::shared().playEffect("Chiching SFX.wav");
    Director::getInstance()->replaceScene(MicroWheel::sceneWithEggType(0));
}

// PORT: -[MicroWheelSelection buySilverEggsForDiamondsNoPressed]  @ 0x001c937c
void MicroWheelSelection::buySilverEggsForDiamondsNoPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    enableMenu();
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheelSelection repositionScrollingTexture]  @ 0x001c9434
void MicroWheelSelection::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[MicroWheelSelection enableMenu]  @ 0x001c9510
void MicroWheelSelection::enableMenu()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(true);
    for (auto* child : _slotsMenu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(true);
}

// PORT: -[MicroWheelSelection disableMenu]  @ 0x001c968c
void MicroWheelSelection::disableMenu()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(false);
    for (auto* child : _slotsMenu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(false);
}

// PORT: +[MicroWheelSelection scene]  @ 0x001c77a0
ax::Scene* MicroWheelSelection::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<MicroWheelSelection>());
    return scene;
}

}  // namespace mm
