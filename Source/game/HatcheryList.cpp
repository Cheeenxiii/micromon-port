#include "game/HatcheryList.h"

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

// Removes a node that may be running one of its own callbacks right now (a button of the node, an action on it).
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
ValueVector& listIn(ValueMap& data, const char* key)
{
    Value& value = data[key];
    if (value.getType() != Value::Type::VECTOR)
        value = Value(ValueVector());
    return value.asValueVector();
}

ValueVector& storageList()
{
    return listIn(GameData::sharedData()->playerData(), "Storage");
}

ValueVector& partyList()
{
    return listIn(GameData::sharedData()->playerData(), "PlayerMobimon");
}

// An entry of a list of monsters (an empty map when the index is out of range).
const ValueMap& entryAt(const ValueVector& list, int index)
{
    return index < 0 ? asMap(Value::Null) : asMap(at(list, static_cast<size_t>(index)));
}

// A key of the monster entries holds the string "YES" for a flag.
bool isYesValue(const Value& value)
{
    return objc::str(value) == "YES";
}

ValueMap emptySlotEntry()
{
    ValueMap entry;
    entry["EMPTY"] = Value("YES");
    return entry;
}

Menu* subMenuOf(Hatchery* hatchery)
{
    return hatchery && hatchery->navigation() ? hatchery->navigation()->subMenu() : nullptr;
}

Menu* backMenuOf(Hatchery* hatchery)
{
    return hatchery && hatchery->navigation() ? hatchery->navigation()->backMenu() : nullptr;
}

void setMenuEnabled(Menu* menu, bool enabled)
{
    GameData::sharedData()->setMenuToEnabledValue(menu, enabled);
}

void setChildrenEnabled(Menu* menu, bool enabled)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(enabled);
}
}  // namespace

// PORT: -[HatcheryList initWithMode:]  @ 0x0014143c
bool HatcheryList::initWithMode(const std::string& mode0)
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadDialog();
    _lastScrollerIndex = 0;
    _selectedIndex     = 0;
    _mode              = mode0;
    _denSwapping       = false;
    loadMenu();
    loadScroller();
    if (storageList().size() > 1)
        _selectedIndex = 1;
    // The "hatching" and "buy" lists have no setup of their own here.
    if (lowercase(_mode) == "den")
        loadCursorAtIndex(_selectedIndex);
    refreshAfterSwap();
    return true;
}

// PORT: -[HatcheryList loadDialog]  @ 0x0014161c
void HatcheryList::loadDialog()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _dialog = Sprite::create("HatcheryDialog.png");
    if (gd->iphone5())
        _dialog->setPosition(Vec2(300.0f, 160.0f));
    else if (!_usingIPad)
        _dialog->setPosition(Vec2(252.0f, 160.0f));
    else
        _dialog->setPosition(Vec2(540.0f, winSize().height * 0.5f - 20.0f));
    addChild(_dialog, 0);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[HatcheryList denTryToSwap]  @ 0x001417e0
