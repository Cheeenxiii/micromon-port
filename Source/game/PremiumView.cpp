#include "game/PremiumView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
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

// The item entry at an index; the entries are edited in place (promotional prices).
ax::ValueMap& mapAt(ax::ValueVector& list, int index)
{
    return list[static_cast<size_t>(index)].asValueMap();
}
}  // namespace

// PORT: -[PremiumView initWithCategoryIndex:atPage:]  @ 0x001d22a0
bool PremiumView::initWithCategoryIndexAtPage(int index0, int page1)
{
    if (!ax::Layer::init())
        return false;
    _categoryIndex = index0;
    if (index0 != 0)
        GameData::sharedData()->setToBuyGold(false);
    _pageIndex             = page1;
    _lastSelectedItemIndex = 0;
    _usingIPad             = GameData::sharedData()->ipad();
    _loadedOnce            = false;
    return true;
}

// PORT: -[PremiumView onEnter]
void PremiumView::onEnter()
{
    ax::Layer::onEnter();
    if (!_loadedOnce)
    {
        this->loadTitle();
        this->loadMenu();
        this->loadItemData();
        this->loadDots();
        this->loadArrowsMenu();
        this->showItemsFrom(_pageSize * _pageIndex);
        this->updateArrowAvailability();
        this->updateDots();
    }
    _loadedOnce = true;
}

// PORT: -[PremiumView onExit]
void PremiumView::onExit()
{
    ax::Layer::onExit();
    GameData::sharedData()->setToBuyGold(false);
}

// PORT: -[PremiumView loadTitle]  @ 0x001d24d4
void PremiumView::loadTitle()
{
    auto* banner = Sprite::create(nsformat("PremiumViewBanner%d.png", _categoryIndex + 1));
    banner->setAnchorPoint(Vec2(0.5f, 0.5f));
    banner->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 620.0f : 260.0f));
    addChild(banner, 0);
}

// PORT: -[PremiumView loadMenu]  @ 0x001d2610
void PremiumView::loadMenu()
{
    _menu = Menu::create();
    if (_usingIPad)
        _menu->setPosition(Vec2(30.0f, 55.0f));
    else
        _menu->setPosition(Vec2(GameData::sharedData()->iphone5() ? 42.0f : 0.0f, 0.0f));
    addChild(_menu, 10);
}

// PORT: -[PremiumView loadItemData]  @ 0x001d26e0
void PremiumView::loadItemData()
{
    auto* gd = GameData::sharedData();
    // A copy: the discounts below change the entries of this list only.
    _itemData = asList(at(asMap(at(gd->supportData(), "PremiumShop")), categoryName()));
    if (gd->toBuyGold() && _itemData.size() > 7)
    {
        // Leaves two empty columns so that the gold packs line up on their own page.
        _itemData.insert(_itemData.begin() + 7, Value(ValueMap()));
        _itemData.insert(_itemData.begin() + 8, Value(ValueMap()));
    }

    PremiumShop* shop = scene();
    ValueMap promo    = shop ? shop->getPromoData() : ValueMap();
    if (!promo.empty())
    {
        for (auto& entry : _itemData)
        {
            ValueMap& item = entry.asValueMap();
            if (item.empty())
                continue;
            item["UsingPromoDiscount"] = Value(false);
            if (promo.find("Discounts (Percentages)") == promo.end())
                continue;
            const ValueMap& discounts    = asMap(promo["Discounts (Percentages)"]);
            const ValueVector& modifiers = asList(at(item, "DiscountModifiers"));
            float total                  = 0.0f;
            for (const auto& modifier : modifiers)
            {
                auto found = discounts.find(modifier.asString());
                if (found != discounts.end())
                    total += objc::floatValue(found->second);
            }
            if (total > 0.0f && item.find("Diamonds") != item.end())
            {
                const float price          = objc::floatValue(item["Diamonds"]);
                item["Diamonds"]           = Value(static_cast<int>(
                    static_cast<float>(static_cast<double>(total) * (static_cast<double>(price) / 100.0))));
                item["UsingPromoDiscount"] = Value(true);
            }
        }
    }
    _pageSize = 3;
}

