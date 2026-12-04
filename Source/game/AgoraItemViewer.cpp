#include "game/AgoraItemViewer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 6)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// Removes a node whose own callback may still be running (a button of the dialog asked the viewer to close it).
// The node stays alive until the end of the frame.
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

const char* const kCategories[] = {"Items", "Chips", "Other", "Loot"};
}  // namespace

// PORT: -[AgoraItemViewer initWithMode:]  @ 0x0014a438
bool AgoraItemViewer::initWithMode(const std::string& mode0)
{
    if (!ax::Layer::init())
        return false;
    _itemsToDisplay.clear();
    _mode                        = mode0;
    _numberOfItemsBeingDisplayed = 0;
    _scrollbarIndex              = 0;
    _categoryIndex               = 0;
    _slotIndex                   = 0;
    _totalNumberOfItems          = 0;
    _usingIPad                   = GameData::sharedData()->ipad();
    loadCategoryMenu();
    loadSlots();
    loadSlotCursorAtIndex(0);
    loadScroller();
    return true;
}

// PORT: -[AgoraItemViewer onEnter]  @ 0x0014a57c
void AgoraItemViewer::onEnter()
{
    ax::Layer::onEnter();
    if (_numberOfItemsBeingDisplayed > 0)
    {
        if (auto* agora = dynamic_cast<Agora*>(getParent()))
            agora->loadDescriptionLabelWithText(at(currentItemData(), "Description").asString());
    }
}

// PORT: -[AgoraItemViewer loadCategoryMenu]  @ 0x0014a610
void AgoraItemViewer::loadCategoryMenu()
{
    detach(_categoryMenu);
    _categoryMenu = Menu::create();
    addChild(_categoryMenu, 100);

    const float k = _usingIPad ? 2.0f : 1.0f;
    if (lowercase(_mode) == "buy")
    {
        _categoryIndex = 0;
        _categoryMenu->addChild(categoryTabWithNameAndTag(kCategories[0], 0));
        _categoryMenu->addChild(categoryTabWithNameAndTag(kCategories[1], 1));
        _categoryMenu->addChild(categoryTabWithNameAndTag(kCategories[2], 2));
        _categoryMenu->setPosition(Vec2(winSize().width * 0.5f - 45.0f * k, 259.0f * k));
        categoryButtonPressed(_categoryMenu->getChildByTag(0));
    }
    else
    {
        // Selling only offers the loot.
        _categoryIndex = 3;
        _categoryMenu->addChild(categoryTabWithNameAndTag(kCategories[3], 3));
        _categoryMenu->setPosition(Vec2(157.0f * k, 260.0f * k));
        auto* title = Sprite::create("AgoraItemViewInventoryTitle.png");
        title->setAnchorPoint(Vec2::ZERO);
        title->setPosition(Vec2(95.0f * k, 263.0f * k));
        addChild(title, 100);
    }
    _categoryMenu->setAnchorPoint(Vec2::ZERO);
    _categoryMenu->alignItemsHorizontallyWithPadding(3.0f);
    // The tabs are never shown: the title sprite or the main menu's Buy/Sell buttons stand in for them.
    _categoryMenu->setVisible(false);
}

