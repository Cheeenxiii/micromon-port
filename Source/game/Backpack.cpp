#include "game/Backpack.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Removes a dialog whose own code may still be running (it asked the backpack to close it). The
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

// PORT: -[Backpack init]  @ 0x0012c350
bool Backpack::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"backpack"]: Axmol has no disposal pools.
    auto* gd             = GameData::sharedData();
    _source              = gd->inventorySceneSource();
    _usingIPad           = gd->ipad();
    _lastCategoryName    = "";
    _categoryIndex       = -1;
    _pageIndex           = 0;
    _systemCategoryNames = ValueVector{Value("Chip"), Value("Loot"), Value("Consumable"), Value("Key")};
    loadBars();
    loadBackground();
    loadDescriptionBar();
    loadMenu();
    categoryButtonPressed(_itemsButton);
    loadBackButton();
    updateArrowButtonAvailability();
    return true;
}

// PORT: -[Backpack updateTrainerTimers]  @ 0x0012c590
void Backpack::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[Backpack onEnter]  @ 0x0012c5f0
void Backpack::onEnter()
{
    ax::Layer::onEnter();
    if (GameData::sharedData()->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    GameData::sharedData()->setGameState(1);
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[Backpack onExit]  @ 0x0012c6bc
void Backpack::onExit()
{
    ax::Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[Backpack loadBars]  @ 0x0012c708
void Backpack::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForMLinker(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 3);
}

// PORT: -[Backpack loadBackground]  @ 0x0012c798
void Backpack::loadBackground()
{
    const Size ws = winSize();

    // The frozen map behind the menu.
    auto* tex  = GameData::sharedData()->tempScreenshot();
    auto* shot = tex ? Sprite::createWithTexture(tex) : Sprite::create();
    shot->setAnchorPoint(Vec2::ZERO);
    shot->setPosition(Vec2::ZERO);
    addChild(shot, 0);

    auto* black = Sprite::create("BlackScreen.png");
    black->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(black, 1);
    black->setOpacity(0xb4);

    auto* panel = Sprite::create("BackpackButtonsPanel.png");
    panel->setAnchorPoint(Vec2(1.0f, 0.0f));
    panel->setPosition(Vec2(ws.width, _usingIPad ? 48.0f : 24.0f));
    addChild(panel, 2);

    auto* title = Sprite::create("BackpackTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, ws.height - (_usingIPad ? 8.0f : 4.0f)));
    addChild(title, 4);
}

// PORT: -[Backpack loadDescriptionBar]  @ 0x0012ca6c
void Backpack::loadDescriptionBar()
{
    _descriptionBar = mm::create<BackpackItemDescription>();
    _descriptionBar->setPosition(Vec2::ZERO);
    addChild(_descriptionBar, 100);
}

// PORT: -[Backpack loadMenu]  @ 0x0012cadc
void Backpack::loadMenu()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    auto pressed = [this](ax::Object* sender) { categoryButtonPressed(sender); };
    _chipsButton = MenuItemImage::create("BackpackChipsButton100.png", "BackpackChipsButton50.png", pressed);
    _itemsButton = MenuItemImage::create("BackpackItemsButton100.png", "BackpackItemsButton50.png", pressed);
    _otherButton = MenuItemImage::create("BackpackOtherButton100.png", "BackpackOtherButton50.png", pressed);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _chipsButton->setTag(0);
    _itemsButton->setTag(2);
    _otherButton->setTag(3);
    _otherButton->setAnchorPoint(Vec2(1.0f, 0.5f));
    _itemsButton->setAnchorPoint(Vec2(1.0f, 0.5f));
    _chipsButton->setAnchorPoint(Vec2(1.0f, 0.5f));
    // There is no loot button: its slot (tag 1) is never created.
    _menu = Menu::create(_itemsButton, _chipsButton, _otherButton, nullptr);
    _menu->alignItemsVerticallyWithPadding(_usingIPad ? 24.0f : 12.0f);
    _menu->setPosition(Vec2(winSize().width, _usingIPad ? 340.0f : 170.0f));
    addChild(_menu, 1000);
}

// PORT: -[Backpack loadBackButton]  @ 0x0012cdb0
void Backpack::loadBackButton()
{
    _backButton =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { backButtonPressed(); });
    _backButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _backButton->setPosition(Vec2(winSize().width, 0.0f));
    auto* menu = Menu::create(_backButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 9999);
}

// PORT: -[Backpack loadItemPagesForCategory:]  @ 0x0012cedc
void Backpack::loadItemPagesForCategory(const std::string& category0)
{
    // Opened from the party screen, only the consumables can be browsed.
    if (_source == "party" && category0 != "Consumable")
        return;

    _lastCategoryName = category0;
    _pageIndex        = 0;
    for (ItemPage* page : _itemPages)
        page->removeFromParentAndCleanup(true);
    _itemPages.clear();

    const Size ws                  = winSize();
    const ValueVector distribution = itemPageDistributionForCategory(category0);
    int index                      = 0;
    for (const Value& pageItems : distribution)
    {
        auto* page = mm::create<ItemPage>([&](ItemPage* o) { return o->initWithItems(asList(pageItems)); });
        float x;
        if (GameData::sharedData()->iphone5())
            x = index * ws.width + 235.0f;
        else
            x = index * ws.width + (_usingIPad ? 400.0f : 185.0f);
        page->setPosition(Vec2(x, ws.height * 0.5f - (_usingIPad ? 10.0f : 5.0f)));
        addChild(page, 1);
        _itemPages.pushBack(page);
        ++index;
    }
    updateArrowButtonAvailability();
    _descriptionBar->setDescriptionForItem(_itemPages.at(0)->getFirstItemName());
    loadPageIndicator();
}

// PORT: -[Backpack loadPageIndicator]  @ 0x0012d3d4
void Backpack::loadPageIndicator()
{
    if (_pageIndicator)
    {
        _pageIndicator->removeFromParentAndCleanup(true);
        _pageIndicator = nullptr;
    }
    const int slots = static_cast<int>(_itemPages.size());
    _pageIndicator  = mm::create<ItemDexViewerPageIndicator>(
        [&](ItemDexViewerPageIndicator* o) { return o->initWithNumberOfSlots(slots); });
    if (GameData::sharedData()->iphone5())
        _pageIndicator->setPosition(Vec2(-38.0f, -6.0f));
    else if (_usingIPad)
        _pageIndicator->setPosition(Vec2(-25.0f, 15.0f));
    else
        _pageIndicator->setPosition(Vec2(-25.0f, -6.0f));
    addChild(_pageIndicator, 0x32);
    _pageIndicator->setAllSlotsToBlack();
    _pageIndicator->setSlotWhiteAtIndex(0);
}

// PORT: -[Backpack loadItemDialogForItem:]  @ 0x0012d528
void Backpack::loadItemDialogForItem(const std::string& item0)
{
    loadBlackScreen();
    detach(_itemDialog);
    modifyMenuWithEnabledValue(_menu, false);
    _backButton->setEnabled(false);
    ItemPage* current = _itemPages.at(_pageIndex);
    static_cast<ax::MenuItem*>(current->getRightArrow())->setEnabled(false);
    static_cast<ax::MenuItem*>(current->getLeftArrow())->setEnabled(false);
    _itemDialog = mm::create<BackpackItemDialog>([&](BackpackItemDialog* o) { return o->initWithItem(item0); });
    _itemDialog->setPosition(Vec2::ZERO);
    addChild(_itemDialog, 999999);
    for (ItemPage* page : _itemPages)
        page->setMenuActive(false);
}

// PORT: -[Backpack categoryButtonPressed:]  @ 0x0012d768
void Backpack::categoryButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (_categoryIndex == tag)
        return;
    _categoryIndex = tag;

    // The chosen category's button is drawn at full strength, the others dimmed. The loot button
    // (tag 1) does not exist in this menu.
    struct Entry
    {
        ax::MenuItemImage* button;
        const char* name;
    };
    const Entry buttons[] = {{_chipsButton, "BackpackChipsButton"},
                             {_lootButton, "BackpackLootButton"},
                             {_itemsButton, "BackpackItemsButton"},
                             {_otherButton, "BackpackOtherButton"}};
    if (tag < 0 || tag > 3)
        return;
    for (int i = 0; i < 4; ++i)
    {
        if (!buttons[i].button)
            continue;
        const bool chosen = i == tag;
        buttons[i].button->setNormalImage(Sprite::create(nsformat("%@%@.png", buttons[i].name, chosen ? "100" : "50")));
        buttons[i].button->setSelectedImage(
            Sprite::create(nsformat("%@%@.png", buttons[i].name, chosen ? "50" : "15")));
    }
    loadItemPagesForCategory(_systemCategoryNames[tag].asString());
}