// PORT: -[PremiumView loadDots]  @ 0x001d2b68
void PremiumView::loadDots()
{
    _dots.clear();
    const int itemCount = static_cast<int>(_itemData.size());
    int pages           = itemCount / _pageSize;
    if (itemCount % _pageSize > 0)
        pages += 1;
    if (pages <= 0)
        return;
    const double scale = _usingIPad ? 2.0 : 1.0;
    // The row of dots starts left of the centre by half the number of pages, rounded down.
    const float startX = static_cast<float>(static_cast<int>(
        static_cast<double>(winSize().width * 0.5f) + static_cast<double>(std::floor(pages * 0.5f)) * -17.0 * scale));
    for (int i = 0; i < pages; ++i)
    {
        auto* dot   = Sprite::create(i == 0 ? "PremiumViewDotFull.png" : "PremiumViewDotEmpty.png");
        const int k = _usingIPad ? 2 : 1;
        dot->setPosition(Vec2(static_cast<float>(static_cast<double>(startX) + static_cast<double>(i) * k * 34.0 * 0.5),
                              static_cast<float>(k * 30)));
        addChild(dot, 10);
        _dots.pushBack(dot);
    }
}

// PORT: -[PremiumView loadArrowsMenu]  @ 0x001d2e00
void PremiumView::loadArrowsMenu()
{
    _leftArrow  = MenuItemImage::create("PremiumViewArrowLeft1.png", "PremiumViewArrowLeft2.png",
                                        [this](ax::Object*) { leftArrowPressed(); });
    _rightArrow = MenuItemImage::create("PremiumViewArrowLeft1.png", "PremiumViewArrowLeft2.png",
                                        [this](ax::Object*) { rightArrowPressed(); });
    // The right arrow is the left arrow mirrored.
    static_cast<Sprite*>(_rightArrow->getNormalImage())->setFlippedX(true);
    static_cast<Sprite*>(_rightArrow->getSelectedImage())->setFlippedX(true);
    const float k = _usingIPad ? 2.0f : 1.0f;
    _leftArrow->setPosition(Vec2(23.0f * k, 140.0f * k));
    _rightArrow->setPosition(Vec2(winSize().width - (_usingIPad ? 46.0f : 23.0f), _leftArrow->getPosition().y));
    _arrowsMenu = Menu::create(_leftArrow, _rightArrow, nullptr);
    _arrowsMenu->setPosition(_usingIPad ? Vec2(0.0f, 75.0f) : Vec2::ZERO);
    addChild(_arrowsMenu, 5);
}

// PORT: -[PremiumView showItemsFrom:]  @ 0x001d3040
void PremiumView::showItemsFrom(int from0)
{
    _menu->removeAllChildrenWithCleanup(true);
    const int count = static_cast<int>(_itemData.size());
    const int shown = std::min(_pageSize, count - from0);
    const int k     = _usingIPad ? 2 : 1;
    int x           = 110;
    for (int i = 0; i < shown; ++i, x += 130)
    {
        const int index = from0 + i;
        // The empty entries that pad the gold packs page leave their column blank.
        if (!mapAt(_itemData, index).empty())
            createSlotForItemIndexAt(index, Vec2(static_cast<float>(x * k), static_cast<float>(140 * k)));
    }
}