// PORT: -[AgoraItemViewer loadSlots]  @ 0x0014aa30
void AgoraItemViewer::loadSlots()
{
    detach(_slotCursor);
    auto* gd = GameData::sharedData();

    // The names of the items on offer: the shop's list when buying, the player's stock of the category when selling.
    std::vector<std::string> names;
    if (lowercase(_mode) != "buy")
    {
        for (const auto& [name, entry] : gd->itemsData())
        {
            const ValueMap& info = asMap(entry);
            if (objc::intValue(at(info, "Amount")) > 0 &&
                at(info, "Category").asString() == kCategories[_categoryIndex])
                names.push_back(name);
        }
    }
    else
    {
        // The chips are always listed first, whatever the category.
        const ValueMap& shop = asMap(at(gd->shopsData(), "Default"));
        for (auto& s : split(at(shop, "Chips").asString(), ","))
            names.push_back(s);
        for (auto& s : split(at(shop, kCategories[_categoryIndex]).asString(), ","))
            names.push_back(s);
    }
    _totalNumberOfItems = static_cast<int>(names.size());

    // One screen shows fifteen items (three rows of five); the scroller moves the window by rows.
    _itemsToDisplay.clear();
    for (size_t i = 0; i < names.size(); ++i)
    {
        if (static_cast<int>(i) >= _scrollbarIndex * 5 && _itemsToDisplay.size() < 15 && !names[i].empty())
            _itemsToDisplay.push_back(names[i]);
    }
    _numberOfItemsBeingDisplayed = static_cast<int>(_itemsToDisplay.size());

    if (_slotsBox)
    {
        detach(_slotsMenu);
        detach(_slotsBox);
    }
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    _slotsBox = Sprite::create("AgoraItemViewBG.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    if (!_usingIPad)
        _slotsBox->setPosition(Vec2(gd->iphone5() ? 240.0f : 215.0f, 155.0f));
    else
        _slotsBox->setPosition(Vec2(455.0f, 380.0f));
    addChild(_slotsBox, 1000);

    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _slotsMenu    = Menu::create();
    const float k = _usingIPad ? 2.0f : 1.0f;
    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 5; ++column)
        {
            auto* slot    = MenuItemImage::create("AgoraItemViewSlot1Bottom.png", "AgoraItemViewSlot1Bottom.png",
                                                  [this](ax::Object* sender) { slotPressed(sender); });
            const int tag = column + row * 5;
            slot->setTag(tag);
            const Size slotSize = slot->getContentSize();
            slot->setPosition(Vec2(55.0f * k + static_cast<float>(column) * (slotSize.width + 7.0f * k),
                                   (_slotsBox->getContentSize().height - 41.0f * k) -
                                       static_cast<float>(row) * (slotSize.height + 3.0f * k)));
            _slotsMenu->addChild(slot, 0);
            if (tag < static_cast<int>(_itemsToDisplay.size()))
                attachInfoToSlotFromItem(slot, _itemsToDisplay[tag]);
            else
                slot->setVisible(false);

            // The slot's lid; the selected slot swaps its texture.
            auto* top = Sprite::create("AgoraItemViewSlot1Top.png");
            top->setPosition(Vec2(slotSize.width * 0.5f + 2.0f * k, slotSize.height * 0.5f - 2.0f * k));
            slot->addChild(top, 1000);
            top->setTag(1000);
        }
    }
    _slotsMenu->setPosition(Vec2::ZERO);
    _slotsBox->addChild(_slotsMenu, 0);
    if (gd->lowQualityMode())
        setAlphaFormat(7);

    if (_numberOfItemsBeingDisplayed <= 0)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", "More items coming soon.");
        label->setPosition(Vec2(_slotsBox->getContentSize().width * 0.5f, _slotsBox->getContentSize().height * 0.5f));
        _slotsBox->addChild(label, 100);
    }
}

// PORT: -[AgoraItemViewer loadSlotCursorAtIndex:]  @ 0x0014b538
void AgoraItemViewer::loadSlotCursorAtIndex(int index0)
{
    detach(_slotCursor);
    _slotIndex = index0;
    auto* slot = static_cast<MenuItemImage*>(_slotsMenu->getChildByTag(index0));

    _slotCursor = Sprite::create("AgoraItemViewCursor.png");
    _slotCursor->setPosition(Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f));
    slot->addChild(_slotCursor, 1000);
    // The frame cursor is never shown: the lit slot and the pointing hand mark the selection.
    if (_numberOfItemsBeingDisplayed < 1)
        _slotCursor->setVisible(false);
    _slotCursor->setVisible(false);

    if (_numberOfItemsBeingDisplayed > 0)
    {
        auto* gd = GameData::sharedData();
        if (gd->lowQualityMode())
            setAlphaFormat(1);
        // Every slot goes back to its dark look, then the selected one lights up.
        for (auto* child : _slotsMenu->getChildren())
        {
            auto* other = static_cast<MenuItemImage*>(child);
            other->setNormalImage(Sprite::create("AgoraItemViewSlot1Bottom.png"));
            if (auto* top = static_cast<Sprite*>(other->getChildByTag(1000)))
                top->setTexture(Sprite::create("AgoraItemViewSlot1Top.png")->getTexture());
            other->removeChildByTag(0x4d2, true);
        }
        slot->setNormalImage(Sprite::create("AgoraItemViewSlot2Bottom.png"));
        if (auto* top = static_cast<Sprite*>(slot->getChildByTag(1000)))
            top->setTexture(Sprite::create("AgoraItemViewSlot2Top.png")->getTexture());
        if (auto* agora = dynamic_cast<Agora*>(getParent()))
            agora->loadDescriptionLabelWithText(at(currentItemData(), "Description").asString());
        if (gd->lowQualityMode())
            setAlphaFormat(7);

        const float k = _usingIPad ? 2.0f : 1.0f;
        auto* hand    = Sprite::create("HandCursor.png");
        hand->setAnchorPoint(Vec2(1.0f, 0.0f));
        hand->setTag(0x4d2);
        slot->addChild(hand, 1000);
        hand->setPosition(Vec2(10.0f * k, slot->getContentSize().height * 0.5f - 14.0f * k));
        // The hand nudges sideways to point at the selected slot.
        hand->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.4f, Vec2(7.0f * k, 0.0f)),
                                                               MoveBy::create(0.4f, Vec2(-7.0f * k, 0.0f)), nullptr)));
    }
}