// PORT: -[Backpack cancelItemDialog]  @ 0x0012dd10
void Backpack::cancelItemDialog()
{
    detach(_itemDialog);
    if (_blackScreen)
    {
        _blackScreen->removeFromParentAndCleanup(true);
        _blackScreen = nullptr;
    }
    for (ItemPage* page : _itemPages)
        page->setMenuActive(true);
    modifyMenuWithEnabledValue(_menu, true);
    _backButton->setEnabled(true);
    updateArrowButtonAvailability();
}

// PORT: -[Backpack loadBlackScreen]  @ 0x0012de78
void Backpack::loadBlackScreen()
{
    if (_blackScreen)
    {
        _blackScreen->removeFromParentAndCleanup(true);
        _blackScreen = nullptr;
    }
    _blackScreen = Sprite::create("BlackScreen.png");
    _blackScreen->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    _blackScreen->setOpacity(0xbe);
    addChild(_blackScreen, 99999);
}

// PORT: -[Backpack movePages:]  @ 0x0012dfb4
void Backpack::movePages(const ax::Vec2& pages0)
{
    for (ItemPage* page : _itemPages)
    {
        page->setMenuActive(false);
        page->runAction(MoveBy::create(0.3f, pages0));
    }
    schedule([this](float) { finishedMovingPages(); }, 0.3f, "finishedMovingPages");
}