// PORT: -[PremiumView createSlotForItemIndex:at:]  @ 0x001d3160
void PremiumView::createSlotForItemIndexAt(int index0, const ax::Vec2& at1)
{
    ValueMap& item    = mapAt(_itemData, index0);
    const bool hasUSD = item.find("USD") != item.end();
    const int k       = _usingIPad ? 2 : 1;
    auto* gd          = GameData::sharedData();

    auto* slot = MenuItemImage::create("PremiumViewSlot1.png", "PremiumViewSlot2.png",
                                       [this](ax::Object* sender) { slotPressed(sender); });
    slot->setPosition(at1);
    _menu->addChild(slot, 0);
    slot->setTag(index0);
    const Size slotSize = slot->getContentSize();

    if (item.find("AvatarFile") != item.end())
    {
        auto* avatar = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
            return o->initWithFileAndHorizontalMirrorAndDirection(objc::str(item["AvatarFile"]), false, "Down");
        });
        avatar->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
        slot->addChild(avatar, 100);
        if (item.find("AvatarDirection") != item.end())
            avatar->changeDirection(objc::str(item["AvatarDirection"]));
    }

    auto* name = Label::createWithBMFont("PremiumShopTitleFont.fnt",
                                         replaceAll(uppercase(objc::str(at(item, "Name"))), "0", "o"));
    name->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 380.0f : 190.0f));
    slot->addChild(name, 0);

    auto* description = Label::createWithBMFont("PremiumShopSubtitleFont.fnt",
                                                replaceAll(uppercase(objc::str(at(item, "Description"))), "0", "o"));
    slot->addChild(description, 0);
    if (hasUSD)
    {
        // Diamond packs: the amount of diamonds on the left and the icon next to it.
        description->setAnchorPoint(Vec2(0.0f, 0.5f));
        description->setPosition(Vec2(slotSize.width * 0.5f - 10.0f * k, 174.0f * k));
        auto* icon = Sprite::create("PremiumDiamond.png");
        icon->setPosition(Vec2(45.0f * k, 174.0f * k));
        slot->addChild(icon, 100);
    }
    else if (_categoryIndex == 0)
    {
        // Gold packs, bought with diamonds.
        description->setAnchorPoint(Vec2(0.0f, 0.5f));
        description->setPosition(Vec2(slotSize.width * 0.5f - 10.0f * k, 174.0f * k));
        auto* icon = Sprite::create("PremiumGold.png");
        icon->setPosition(Vec2(45.0f * k, 174.0f * k));
        slot->addChild(icon, 100);
    }
    else
    {
        description->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 356.0f : 178.0f));
    }

    if (objc::length(at(item, "Image")) != 0)
    {
        auto* image = Sprite::create(objc::str(at(item, "Image")));
        image->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f + 0.0f));
        slot->addChild(image, 0);
    }

    std::string price;
    // The original shows the pack's dollar price ("$%.2f" of "USD"). Real-money packs are free in the
    // port, so they read $0.00.
    if (!at(item, "USD").isNull())
        price = "$0.00";
    else if (!at(item, "Diamonds").isNull())
        price = nsformat("%d", objc::intValue(at(item, "Diamonds")));
    price = replaceAll(price, "0", "o");

    // An item that the player already has cannot be bought again.
    bool available = true;
    if (!at(item, "UnlessPet").isNull())
        available = !objc::containsObject(at(gd->playerData(), "Pets"), at(item, "UnlessPet"));
    if (!at(item, "UnlessAvatar").isNull())
        available = available && !objc::containsObject(at(gd->playerData(), "Avatars"), at(item, "UnlessAvatar"));
    if (!at(item, "UnlessVehicle").isNull())
        available = !gd->hasVehicle();

    if (available)
    {
        auto* priceLabel = Label::createWithBMFont("PremiumShopNumbers.fnt", price);
        if (!hasUSD)
        {
            priceLabel->setAnchorPoint(Vec2::ZERO);
            priceLabel->setPosition(Vec2(slotSize.width * 0.5f - 6.0f * k, 19.0f * k));
        }
        else
        {
            priceLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
            priceLabel->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 38.0f : 19.0f));
        }
        slot->addChild(priceLabel, 0);
        if (!hasUSD)
        {
            auto* icon = Sprite::create("PremiumDiamond.png");
            icon->setPosition(Vec2(45.0f * k, 27.0f * k));
            slot->addChild(icon, 100);
        }
    }
    else
    {
        auto* owned = Label::createWithBMFont("Karnivore20White.fnt", "OWNED");
        owned->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 60.0f : 30.0f));
        slot->addChild(owned, 0);
        // A negative tag marks the slot as already owned.
        slot->setTag(-100);
    }
}

// PORT: -[PremiumView slotPressed:]  @ 0x001d3cbc
void PremiumView::slotPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    auto* gd      = GameData::sharedData();
    auto* shop    = scene();
    bool proceed  = true;  // false: the slot is already owned
    if (gd->shoppingTutorialStage() >= 1)
    {
        if (tag != 0)
        {
            // During the shopping tutorial only the first slot can be bought.
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        if (gd->shoppingTutorialStage() == 0xb)
        {
            shop->killShoppingArrow();
            shop->showShoppingArrowAt(_usingIPad ? Vec2(267.0f, 35.0f) : Vec2(160.0f, 25.0f));
            gd->setShoppingTutorialStage(0xc);
            proceed = tag >= 0;
        }
    }
    else
    {
        proceed = tag >= 0;
    }
    if (!proceed)
    {
        Audio::shared().playEffect("UI Error.wav");
        shop->loadMessageWithText("You already own this item!");
        return;
    }

    _lastSelectedItemIndex = tag;
    ValueMap& item         = mapAt(_itemData, tag);
    if (!at(item, "USD").isNull())
    {
        Audio::shared().playEffect("UI Select Option.wav");
        performInappPurchaseForProductID(objc::str(at(item, "ProductID")));
        return;
    }
    if (at(item, "Diamonds").isNull())
        return;
    const int price = objc::intValue(at(item, "Diamonds"));
    std::string text;
    std::function<void()> yes;
    std::function<void()> no;
    if (gd->diamonds() < price)
    {
        Audio::shared().playEffect("UI Error.wav");
        shop->getBars()->disable();
        disable();
        text = "Not enough Diamonds. Would you like to buy more Diamonds?";
        yes  = [this] { yesBuyDiamonds(); };
        no   = [this] { noBuyDiamonds(); };
    }
    else
    {
        Audio::shared().playEffect("UI Select Option.wav");
        shop->getBars()->disable();
        disable();
        text = nsformat("Buy %@ for %d Diamonds?", at(item, "Name"), price);
        yes  = [this] { yesBuySelectedItemWithDiamonds(); };
        no   = [this] { noBuySelectedItemWithDiamonds(); };
    }
    loadPromptWithTextAndYesSelectorAndNoSelector(text, std::move(yes), std::move(no));
}

