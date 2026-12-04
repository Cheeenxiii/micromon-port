#include "game/Album.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Removes a dialog whose own code may still be running (its button asked the album to close it). The node
// stays alive until the end of the frame.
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

// The list stored under a key of the player's data (created when the save has none).
ax::ValueVector& listIn(ax::ValueMap& data, const char* key)
{
    Value& value = data[key];
    if (value.getType() != Value::Type::VECTOR)
        value = Value(ValueVector());
    return value.asValueVector();
}

void setAlphaFormat(int format)
{
    switch (format)
    {
    case 1:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
        break;
    case 7:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
        break;
    }
}
}  // namespace

// PORT: -[Album init]  @ 0x0003cba0
bool Album::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"album"]: Axmol has no disposal pools.
    _usingIPad            = GameData::sharedData()->ipad();
    _categoryIndex        = -1;
    _firstEnter           = false;
    _selectedMicromonName = "";
    _comments.clear();
    loadBackground();
    loadBackIcons();
    loadBars();
    loadCategories();
    loadMenu();
    loadComments();
    categoryButtonPressed(_categoryMenu->getChildren().at(0));
    return true;
}

// PORT: -[Album updateTrainerTimers]  @ 0x0003cd60
void Album::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[Album onEnter]  @ 0x0003cdc0
void Album::onEnter()
{
    ax::Layer::onEnter();
    // Back from the shop or another screen that was pushed above the album.
    if (_firstEnter)
    {
        _bars->enable();
        _menu->enable();
        GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
    }
    _firstEnter = true;
    GameData::sharedData()->setGameState(1);
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[Album onExit]  @ 0x0003cec4
void Album::onExit()
{
    ax::Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[Album loadBackground]  @ 0x0003cf10
void Album::loadBackground()
{
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.2f);
}

// PORT: -[Album loadBackIcons]  @ 0x0003cfd0
void Album::loadBackIcons()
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

// PORT: -[Album loadCategories]  @ 0x0003d1fc
void Album::loadCategories()
{
    const char* names[] = {"All", "Normal", "Water", "Fire", "Wind", "Mineral", "Special"};
    _categoryMenu       = Menu::create();
    int tag             = 0;
    for (const char* name : names)
    {
        auto* item = MenuItemImage::create(nsformat("Album_%@1.png", name), nsformat("Album_%@2.png", name),
                                           [this](ax::Object* sender) { categoryButtonPressed(sender); });
        _categoryMenu->addChild(item, 0);
        item->setTag(tag++);
    }
    _categoryMenu->alignItemsHorizontallyWithPadding(_usingIPad ? 10.0f : 5.0f);
    _categoryMenu->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 620.0f : 264.0f));
    addChild(_categoryMenu, 10);
}

// PORT: -[Album loadBars]  @ 0x0003d510
void Album::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 100);
    auto* header = Sprite::create("Album_Header.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));
    header->setPosition(Vec2(_usingIPad ? 20.0f : 10.0f, winSize().height - (_usingIPad ? 14.0f : 7.0f)));
    _bars->addChild(header, 0x3e9);
}

// PORT: -[Album loadMenu]  @ 0x0003d66c
void Album::loadMenu()
{
    _menu = mm::create<AlbumMenu>([&](AlbumMenu* o) { return o->initWithAlbum(this); });
    _menu->setPosition(Vec2(0.0f, _usingIPad ? 50.0f : 0.0f));
    addChild(_menu, 10);
}

// PORT: -[Album loadComments]  @ 0x0003d708
void Album::loadComments()
{
    // Two copies of the hint scroll across the top, one behind the other.
    const float scale = _usingIPad ? 2.0f : 1.0f;
    int x             = 5;
    for (int i = 0; i < 2; ++i)
    {
        auto* comment = Label::createWithBMFont(
            "KarnivoreBlack22.fnt",
            "Tap on a slot for details. Information will be unlocked as you discover more micromon!");
        comment->setAnchorPoint(Vec2::ZERO);
        comment->setPosition(Vec2(scale * static_cast<float>(x), scale * -3.0f));
        addChild(comment, 1000);
        _comments.pushBack(comment);
        x += 0x352;
    }
    schedule([this](float) { startUpdatingComments(); }, 2.5f, "startUpdatingComments");
}