// PORT: -[AgoraItemViewer loadScroller]  @ 0x0014bae8
void AgoraItemViewer::loadScroller()
{
    detach(_scroller);
    _scroller = mm::create<PROVerticalScroller>();
    _scroller->loadGraphicsWithBarAndButtonAndCursor("General_ScrollerBG.png", "General_ScrollerArrowUp",
                                                     "General_ScrollerCursor.png");
    _scroller->loadDataWithHeightAndElementsAndIndex(_usingIPad ? 216.0f : 108.0f, numberOfScrollerSteps(), 0);
    addChild(_scroller, 10);
    if (!_usingIPad)
        _scroller->setPosition(Vec2(GameData::sharedData()->iphone5() ? 510.0f : 450.0f, 160.0f));
    else
        _scroller->setPosition(Vec2(950.0f, winSize().height * 0.5f));
}

// PORT: -[AgoraItemViewer loadBuyDialog]  @ 0x0014bc9c
void AgoraItemViewer::loadBuyDialog()
{
    if (auto* agora = dynamic_cast<Agora*>(getParent()))
        agora->getBars()->disable();
    detach(_buySellDialog);
    const ValueMap data = currentItemData();
    const int gold      = GameData::sharedData()->gold();
    _buySellDialog      = mm::create<AgoraBuySellDialog>(
        [&](AgoraBuySellDialog* o) { return o->initWithDataAndCurrencyAndMode(data, gold, "Buy"); });
    _buySellDialog->setPosition(Vec2::ZERO);
    addChild(_buySellDialog, 10000);
}

// PORT: -[AgoraItemViewer loadSellDialog]  @ 0x0014bddc
void AgoraItemViewer::loadSellDialog()
{
    detach(_buySellDialog);
    const ValueMap data = currentItemData();
    const int gold      = GameData::sharedData()->gold();
    _buySellDialog      = mm::create<AgoraBuySellDialog>(
        [&](AgoraBuySellDialog* o) { return o->initWithDataAndCurrencyAndMode(data, gold, "Sell"); });
    _buySellDialog->setPosition(Vec2::ZERO);
    addChild(_buySellDialog, 10000);
}

// PORT: -[AgoraItemViewer categoryTabWithName:andTag:]  @ 0x0014beec
ax::MenuItemImage* AgoraItemViewer::categoryTabWithNameAndTag(const std::string& name0, int tag1)
{
    auto* tab =
        MenuItemImage::create(nsformat("AgoraItemViewer%@1.png", name0), nsformat("AgoraItemViewer%@2.png", name0),
                              [this](ax::Object* sender) { categoryButtonPressed(sender); });
    tab->setPosition(Vec2::ZERO);
    tab->setTag(tag1);
    tab->setAnchorPoint(Vec2(0.5f, 0.0f));
    return tab;
}

// PORT: -[AgoraItemViewer categoryButtonPressed:]  @ 0x0014bfd4
void AgoraItemViewer::categoryButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag   = static_cast<ax::Node*>(pressed0)->getTag();
    _categoryIndex  = tag;
    _scrollbarIndex = 0;
    loadSlots();
    loadSlotCursorAtIndex(0);
    loadScroller();
    for (auto* child : _categoryMenu->getChildren())
    {
        auto* tab = static_cast<MenuItemImage*>(child);
        setItemImagesOpacity(tab, 100);
        if (tab->getTag() == tag)
            setItemImagesOpacity(tab, 0xff);
    }
}

// PORT: -[AgoraItemViewer slotPressed:]  @ 0x0014c164
void AgoraItemViewer::slotPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (_numberOfItemsBeingDisplayed <= tag)
        return;
    // The first press selects the slot, a second press on the same slot opens the dialog.
    if (tag != _slotIndex)
    {
        Audio::shared().playEffect("UI Cursor.wav");
        _slotIndex = tag;
        loadSlotCursorAtIndex(tag);
        return;
    }
    modifyMenuWithEnabledValue(_slotsMenu, false);
    modifyMenuWithEnabledValue(_scroller->menu(), false);
    if (lowercase(_mode) == "buy")
    {
        const int price = objc::intValue(at(currentItemData(), "Price"));
        if (GameData::sharedData()->gold() < price)
        {
            Audio::shared().playEffect("UI Error.wav");
            if (auto* agora = dynamic_cast<Agora*>(getParent()))
                agora->loadPromptWithTextAndYesSelectorAndNoSelector(
                    "Not enough gold. Would you like to buy more gold?", [agora] { agora->yesBuyMoreGold(); },
                    [agora] { agora->noBuyMoreGold(); });
            return;
        }
        Audio::shared().playEffect("UI Select.wav");
        loadBuyDialog();
    }
    else
    {
        Audio::shared().playEffect("UI Select.wav");
        loadSellDialog();
    }
}