void HatcheryList::denTryToSwap()
{
    Hatchery* scene = hatcheryScene();
    if (denStoredMicromon() < 2)
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        setMenuEnabled(subMenuOf(scene), false);
        if (scene)
            scene->showDialogWithText("Need two stored micromon!");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    setMenuEnabled(subMenuOf(scene), false);
    if (isYesValue(at(entryAt(storageList(), _selectedIndex), "EMPTY")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        setMenuEnabled(subMenuOf(scene), false);
        if (scene)
            scene->showDialogWithText("You can't swap an empty slot!  ");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    Node* slot  = _menu ? _menu->getChildByTag(_selectedIndex) : nullptr;
    _swapSprite = Sprite::create("HatcherySwitchSlot.png");
    if (slot)
    {
        const Size size = slot->getContentSize();
        _swapSprite->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
        slot->addChild(_swapSprite, 1000);
    }
    _denSwapping = true;
    if (_cursor)
        _cursor->setVisible(false);
    Audio::shared().playEffect("UI Select.wav");
}

// PORT: -[HatcheryList denTryToRetrieve]  @ 0x00141c14
void HatcheryList::denTryToRetrieve()
{
    Hatchery* scene          = hatcheryScene();
    ValueVector& storage     = storageList();
    const ValueMap& selected = entryAt(storage, _selectedIndex);
    if (isYesValue(at(selected, "EMPTY")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("This slot is empty!  ");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (isYesValue(at(selected, "EGG")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("You can't retrieve an egg!");
        return;
    }
    if (partyList().size() >= 6)
    {
        // The party is full: the monster to switch with is chosen from the party.
        loadMLinkerForMicromonRetrieveSwitch();
        return;
    }

    Audio::shared().playEffect("UI Select.wav");
    ValueMap retrieved = entryAt(storage, _selectedIndex);
    if (scene)
        scene->showDialogWithText(nsformat("%@ has been retrieved!", at(retrieved, "Name")));
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
    setMenuEnabled(backMenuOf(scene), false);
    partyList().push_back(Value(std::move(retrieved)));
    if (_selectedIndex >= 0 && _selectedIndex < static_cast<int>(storage.size()))
        storage.erase(storage.begin() + _selectedIndex);
    storage.insert(storage.begin(), Value(emptySlotEntry()));

    if (_menu)
    {
        int index = 0;
        for (auto* child : _menu->getChildren())
        {
            if (auto* item = dynamic_cast<MenuItemImage*>(child))
            {
                item->setNormalImage(Sprite::create(nsformat("%@1.png", slotImagebaseNameForSlotIndex(index))));
                item->setEnabled(false);
            }
            ++index;
        }
    }

    // Every empty slot goes; refreshAfterSwap puts a single one back at the top.
    int empties = 0;
    for (const auto& entry : storage)
        if (isYesValue(at(asMap(entry), "EMPTY")))
            ++empties;
    for (; empties > 0 && !storage.empty(); --empties)
        storage.erase(storage.begin());

    refreshAfterSwap();
    setChildrenEnabled(_menu, false);
    setChildrenEnabled(_scroller ? _scroller->menu() : nullptr, false);
}

// PORT: -[HatcheryList fix]  @ 0x00142568
void HatcheryList::fix()
{
    unschedule("fix");
    setMenuEnabled(backMenuOf(hatcheryScene()), true);
}

// PORT: -[HatcheryList denTryToRelease]  @ 0x001425f8
void HatcheryList::denTryToRelease()
{
    Hatchery* scene          = hatcheryScene();
    const ValueMap& selected = entryAt(storageList(), _selectedIndex);
    if (isYesValue(at(selected, "EMPTY")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("This slot is empty!  ");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
    Audio::shared().playEffect("UI Select.wav");
    if (scene)
        scene->showConfirmationDialog(objc::str(at(selected, "Name")));
}

// PORT: -[HatcheryList denReleaseMicromon]  @ 0x0014285c
void HatcheryList::denReleaseMicromon()
{
    ValueVector& storage = storageList();
    if (_selectedIndex >= 0 && _selectedIndex < static_cast<int>(storage.size()))
        storage.erase(storage.begin() + _selectedIndex);
    refreshAfterSwap();
}

// PORT: -[HatcheryList denDepositMicromonAtIndexFromParty:]  @ 0x001428dc
void HatcheryList::denDepositMicromonAtIndexFromParty(int party0)
{
    removeBlackScreen();
    Hatchery* scene = hatcheryScene();
    if (scene)
        scene->recoverUIFromPartySelection();
    detach(_mLinker);
    setMenuEnabled(subMenuOf(scene), true);
    setMenuEnabled(backMenuOf(scene), true);
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, true);

    ValueVector& party = partyList();
    if (party0 >= 0 && party0 < static_cast<int>(party.size()))
    {
        ValueVector& storage = storageList();
        Value deposited      = party[party0];
        storage.insert(storage.begin() + std::min<size_t>(1, storage.size()), std::move(deposited));
        party.erase(party.begin() + party0);
    }
    refreshAfterSwap();
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[HatcheryList denFinishedRetrieveSwitch]  @ 0x00142b80
void HatcheryList::denFinishedRetrieveSwitch()
{
    removeBlackScreen();
    Hatchery* scene = hatcheryScene();
    if (scene)
        scene->recoverUIFromPartySelection();
    detach(_mLinker);
    setMenuEnabled(subMenuOf(scene), true);
    setMenuEnabled(backMenuOf(scene), true);
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, true);
    refreshAfterSwap();
    if (scene && scene->navigation())
        scene->navigation()->restoreButtons();
}

// PORT: -[HatcheryList denCancelMicromonDeposit]  @ 0x00142d28
void HatcheryList::denCancelMicromonDeposit()
{
    removeBlackScreen();
    Hatchery* scene = hatcheryScene();
    if (scene)
        scene->recoverUIFromPartySelection();
    detach(_mLinker);
    setMenuEnabled(subMenuOf(scene), true);
    setMenuEnabled(backMenuOf(scene), true);
    setMenuEnabled(_menu, true);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, true);
}

// PORT: -[HatcheryList denCancelMicromonRetrieveSwitch]  @ 0x00142e9c
void HatcheryList::denCancelMicromonRetrieveSwitch()
{
    removeBlackScreen();
    Hatchery* scene = hatcheryScene();
    if (scene)
        scene->recoverUIFromPartySelection();
    detach(_mLinker);
    setMenuEnabled(subMenuOf(scene), true);
    setMenuEnabled(backMenuOf(scene), true);
    setMenuEnabled(_menu, true);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, true);
    if (scene && scene->navigation())
        scene->navigation()->restoreButtons();
}

// PORT: -[HatcheryList hatcheryTryToHatch]  @ 0x00143038
void HatcheryList::hatcheryTryToHatch()
{
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
    const ValueMap& egg = asMap(at(_eggItems, static_cast<size_t>(_selectedIndex)));
    if (Hatchery* scene = hatcheryScene())
        scene->askForHatchingEggItemNamedWithTimeString(
            objc::str(at(egg, "Name")), convertSecondsToCounterString(objc::intValue(at(egg, "HatchCounter"))));
}

// PORT: -[HatcheryList shopTryToDisplayBuyDialog:]  @ 0x00143170
void HatcheryList::shopTryToDisplayBuyDialog(const ax::ValueMap& dialog0)
{
    auto* gd = GameData::sharedData();
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
    const int gold = gd->gold();
    if (gold < objc::intValue(at(dialog0, "Price")))
    {
        if (Hatchery* scene = hatcheryScene())
            scene->showDialogWithText("Not enough currency!");
        return;
    }
    detach(_buyDialog);
    _buyDialog =
        mm::create<HatcheryBuyDialog>([&](HatcheryBuyDialog* o) { return o->initWithDataAndCurrency(dialog0, gold); });
    _buyDialog->setPosition(Vec2::ZERO);
    addChild(_buyDialog, 10000);
    if (Menu* backMenu = backMenuOf(hatcheryScene()))
        if (auto* item = dynamic_cast<MenuItem*>(backMenu->getChildByTag(99)))
            item->setEnabled(false);
}

// PORT: -[HatcheryList closeBuyDialog]  @ 0x00143384
void HatcheryList::closeBuyDialog()
{
    detach(_buyDialog);
    setMenuEnabled(_menu, true);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, true);
    if (Menu* backMenu = backMenuOf(hatcheryScene()))
        if (auto* item = dynamic_cast<MenuItem*>(backMenu->getChildByTag(99)))
            item->setEnabled(true);
}

// PORT: -[HatcheryList shopEggsBought]  @ 0x0014348c
void HatcheryList::shopEggsBought()
{
    closeBuyDialog();
    if (Hatchery* scene = hatcheryScene())
        if (scene->currencyView())
            scene->currencyView()->updateLabels();
}

// PORT: -[HatcheryList acceptHatchEgg]  @ 0x001434dc
void HatcheryList::acceptHatchEgg()
{
    if (amountOfEmptyStorageSpace() < 1)
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (Hatchery* scene = hatcheryScene())
            scene->showDialogWithText("Not enough space within den!");
        return;
    }
    const ValueMap egg = asMap(at(_eggItems, static_cast<size_t>(_selectedIndex)));
    ValueMap stored;
    stored["Name"]         = at(egg, "MicromonName");
    stored["HatchCounter"] = at(egg, "HatchCounter");
    stored["EGG"]          = Value("YES");
    ValueVector& storage   = storageList();
    const int slot         = indexOfLastEmptyStorageSlot();
    if (slot >= 0 && slot < static_cast<int>(storage.size()))
        storage[slot] = Value(std::move(stored));

    // One egg item less.
    const std::string itemName = objc::str(at(egg, "Name"));
    ValueMap& items            = GameData::sharedData()->itemsData();
    auto it                    = items.find(itemName);
    if (it != items.end() && it->second.getType() == Value::Type::MAP)
    {
        ValueMap& item = it->second.asValueMap();
        item["Amount"] = Value(objc::intValue(at(item, "Amount")) - 1);
    }
    _selectedIndex = 0;
    refreshAfterSwap();
}

// PORT: -[HatcheryList cancelSwap]  @ 0x001437bc
void HatcheryList::cancelSwap()
{
    _denSwapping = false;
    detach(_swapSprite);
    loadCursorAtIndex(_selectedIndex);
    fixCursorPosition();
    if (_cursor)
        _cursor->setVisible(true);
}

// PORT: -[HatcheryList loadMenu]  @ 0x0014384c
void HatcheryList::loadMenu()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    detach(_menu);

    Vector<MenuItemImage*> slots;
    _menu = Menu::create();
    // The "hatching" and "buy" lists have no setup of their own here.
    if (lowercase(_mode) == "den")
    {
        ValueVector& storage = storageList();
        for (const auto& entry : storage)
            slots.pushBack(denSlotForMonster(asMap(entry)));
        if (storage.empty())
        {
            const ValueMap placeholder = emptySlotEntry();
            storage.insert(storage.begin(), Value(placeholder));
            slots.insert(0, denSlotForMonster(placeholder));
        }
        // The first slot of the den is always an empty one: the place to deposit a micromon.
        if (!isYesValue(at(asMap(at(storage, 0)), "EMPTY")))
        {
            const ValueMap placeholder = emptySlotEntry();
            storage.insert(storage.begin(), Value(placeholder));
            slots.insert(0, denSlotForMonster(placeholder));
        }
    }

    // The slots are laid out in rows of three.
    int column = 0;
    int row    = 0;
    for (ssize_t i = 0; i < slots.size(); ++i)
    {
        MenuItemImage* slot = slots.at(i);
        const Size size     = slot->getContentSize();
        float x;
        float y;
        if (gd->iphone5())
        {
            x = static_cast<float>(column) * (size.width + 10.0f) + 197.0f;
            y = 212.0f - static_cast<float>(row) * (size.height + 10.0f);
        }
        else if (!_usingIPad)
        {
            x = static_cast<float>(column) * (size.width + 10.0f) + 155.0f;
            y = 212.0f - static_cast<float>(row) * (size.height + 10.0f);
        }
        else
        {
            x = static_cast<float>(column) * (size.width + 35.0f) + 335.0f;
            y = 470.0f - static_cast<float>(row) * (size.height + 20.0f);
        }
        slot->setPosition(Vec2(x, y));
        slot->setTag(static_cast<int>(i));
        _menu->addChild(slot, 0);
        if (i > 5)
            slot->setVisible(false);
        if (column > 1)
        {
            ++row;
            column = 0;
        }
        else
            ++column;
    }
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 5);
    _elements = static_cast<int>(slots.size());
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[HatcheryList loadScroller]  @ 0x00143fa8
void HatcheryList::loadScroller()
{
    detach(_scroller);
    _scroller = mm::create<PROVerticalScroller>();
    _scroller->loadGraphicsWithBarAndButtonAndCursor("General_ScrollerBG.png", "General_ScrollerArrowUp",
                                                     "General_ScrollerCursor.png");
    _scroller->loadDataWithHeightAndElementsAndIndex(_usingIPad ? 216.0f : 108.0f, numberOfScrollerSteps(), 0);
    addChild(_scroller, 10);
    if (GameData::sharedData()->iphone5())
        _scroller->setPosition(Vec2(538.0f, 160.0f));
    else if (!_usingIPad)
        _scroller->setPosition(Vec2(450.0f, 160.0f));
    else
        _scroller->setPosition(Vec2(970.0f, winSize().height * 0.5f - 20.0f));
}

// PORT: -[HatcheryList loadMicromonInfo]  @ 0x00144190
void HatcheryList::loadMicromonInfo()
{
    Hatchery* scene          = hatcheryScene();
    ValueVector& storage     = storageList();
    const ValueMap& selected = entryAt(storage, _selectedIndex);
    if (isYesValue(at(selected, "EMPTY")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("Slot is empty! ");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (isYesValue(at(selected, "EGG")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("This is just an egg!");
        return;
    }
    if (_selectedIndex < 0 || _selectedIndex >= static_cast<int>(storage.size()) ||
        storage[_selectedIndex].getType() != Value::Type::MAP)
        return;
    ValueMap& data = storage[_selectedIndex].asValueMap();

    detach(_infoDialog);
    Audio::shared().playEffect("UI Select.wav");
    _infoDialog = mm::create<MLinkerPartyInfo>([&](MLinkerPartyInfo* o) { return o->initWithData(data); });
    _infoDialog->setPosition(Vec2(_usingIPad ? 130.0f : 65.0f, 0.0f));
    addChild(_infoDialog, 1000);
    setMenuEnabled(_menu, false);
    setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
    if (_dialog)
        _dialog->setVisible(false);
    if (_menu)
        _menu->setVisible(false);
    if (_scroller)
        _scroller->setVisible(false);
    if (scene && scene->navigation())
        setChildrenEnabled(scene->navigation()->menu(), false);
}

// PORT: -[HatcheryList loadMLinkerForMicromonRetrieveSwitch]  @ 0x00144760
void HatcheryList::loadMLinkerForMicromonRetrieveSwitch()
{
    auto* gd = GameData::sharedData();
    gd->setMicroPartySelectionSource("HatcheryDen");
    gd->setHatcheryRetrieveSwitchIndex(_selectedIndex);
    loadBlackScreen();
    detach(_mLinker);
    setMenuEnabled(_menu, false);
    if (Hatchery* scene = hatcheryScene())
        scene->hideUIForPartySelection();
    _mLinker = mm::create<MLinker>([&](MLinker* o) { return o->initForRetrieveSwitch(); });
    _mLinker->setPosition(Vec2::ZERO);
    addChild(_mLinker, 10000000);
}

// PORT: -[HatcheryList loadMLinkerForMicromonDeposit]  @ 0x001448dc
void HatcheryList::loadMLinkerForMicromonDeposit()
{
    GameData::sharedData()->setMicroPartySelectionSource("HatcheryDen");
    loadBlackScreen();
    detach(_mLinker);
    if (Hatchery* scene = hatcheryScene())
        scene->hideUIForPartySelection();
    _mLinker = mm::create<MLinker>([&](MLinker* o) { return o->initForDeposit(); });
    _mLinker->setPosition(Vec2::ZERO);
    addChild(_mLinker, 10000000);
}

// PORT: -[HatcheryList loadBlackScreen]  @ 0x001449f4
void HatcheryList::loadBlackScreen()
{
    detach(_blackScreen);
    _blackScreen = Sprite::create("BlackScreen.png");
    _blackScreen->setAnchorPoint(Vec2::ZERO);
    _blackScreen->setPosition(Vec2::ZERO);
    addChild(_blackScreen, 1000);
    _blackScreen->setOpacity(200);
}

// PORT: -[HatcheryList denSlotForMonster:]  @ 0x00144abc
ax::MenuItemImage* HatcheryList::denSlotForMonster(const ax::ValueMap& monster0)
{
    auto* gd         = GameData::sharedData();
    const int k      = _usingIPad ? 2 : 1;
    const bool isBuy = lowercase(_mode) == "buy";

    // An egg slot, an empty slot or a micromon slot.
    bool egg   = false;
    bool empty = false;
    std::string base;
    const Value& eggFlag = at(monster0, "EGG");
    if (eggFlag.getType() == Value::Type::NONE)
    {
        empty = isYesValue(at(monster0, "EMPTY"));
        base  = empty ? "HatcheryListEmptySlot" : "HatcheryListMicromonSlot";
    }
    else if (isYesValue(eggFlag))
    {
        egg  = true;
        base = isBuy ? "HatcheryListBuyEggSlot" : "HatcheryListSlot";
    }
    else
        base = "HatcheryListMicromonSlot";

    auto* slot          = MenuItemImage::create(nsformat("%@1.png", base), nsformat("%@2.png", base),
                                                [this](ax::Object* sender) { buttonPressed(sender); });
    const Size slotSize = slot->getContentSize();

    // The original formats the egg's name for the hatching and buy lists here, but never uses it.
    if (!egg && !empty)
    {
        const std::string name = objc::str(at(monster0, "Name"));
        auto* portrait         = Sprite::create(nsformat("WheelPortrait_%@.png", name));
        portrait->setPosition(Vec2(slotSize.width * 0.5f - static_cast<float>(6 * k), static_cast<float>(38 * k)));
        slot->addChild(portrait, 5);
        portrait->setScale(0.6f);

        auto* stars = mm::create<RatingStarsBar>([&](RatingStarsBar* o) {
            return o->initWithStarsAndFlippedAndCompact(static_cast<float>(gd->starsForMicromon(name)), false, true);
        });
        stars->setAnchorPoint(Vec2::ZERO);
        stars->setPosition(Vec2(static_cast<float>(7 * k), static_cast<float>(64 * k)));
        stars->setScale(0.72f);
        slot->addChild(stars, 0);
    }

    auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(monster0, "Nickname")));
    nickname->setAnchorPoint(Vec2::ZERO);
    nickname->setScale(0.6f);
    nickname->setPosition(Vec2(_usingIPad ? 16.0f : 8.0f, slotSize.height - (_usingIPad ? 32.0f : 16.0f)));
    slot->addChild(nickname, 1);

    if (!empty && !egg)
    {
        const ValueMap& stats = asMap(at(monster0, "Stats"));

        auto* level = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats, "LEVEL"))));
        level->setAnchorPoint(Vec2::ZERO);
        level->setScale(0.7f);
        level->setPosition(Vec2(static_cast<float>(48 * k), static_cast<float>(4 * k)));
        slot->addChild(level, 1);

        auto* growth = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats, "GROWTH"))));
        growth->setAnchorPoint(Vec2::ZERO);
        growth->setScale(0.7f);
        growth->setPosition(Vec2(static_cast<float>(71 * k), static_cast<float>(18 * k)));
        slot->addChild(growth, 1);

        const std::string element = objc::str(at(asMap(at(gd->mobimon(), objc::str(at(monster0, "Name")))), "Element"));
        auto* icon                = Sprite::create(nsformat("%@_ElementIcon.png", element));
        icon->setPosition(Vec2(static_cast<float>(72 * k), static_cast<float>(11 * k)));
        slot->addChild(icon, 5);
        icon->setScale(0.3f);
    }
    if (!egg)
        return slot;

    const std::string element =
        objc::str(at(asMap(at(gd->mobimon(), objc::str(at(monster0, "MicromonName")))), "Element"));
    auto* eggSprite = Sprite::create(nsformat("Egg_%@.png", element));
    if (isBuy)
        eggSprite->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 108.0f : 54.0f));
    else if (lowercase(_mode) == "hatching")
        eggSprite->setPosition(Vec2(slotSize.width * 0.5f, _usingIPad ? 92.0f : 46.0f));
    slot->addChild(eggSprite, 100);
    eggSprite->setScale(0.55f);
    attachBoxToSlotWithData(slot, monster0);
    if (isBuy)
        attachMiniBoxToSlotWithData(slot, monster0);
    return slot;
}