// PORT: -[Album startUpdatingComments]  @ 0x0003d834
void Album::startUpdatingComments()
{
    unschedule("startUpdatingComments");
    schedule([this](float) { updateComments(); }, 0.01f, "updateComments");
}

// PORT: -[Album updateComments]  @ 0x0003d888
void Album::updateComments()
{
    const float scale = _usingIPad ? 2.0f : 1.0f;
    for (auto* comment : _comments)
    {
        const Vec2 position = comment->getPosition();
        comment->setPosition(
            Vec2(static_cast<float>(static_cast<double>(position.x) - (_usingIPad ? 2.2 : 1.1)), position.y));
        // Once a copy has left the screen it jumps behind the other one.
        if (comment->getPositionX() < scale * -750.0f)
            comment->setPosition(Vec2(scale * 950.0f, comment->getPositionY()));
    }
}

// PORT: -[Album disable]  @ 0x0003da98
void Album::disable()
{
    _bars->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
}

// PORT: -[Album enable]  @ 0x0003dafc
void Album::enable()
{
    _bars->enable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
}

// PORT: -[Album categoryButtonPressed:]  @ 0x0003db60
void Album::categoryButtonPressed(ax::Object* pressed0)
{
    auto* gd = GameData::sharedData();
    if (gd->hasPrompt())
        return;
    Audio::shared().playEffect("UI Select.wav");
    const int tag = static_cast<Node*>(pressed0)->getTag();
    if (_categoryIndex == tag)
        return;
    _categoryIndex           = tag;
    const ValueVector& order = asList(at(gd->mobimon(), "MICROMON_ORDER"));
    if (tag < 1)
    {
        _menu->loadWithMonsters(order);
        return;
    }
    const char* names[] = {"All", "Normal", "Water", "Fire", "Wind", "Mineral", "Special"};
    _menu->loadWithMonsters(gd->allMicromonWithElementFromList(names[tag], order));
}

// PORT: -[Album repositionScrollingTexture]  @ 0x0003dd74
void Album::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[Album showInfoForMicromon:]  @ 0x0003de50
void Album::showInfoForMicromon(const std::string& micromon0)
{
    if (_infoDialog)
        _infoDialog->removeFromParentAndCleanup(true);
    _infoDialog = mm::create<MLinkerDatabaseInfoDialog>(
        [&](MLinkerDatabaseInfoDialog* o) { return o->initWithMicromonName(micromon0); });
    _infoDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_infoDialog, 100);
    _menu->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    _bars->disable();
}

// PORT: -[Album closeInfoDialog]  @ 0x0003dff8
void Album::closeInfoDialog()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_infoDialog);
    _bars->enable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
    _menu->enable();
}

// PORT: -[Album barsWantToBuyDiamonds]  @ 0x0003e0cc
void Album::barsWantToBuyDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _bars->disable();
    _menu->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[Album barsWantToBuyGold]  @ 0x0003e1cc
void Album::barsWantToBuyGold()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _bars->disable();
    _menu->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[Album barsCloseButtonPressed]  @ 0x0003e2cc
void Album::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    _bars->disable();
    _menu->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    Director::getInstance()->popScene();
}