// PORT: -[AgoraItemViewer attachInfoToSlot:fromItem:]  @ 0x0014c3e4
void AgoraItemViewer::attachInfoToSlotFromItem(ax::MenuItem* slot0, const std::string& item1)
{
    const float k        = _usingIPad ? 2.0f : 1.0f;
    const Size slotSize  = slot0->getContentSize();
    const ValueMap& info = asMap(at(GameData::sharedData()->itemsData(), item1));

    auto* nameLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", item1);
    nameLabel->setPosition(Vec2(7.0f * k, slotSize.height - 10.0f * k));
    nameLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    nameLabel->setScale(0.47f);
    slot0->addChild(nameLabel, 100000);

    auto* icon = Sprite::create(at(info, "Icon").asString());
    icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
    slot0->addChild(icon, 100);

    auto* priceLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(info, "Price"))));
    priceLabel->setPosition(Vec2(slotSize.width - 40.0f * k, 9.0f * k));
    priceLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    slot0->addChild(priceLabel, 100000);

    auto* gold = Sprite::create("General_Gold.png");
    gold->setPosition(Vec2(12.5f * k, 8.0f * k));
    gold->setScale(0.9f);
    slot0->addChild(gold, 2000);
}

// PORT: -[AgoraItemViewer numberOfScrollerSteps]  @ 0x0014c788
int AgoraItemViewer::numberOfScrollerSteps()
{
    // One step per row beyond the first three.
    if (_totalNumberOfItems < 16)
        return 1;
    const int extra = _totalNumberOfItems - 15;
    int steps       = 1;
    for (int i = 0; i < extra; ++i)
    {
        if (i % 5 == 0)
            ++steps;
    }
    return steps;
}

// PORT: -[AgoraItemViewer upButton]  @ 0x0014c7d4
void AgoraItemViewer::upButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _scrollbarIndex = _scroller->index();
    loadSlots();
    // Scrolling up by a row keeps the cursor in its column, one row lower on screen.
    if (_slotIndex < 8)
        _slotIndex = _slotIndex + 4;
    else
        _slotIndex = static_cast<int>(_itemsToDisplay.size()) - 1;
    loadSlotCursorAtIndex(_slotIndex);
}

// PORT: -[AgoraItemViewer downButton]  @ 0x0014c8a0
void AgoraItemViewer::downButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _scrollbarIndex = _scroller->index();
    loadSlots();
    _slotIndex = _slotIndex > 3 ? _slotIndex - 4 : 0;
    loadSlotCursorAtIndex(_slotIndex);
}

// PORT: -[AgoraItemViewer currentItemData]  @ 0x0014c948
ax::ValueMap AgoraItemViewer::currentItemData()
{
    if (_slotIndex < 0 || _slotIndex >= static_cast<int>(_itemsToDisplay.size()))
        return {};
    return asMap(at(GameData::sharedData()->itemsData(), _itemsToDisplay[_slotIndex]));
}

// PORT: -[AgoraItemViewer itemBoughtOrSold]  @ 0x0014c9c0
void AgoraItemViewer::itemBoughtOrSold()
{
    auto* agora = dynamic_cast<Agora*>(getParent());
    if (agora)
        agora->updateCurrency();
    modifyMenuWithEnabledValue(_slotsMenu, true);
    modifyMenuWithEnabledValue(_scroller->menu(), true);
    detach(_buySellDialog);
    if (lowercase(_mode) != "sell")
        return;
    // Selling the last loot closes the list.
    if (GameData::sharedData()->amountForCategory(3) < 1)
    {
        if (agora)
            agora->closeItemViewer();
        return;
    }
    loadSlots();
}

// PORT: -[AgoraItemViewer messageDialogGone]  @ 0x0014cb04
void AgoraItemViewer::messageDialogGone()
{
    modifyMenuWithEnabledValue(_slotsMenu, true);
    modifyMenuWithEnabledValue(_scroller->menu(), true);
}

// PORT: -[AgoraItemViewer cancelButtonPressed]  @ 0x0014cb5c
void AgoraItemViewer::cancelButtonPressed()
{
    if (!_buySellDialog)
    {
        if (auto* agora = dynamic_cast<Agora*>(getParent()))
            agora->closeItemViewer();
        return;
    }
    detach(_buySellDialog);
    modifyMenuWithEnabledValue(_slotsMenu, true);
    modifyMenuWithEnabledValue(_scroller->menu(), true);
}

// PORT: -[AgoraItemViewer modifyMenu:withEnabledValue:]  @ 0x0014cc00
void AgoraItemViewer::modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1)
{
    if (!menu0)
        return;
    for (auto* child : menu0->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(value1);
}

}  // namespace mm