// PORT: -[HatcheryList buttonPressed:]  @ 0x0014557c
void HatcheryList::buttonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag   = static_cast<Node*>(pressed0)->getTag();
    Hatchery* scene = hatcheryScene();

    if (lowercase(_mode) != "den")
    {
        if (lowercase(_mode) == "hatching")
        {
            _selectedIndex = tag;
            loadCursorAtIndex(tag);
            hatcheryTryToHatch();
        }
        else if (lowercase(_mode) == "buy")
        {
            _selectedIndex = tag;
            loadCursorAtIndex(tag);
            shopTryToDisplayBuyDialog(asMap(at(_eggItems, static_cast<size_t>(tag))));
        }
        return;
    }

    auto* gd             = GameData::sharedData();
    ValueVector& storage = storageList();
    if (!_denSwapping)
    {
        // Choosing an empty slot deposits a micromon from the party.
        _selectedIndex = tag;
        loadCursorAtIndex(tag);
        if (!isYesValue(at(entryAt(storage, tag), "EMPTY")))
            return;
        const size_t partyCount = partyList().size();
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        setMenuEnabled(subMenuOf(scene), false);
        if (partyCount < 2)
        {
            if (scene)
            {
                if (partyCount == 1 && gd->boolForSwitch("CanLeaveResearch"))
                    scene->showDialogWithText("Only 1 micromon in party!");
                else
                    scene->showDialogWithText("You don't have any micromon!");
            }
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        setMenuEnabled(backMenuOf(scene), false);
        loadMLinkerForMicromonDeposit();
        Audio::shared().playEffect("UI Select.wav");
        return;
    }

    // Swapping: the chosen slot trades places with the one that was selected.
    if (isYesValue(at(entryAt(storage, tag), "EMPTY")))
    {
        setMenuEnabled(_menu, false);
        setMenuEnabled(_scroller ? _scroller->menu() : nullptr, false);
        if (scene)
            scene->showDialogWithText("You can't swap an empty slot!  ");
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (tag == _selectedIndex)
        return;
    Audio::shared().playEffect("UI Select.wav");
    Node* from = _menu ? _menu->getChildByTag(_selectedIndex) : nullptr;
    Node* to   = _menu ? _menu->getChildByTag(tag) : nullptr;
    if (!from || !to)
        return;
    from->setVisible(true);
    to->setVisible(true);
    // The callback runs from an action of the slot, which refreshAfterSwap removes.
    from->runAction(Sequence::create(MoveTo::create(0.15f, to->getPosition()), CallFunc::create([this, from] {
        from->retain();
        refreshAfterSwap();
        from->autorelease();
    }),
                                     nullptr));
    to->runAction(MoveTo::create(0.15f, from->getPosition()));
    detach(_swapSprite);
    _denSwapping   = false;
    _selectedIndex = tag;

    const size_t fromTag = static_cast<size_t>(from->getTag());
    const size_t toTag   = static_cast<size_t>(to->getTag());
    if (fromTag < storage.size() && toTag < storage.size())
    {
        Value first      = storage[fromTag];
        Value second     = storage[toTag];
        storage[fromTag] = std::move(second);
        storage[toTag]   = std::move(first);
    }
    if (scene && scene->navigation())
        scene->navigation()->resetSubMenuButtons();
}

// PORT: -[HatcheryList refreshAfterSwap]  @ 0x00145f80
void HatcheryList::refreshAfterSwap()
{
    ValueVector& storage = storageList();
    _selectedIndex       = 0;
    if (storage.size() > 1)
        _selectedIndex = 1;
    detach(_cursor);
    detach(_menu);

    // The empty slots below the first one are dropped, one index at a time.
    std::vector<int> empties;
    for (size_t i = 1; i < storage.size(); ++i)
        if (isYesValue(at(asMap(storage[i]), "EMPTY")))
            empties.push_back(static_cast<int>(i));
    for (int index : empties)
        if (index < static_cast<int>(storage.size()))
            storage.erase(storage.begin() + index);

    loadMenu();
    loadScroller();
    refreshMenu();
    loadCursorAtIndex(_selectedIndex);
    setMenuEnabled(subMenuOf(hatcheryScene()), true);
    updateHatchingEggs();
    const int last = numberOfScrollerSteps() - 1;
    _scroller->setIndex(std::min(_lastScrollerIndex, last));
    _scroller->positionCursor();
    refreshMenu();
}

// PORT: -[HatcheryList removeBlackScreen]  @ 0x001463a8
void HatcheryList::removeBlackScreen()
{
    detach(_blackScreen);
}

// PORT: -[HatcheryList attachBoxToSlot:withData:]  @ 0x001463dc
void HatcheryList::attachBoxToSlotWithData(ax::Node* slot0, const ax::ValueMap& data1)
{
    const int k = _usingIPad ? 2 : 1;
    std::string text;
    if (lowercase(_mode) == "hatching")
        text = convertSecondsToCounterString(objc::intValue(at(data1, "HatchCounter")));
    else
        text = nsformat("%d", objc::intValue(at(data1, "Price")));
    if (lowercase(_mode) == "buy")
        text = convertSecondsToCounterString(objc::intValue(at(data1, "HatchCounter")));

    auto* label = Label::createWithBMFont("Karnivore24.fnt", text);
    if (slot0)
    {
        const Size size = slot0->getContentSize();
        label->setPosition(Vec2(size.width * 0.5f + static_cast<float>(8 * k), static_cast<float>(11 * k)));
        slot0->addChild(label, 100);
    }
    label->setScale(0.7f);
    label->setTag(10);
}

// PORT: -[HatcheryList amountOfEmptyStorageSpace]  @ 0x00146620
int HatcheryList::amountOfEmptyStorageSpace()
{
    int amount = 0;
    for (const auto& entry : storageList())
        if (isYesValue(at(asMap(entry), "EMPTY")))
            ++amount;
    return amount;
}

// PORT: -[HatcheryList indexOfLastEmptyStorageSlot]  @ 0x0014675c
// Quirk kept: despite the name, this is the index of the first empty slot (the count when there is none).
int HatcheryList::indexOfLastEmptyStorageSlot()
{
    const ValueVector& storage = storageList();
    int index                  = 0;
    for (const auto& entry : storage)
    {
        if (isYesValue(at(asMap(entry), "EMPTY")))
            break;
        ++index;
    }
    return index;
}

// PORT: -[HatcheryList updateHatchingEggs]  @ 0x00146898
void HatcheryList::updateHatchingEggs()
{
    const ValueVector& storage = storageList();
    if (_menu)
    {
        const auto& slots = _menu->getChildren();
        for (size_t i = 0; i < storage.size(); ++i)
        {
            const ValueMap& entry = asMap(storage[i]);
            if (!isYesValue(at(entry, "EGG")) || static_cast<ssize_t>(i) >= slots.size())
                continue;
            if (auto* label = dynamic_cast<Label*>(slots.at(static_cast<ssize_t>(i))->getChildByTag(10)))
                label->setString(convertSecondsToCounterString(objc::intValue(at(entry, "HatchCounter"))));
        }
    }

    auto* gd = GameData::sharedData();
    if (gd->eggHatched())
    {
        gd->setEggHatched(false);
        Hatchery* scene = hatcheryScene();
        if (scene && scene->messageDialog())
            scene->removeMessageDialog();
        refreshAfterSwap();
    }
}

// PORT: -[HatcheryList convertSecondsToCounterString:]  @ 0x00146b40
std::string HatcheryList::convertSecondsToCounterString(int seconds0)
{
    const int minutes = seconds0 / 60;
    const int hours   = seconds0 / 3600;
    return nsformat("%d:%d:%d", hours, minutes - hours * 60, seconds0 - minutes * 60);
}

// PORT: -[HatcheryList slotImagebaseNameForSlotIndex:]  @ 0x00146bb0
std::string HatcheryList::slotImagebaseNameForSlotIndex(int index0)
{
    const ValueMap& entry = entryAt(storageList(), index0);
    const Value& eggFlag  = at(entry, "EGG");
    if (!isYesValue(eggFlag))
    {
        const bool empty = eggFlag.getType() == Value::Type::NONE && isYesValue(at(entry, "EMPTY"));
        if (lowercase(_mode) != "hatching" && lowercase(_mode) != "buy")
            return empty ? "HatcheryListEmptySlot" : "HatcheryListMicromonSlot";
    }
    return lowercase(_mode) == "buy" ? "HatcheryListBuyEggSlot" : "HatcheryListSlot";
}

// PORT: -[HatcheryList attachMiniBoxToSlot:withData:]  @ 0x00146d8c
void HatcheryList::attachMiniBoxToSlotWithData(ax::Node* slot0, const ax::ValueMap& data1)
{
    const int k      = _usingIPad ? 2 : 1;
    std::string text = convertSecondsToCounterString(objc::intValue(at(data1, "HatchCounter")));
    if (lowercase(_mode) == "buy")
    {
        text       = nsformat("%d", objc::intValue(at(data1, "Price")));
        auto* gold = Sprite::create("General_Gold.png");
        gold->setScale(0.52f);
        gold->setPosition(Vec2(static_cast<float>(45 * k), static_cast<float>(24 * k)));
        if (slot0)
            slot0->addChild(gold, 100);
    }
    auto* label = Label::createWithBMFont("Karnivore24.fnt", text);
    label->setScale(0.7f);
    label->setAnchorPoint(Vec2(0.5f, 0.0f));
    if (slot0)
    {
        const Size size = slot0->getContentSize();
        label->setPosition(Vec2(size.width - static_cast<float>(20 * k), static_cast<float>(18 * k)));
        slot0->addChild(label, 100);
    }
    label->setTag(0x14);
}

// PORT: -[HatcheryList refreshMenu]  @ 0x00147018
void HatcheryList::refreshMenu()
{
    if (!_menu)
        return;
    const auto& slots  = _menu->getChildren();
    const float height = slots.empty() ? 0.0f : slots.at(0)->getContentSize().height;
    const int step     = static_cast<int>(height + (_usingIPad ? 20.0f : 10.0f));
    _menu->setPosition(Vec2(_menu->getPositionX(), static_cast<float>(_scroller->index() * step)));

    for (auto* child : slots)
        child->setVisible(false);
    // Six slots are shown, three to a row, starting at the scroller's row.
    const int first = _scroller->index() * 3;
    int shown       = 0;
    for (ssize_t i = 0; i < slots.size(); ++i)
    {
        if (i >= first && shown < 6)
        {
            slots.at(i)->setVisible(true);
            if (shown > 4)
                break;
            ++shown;
        }
    }
}

// PORT: -[HatcheryList loadCursorAtIndex:]  @ 0x00147258
void HatcheryList::loadCursorAtIndex(int index0)
{
    if (!_menu)
        return;
    const auto& slots = _menu->getChildren();
    if (index0 < 0 || index0 >= slots.size())
        return;
    auto* slot = dynamic_cast<MenuItemImage*>(slots.at(index0));
    if (!slot)
        return;

    if (!_cursor)
    {
        _cursor         = Sprite::create("HatcherySlotCursor.png");
        const Size size = slot->getContentSize();
        _cursor->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    }
    // The cursor moves from the old slot to the new one.
    _cursor->retain();
    _cursor->removeFromParentAndCleanup(true);
    slot->addChild(_cursor, 100);
    _cursor->release();
    if (_denSwapping)
        _cursor->setVisible(false);

    int index = 0;
    for (auto* child : slots)
    {
        if (auto* item = dynamic_cast<MenuItemImage*>(child))
        {
            item->setNormalImage(Sprite::create(nsformat("%@1.png", slotImagebaseNameForSlotIndex(index))));
            item->removeChildByTag(0x4d2, true);
        }
        ++index;
    }
    slot->setNormalImage(Sprite::create(nsformat("%@Selected.png", slotImagebaseNameForSlotIndex(index0))));
    _cursor->setVisible(false);

    // A hand points at the selected slot and bobs sideways.
    auto* hand = Sprite::create("HandCursor.png");
    hand->setAnchorPoint(Vec2(1.0f, 0.0f));
    hand->setTag(0x4d2);
    slot->addChild(hand, 1000);
    const Size size = slot->getContentSize();
    hand->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, size.height * 0.5f - (_usingIPad ? 28.0f : 14.0f)));
    const float travel = _usingIPad ? 14.0f : 7.0f;
    hand->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.4f, Vec2(travel, 0.0f)),
                                                           MoveBy::create(0.4f, Vec2(-travel, 0.0f)), nullptr)));
}