// PORT: -[Album tryToBuyMicromonNamed:withDiamondPrice:]  @ 0x0003e3a8
void Album::tryToBuyMicromonNamedWithDiamondPrice(const std::string& named0, int price1)
{
    _selectedMicromonName  = named0;
    _selectedMicromonPrice = price1;
    if (GameData::sharedData()->diamonds() < price1)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(
            nsformat("You need %d diamonds to purchase %@. Get more diamonds?", price1, named0),
            [this] { yesBuyMoreDiamonds(); }, [this] { noBuyMoreDiamonds(); });
    }
    else
    {
        Audio::shared().playEffect("UI Select Option.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(nsformat("Purchase a %@ for %d diamonds?", named0, price1),
                                                      [this] { yesBuySelectedMicromonWithDiamonds(); },
                                                      [this] { noBuySelectedMicromonWithDiamonds(); });
    }
}

// PORT: -[Album loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x0003e530
void Album::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                          std::function<void()> yes1,
                                                          std::function<void()> no2)
{
    _bars->disable();
    _menu->disable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    detach(_prompt);
    _prompt = mm::create<MicroWheelPrompt>([&](MicroWheelPrompt* o) {
        return o->initWithTextAndYesSelectorAndNoSelectorForTarget(text0, std::move(yes1), std::move(no2));
    });
    _prompt->setPosition(Vec2::ZERO);
    addChild(_prompt, 100);
}

// PORT: -[Album yesBuySelectedMicromonWithDiamonds]  @ 0x0003e674
void Album::yesBuySelectedMicromonWithDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_prompt);
    auto* gd = GameData::sharedData();
    gd->setDiamonds(gd->diamonds() - _selectedMicromonPrice);

    ValueVector& captured = listIn(gd->playerData(), "CapturedMicromon");
    if (!objc::containsObject(captured, Value(_selectedMicromonName)))
        captured.push_back(Value(_selectedMicromonName));
    _menu->purchasedMicromonNamed(_selectedMicromonName);

    // The new micromon goes to the party, or to the storage when the party is full. The hatch window shows the
    // entry kept there, so the entry is added first.
    const size_t partyCount = listIn(gd->playerData(), "PlayerMobimon").size();
    ValueMap data =
        gd->generateDataForMicromonWithLevelAndGrowthRate(_selectedMicromonName, gd->averagePartyLevel(), 10);
    ValueVector* destination;
    size_t index;
    if (partyCount < 6)
    {
        destination = &listIn(gd->playerData(), "PlayerMobimon");
        destination->push_back(Value(std::move(data)));
        index = destination->size() - 1;
    }
    else
    {
        destination         = &listIn(gd->playerData(), "Storage");
        const size_t stored = destination->size();
        if (stored < 1)
        {
            destination->push_back(Value(std::move(data)));
            index = 0;
        }
        else
        {
            destination->insert(destination->begin() + (stored - 1), Value(std::move(data)));
            index = stored - 1;
        }
    }
    ValueMap& entry = (*destination)[index].asValueMap();

    _hatch = mm::create<AlbumHatch>(
        [&](AlbumHatch* o) { return o->initWithMonsterDataAndSentToPartyAndAlbum(entry, partyCount < 6, this); });
    _hatch->setPosition(Vec2::ZERO);
    addChild(_hatch, 1000);

    gd->saveGame();
    gd->showNowSaving();
    Audio::shared().playEffect("Chiching SFX.wav");
}

// PORT: -[Album noBuySelectedMicromonWithDiamonds]  @ 0x0003ea00
void Album::noBuySelectedMicromonWithDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    _menu->enable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
}

// PORT: -[Album yesBuyMoreDiamonds]  @ 0x0003ead8
void Album::yesBuyMoreDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_prompt);
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[Album noBuyMoreDiamonds]  @ 0x0003eb8c
void Album::noBuyMoreDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    _menu->enable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
}

// PORT: -[Album closeHatch]  @ 0x0003ec64
void Album::closeHatch()
{
    unschedule("closeHatch");
    if (!_hatch)
        return;
    detach(_hatch);
    _bars->enable();
    _menu->enable();
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
}

// PORT: +[Album scene]  @ 0x0003cb50
ax::Scene* Album::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<Album>());
    return scene;
}

}  // namespace mm