// PORT: -[PremiumView yesBuySelectedItemWithDiamonds]  @ 0x001d40dc
void PremiumView::yesBuySelectedItemWithDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd        = GameData::sharedData();
    ValueMap& item  = mapAt(_itemData, _lastSelectedItemIndex);
    const int price = objc::intValue(at(item, "Diamonds"));
    gd->addDiamonds(-price);
    gd->receiveItemsFromPurchaseWithData(asMap(at(item, "PlayerReceives")));
    // The original also reports the purchase to its analytics service.
    detach(_prompt);
    auto* shop = scene();
    shop->getBars()->enable();
    shop->getBars()->updateData();
    enable();
    showItemsFrom(_pageSize * _pageIndex);
    if (gd->shoppingTutorialStage() == 0xc)
    {
        shop->killShoppingArrow();
        disable();
        gd->setShoppingTutorialStage(0xd);
        shop->showDialogForCurrentShoppingTutorialStage();
    }

    // Buying something at a promotional discount closes the shop once the purchase is saved.
    bool leave = false;
    if (item.find("UsingPromoDiscount") != item.end() && objc::boolValue(item["UsingPromoDiscount"]))
    {
        // The promotion is also recorded with the online promotion tracker (CPTracker): online, not ported.
        leave = true;
    }
    if (gd->shoppingTutorialStage() < 1)
    {
        gd->saveGame();
        gd->showNowSaving();
    }
    if (leave)
        Director::getInstance()->popScene();
}

// PORT: -[PremiumView noBuySelectedItemWithDiamonds]  @ 0x001d44fc
void PremiumView::noBuySelectedItemWithDiamonds()
{
    auto* gd   = GameData::sharedData();
    auto* shop = scene();
    if (gd->shoppingTutorialStage() == 0xc)
    {
        shop->killShoppingArrow();
        shop->showShoppingArrowAt(_usingIPad ? Vec2(180.0f, 130.0f) : Vec2(110.0f, 55.0f));
        gd->setShoppingTutorialStage(0xb);
    }
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    shop->getBars()->enable();
    shop->getBars()->updateData();
    enable();
}

// PORT: -[PremiumView yesBuyDiamonds]  @ 0x001d4688
void PremiumView::yesBuyDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_prompt);
    auto* shop = scene();
    shop->getBars()->enable();
    shop->getBars()->updateData();
    enable();
    shop->goToBuyDiamonds();
}

// PORT: -[PremiumView noBuyDiamonds]  @ 0x001d4770
void PremiumView::noBuyDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    auto* shop = scene();
    shop->getBars()->enable();
    shop->getBars()->updateData();
    enable();
}

// PORT: -[PremiumView leftArrowPressed]  @ 0x001d4840
void PremiumView::leftArrowPressed()
{
    if (GameData::sharedData()->shoppingTutorialStage() < 1)
    {
        Audio::shared().playEffect("UI Cursor.wav");
        _pageIndex -= 1;
        updateArrowAvailability();
        updateDots();
        showItemsFrom(_pageSize * _pageIndex);
        return;
    }
    Audio::shared().playEffect("UI Error.wav");
}