// PORT: -[HatcheryList upButton]  @ 0x00147764
void HatcheryList::upButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    refreshMenu();
    if (!_denSwapping)
        fixCursorPosition();
    _lastScrollerIndex = _scroller->index();
}

// PORT: -[HatcheryList downButton]  @ 0x00147804
void HatcheryList::downButton()
{
    Audio::shared().playEffect("UI Cursor.wav");
    refreshMenu();
    if (!_denSwapping)
        fixCursorPosition();
    _lastScrollerIndex = _scroller->index();
}

// PORT: -[HatcheryList fixCursorPosition]  @ 0x001478a4
// Quirk kept: a selection that lies inside the visible rows is reset to 0.
void HatcheryList::fixCursorPosition()
{
    if (_cursor && _cursor->getParent() && _cursor->getParent()->isVisible())
        return;
    const int first = _scroller->index() * 3;
    if (_selectedIndex < first)
        _selectedIndex = first;
    else if (_selectedIndex > first + 5)
        _selectedIndex = first + 5;
    else
        _selectedIndex = 0;
    loadCursorAtIndex(_selectedIndex);
}

// PORT: -[HatcheryList numberOfScrollerSteps]  @ 0x00147978
int HatcheryList::numberOfScrollerSteps()
{
    const float rows = std::ceil(static_cast<float>(static_cast<double>(_elements) / 3.0)) - 1.0f;
    int steps        = rows >= 1.0f ? static_cast<int>(rows) : 1;
    if (_elements < 7)
        steps = 1;
    return steps;
}

// PORT: -[HatcheryList hatcheryScene]  @ 0x001479d4
Hatchery* HatcheryList::hatcheryScene()
{
    return dynamic_cast<Hatchery*>(getParent());
}

// PORT: -[HatcheryList denStoredMicromon]  @ 0x001479e4
int HatcheryList::denStoredMicromon()
{
    int stored = 0;
    for (const auto& entry : storageList())
        if (!isYesValue(at(asMap(entry), "EMPTY")))
            ++stored;
    return stored;
}

}  // namespace mm