// PORT: -[Backpack arrowButtonPressed:]  @ 0x0012e0ec
void Backpack::arrowButtonPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (tag == 1)
    {
        _pageIndex -= 1;
        movePages(Vec2(winSize().width, 0.0f));
    }
    else if (tag == 2)
    {
        _pageIndex += 1;
        movePages(Vec2(-winSize().width, 0.0f));
    }
    _pageIndicator->setAllSlotsToBlack();
    _pageIndicator->setSlotWhiteAtIndex(_pageIndex);
}

// PORT: -[Backpack updateArrowButtonAvailability]  @ 0x0012e21c
void Backpack::updateArrowButtonAvailability()
{
    ItemPage* page = _itemPages.at(_pageIndex);
    auto* left     = static_cast<ax::MenuItem*>(page->getLeftArrow());
    auto* right    = static_cast<ax::MenuItem*>(page->getRightArrow());
    // The original compares the page index with count - 1 as unsigned numbers.
    const bool hasNextPage = static_cast<uint32_t>(_pageIndex) < static_cast<uint32_t>(_itemPages.size() - 1);
    left->setOpacity(_pageIndex > 0 ? 0xff : 0x46);
    left->setEnabled(_pageIndex > 0);
    right->setOpacity(hasNextPage ? 0xff : 0x46);
    right->setEnabled(hasNextPage);
}

// PORT: -[Backpack finishedMovingPages]  @ 0x0012e350
void Backpack::finishedMovingPages()
{
    unschedule("finishedMovingPages");
    updateArrowButtonAvailability();
    for (ItemPage* page : _itemPages)
        page->setMenuActive(true);
    const std::string name = _itemPages.at(_pageIndex)->getCurrentItemName();
    if (!name.empty())
        _descriptionBar->setDescriptionForItem(name);
}