// PORT: -[PremiumView rightArrowPressed]  @ 0x001d4920
void PremiumView::rightArrowPressed()
{
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() >= 1)
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    _pageIndex += 1;
    updateArrowAvailability();
    updateDots();
    showItemsFrom(_pageSize * _pageIndex);
    if (gd->shoppingTutorialStage() != 10)
        return;
    auto* shop = scene();
    shop->killShoppingArrow();
    shop->showShoppingArrowAt(_usingIPad ? Vec2(180.0f, 130.0f) : Vec2(110.0f, 55.0f));
    gd->setShoppingTutorialStage(0xb);
}

// PORT: -[PremiumView updateArrowAvailability]  @ 0x001d4aa8
void PremiumView::updateArrowAvailability()
{
    auto pulse = [](ax::MenuItemImage* arrow) {
        arrow->setEnabled(true);
        mm::setItemImagesOpacity(arrow, 0xff);
        arrow->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.32f, 1.1f), ScaleTo::create(0.32f, 1.0f), nullptr)));
    };
    auto dim = [](ax::MenuItemImage* arrow) {
        arrow->setEnabled(false);
        mm::setItemImagesOpacity(arrow, 0x50);
        arrow->setScale(1.0f);
        arrow->stopAllActions();
    };
    if (_pageIndex < 1)
        dim(_leftArrow);
    else
        pulse(_leftArrow);
    // The original compares unsigned values, so an empty dot list counts as having a next page.
    if (static_cast<unsigned>(_pageIndex) < static_cast<unsigned>(_dots.size()) - 1u)
        pulse(_rightArrow);
    else
        dim(_rightArrow);
}

// PORT: -[PremiumView updateDots]  @ 0x001d4d3c
void PremiumView::updateDots()
{
    auto* emptyTexture = Sprite::create("PremiumViewDotEmpty.png")->getTexture();
    auto* fullTexture  = Sprite::create("PremiumViewDotFull.png")->getTexture();
    for (size_t i = 0; i < _dots.size(); ++i)
        _dots.at(i)->setTexture(static_cast<int>(i) == _pageIndex ? fullTexture : emptyTexture);
}

// PORT: -[PremiumView categoryName]
std::string PremiumView::categoryName()
{
    switch (_categoryIndex)
    {
    case 0:
        return std::string("Credits");
    case 1:
        return std::string("Eggs");
    case 2:
        return std::string("Chips");
    case 3:
        return std::string("Avatars");
    case 4:
        return std::string("Pets");
    case 5:
    case 6:
        return std::string("Others");
    default:
        return std::string("");
    }
}

// PORT: -[PremiumView scene]
PremiumShop* PremiumView::scene()
{
    return dynamic_cast<PremiumShop*>(getParent());
}

// PORT: -[PremiumView loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001d4eb4
void PremiumView::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                                std::function<void()> yes1,
                                                                std::function<void()> no2)
{
    detach(_prompt);
    _prompt = mm::create<MicroWheelPrompt>([&](MicroWheelPrompt* o) {
        return o->initWithTextAndYesSelectorAndNoSelectorForTarget(text0, std::move(yes1), std::move(no2));
    });
    _prompt->setPosition(Vec2::ZERO);
    addChild(_prompt, 100);
}

// PORT: -[PremiumView disable]  @ 0x001d4f88
void PremiumView::disable()
{
    setChildrenEnabled(_menu, false);
    _arrowsMenu->setVisible(false);
}

// PORT: -[PremiumView enable]  @ 0x001d5084
void PremiumView::enable()
{
    setChildrenEnabled(_menu, true);
    _arrowsMenu->setVisible(true);
}

// PORT: -[PremiumView performInappPurchaseForProductID:]  @ 0x001d5180
void PremiumView::performInappPurchaseForProductID(const std::string& id0)
{
    scene()->getBars()->disable();
    disable();
    // The original opens the App Store purchase window (IAPBuyer). Purchases are free here, so the product is
    // granted as that window does when the transaction succeeds, and the window is closed again.
    Audio::shared().playEffect("Chiching SFX.wav");
    auto* gd = GameData::sharedData();
    gd->receiveItemsFromPurchaseWithData(asMap(at(mapAt(_itemData, _lastSelectedItemIndex), "PlayerReceives")));
    scene()->getBars()->updateData();
    gd->saveGame();
    gd->showNowSaving();
    closeInappBuyer();
}

// PORT: -[PremiumView closeInappBuyer]  @ 0x001d527c
void PremiumView::closeInappBuyer()
{
    scene()->getBars()->updateData();
    scene()->getBars()->enable();
    enable();
    detach(_inappBuyer);
}

}  // namespace mm