// PORT: -[Backpack itemConfirmed:]  @ 0x0012e4a0
void Backpack::itemConfirmed(const std::string& confirmed0)
{
    loadItemDialogForItem(confirmed0);
}

// PORT: -[Backpack itemSelected:]  @ 0x0012e4e0
void Backpack::itemSelected(const std::string& selected0)
{
    _descriptionBar->setDescriptionForItem(selected0);
}

// PORT: -[Backpack refreshCategoryPages]  @ 0x0012e52c
void Backpack::refreshCategoryPages()
{
    loadItemPagesForCategory(_lastCategoryName);
}

// PORT: -[Backpack itemsForCategory:]  @ 0x0012e54c
ax::ValueVector Backpack::itemsForCategory(const std::string& category0)
{
    // The names of the items in the category that the player owns. The order is the item table's.
    ValueVector names;
    for (const auto& [name, entry] : GameData::sharedData()->itemsData())
    {
        const ValueMap& info = asMap(entry);
        if (objc::intValue(at(info, "Amount")) > 0 && at(info, "Category").asString() == category0)
            names.push_back(Value(name));
    }
    return names;
}

// PORT: -[Backpack itemPageDistributionForCategory:]  @ 0x0012e6ec
ax::ValueVector Backpack::itemPageDistributionForCategory(const std::string& category0)
{
    // Pages of twelve items; there is always at least one (empty) page.
    ValueVector pages;
    pages.push_back(Value(ValueVector()));
    for (const Value& name : itemsForCategory(category0))
    {
        if (pages.back().asValueVector().size() > 11)
            pages.push_back(Value(ValueVector()));
        pages.back().asValueVector().push_back(name);
    }
    return pages;
}

// PORT: -[Backpack backButtonPressed]  @ 0x0012e864
void Backpack::backButtonPressed()
{
    if (_source == "map")
    {
        Audio::shared().playEffect("UI Back.wav");
        Director::getInstance()->popScene();
    }
    else if (_source == "party")
    {
        // The original empties its page list here (and nothing else).
        _itemPages.clear();
    }
}

// PORT: -[Backpack disableMenu]  @ 0x0012e934
void Backpack::disableMenu()
{
    for (auto* button : {_otherButton, _itemsButton, _lootButton, _chipsButton})
    {
        if (button)
            button->setEnabled(false);
    }
}

// PORT: -[Backpack enableMenu]  @ 0x0012e9b0
void Backpack::enableMenu()
{
    for (auto* button : {_otherButton, _itemsButton, _lootButton, _chipsButton})
    {
        if (button)
            button->setEnabled(true);
    }
}

// PORT: -[Backpack itemWasUsed]  @ 0x0012ea2c
void Backpack::itemWasUsed()
{
    detach(_itemDialog);
    modifyMenuWithEnabledValue(_menu, true);
    _backButton->setEnabled(true);
    if (_blackScreen)
    {
        _blackScreen->removeFromParentAndCleanup(true);
        _blackScreen = nullptr;
    }
    loadItemPagesForCategory(_systemCategoryNames[_categoryIndex].asString());
}

// PORT: -[Backpack modifyMenu:withEnabledValue:]  @ 0x0012eb04
void Backpack::modifyMenuWithEnabledValue(ax::Node* menu0, bool value1)
{
    for (auto* child : menu0->getChildren())
    {
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(value1);
    }
}

// PORT: -[Backpack mlinkerPartyCancel]  @ 0x0012eba4
void Backpack::mlinkerPartyCancel()
{
    detach(_itemDialog);
    modifyMenuWithEnabledValue(_menu, true);
    _backButton->setEnabled(true);
    if (_blackScreen)
    {
        _blackScreen->removeFromParentAndCleanup(true);
        _blackScreen = nullptr;
    }
    loadItemPagesForCategory(_systemCategoryNames[_categoryIndex].asString());
}

// PORT: +[Backpack scene]  @ 0x0012c300
ax::Scene* Backpack::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<Backpack>());
    return scene;
}

}  // namespace mm
