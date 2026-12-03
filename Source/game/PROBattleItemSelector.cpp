#include "game/PROBattleItemSelector.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 1)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    else if (n == 6)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[PROBattleItemSelector init]  @ 0x0014fd6c
bool PROBattleItemSelector::init()
{
    if (!ax::Layer::init())
        return false;
    _chosenIndex = 0;
    _usingIPad   = GameData::sharedData()->ipad();
    loadItemsToDisplay();
    loadBackground();
    loadScroller();
    loadSlots();
    return true;
}

// PORT: -[PROBattleItemSelector loadItemsToDisplay]  @ 0x0014fe34
void PROBattleItemSelector::loadItemsToDisplay()
{
    // Consumables that can be used in battle and that the player still owns.
    _itemsToDisplay.clear();
    for (const auto& entry : GameData::sharedData()->itemsData())
    {
        const ValueMap& item = asMap(entry.second);
        if (objc::str(at(item, "Category")) == "Consumable" && objc::intValue(at(item, "BattleUsable")) == 1 &&
            objc::intValue(at(item, "Amount")) > 0)
            _itemsToDisplay.push_back(at(item, "Name"));
    }
}

// PORT: -[PROBattleItemSelector loadBackground]  @ 0x0015001c
void PROBattleItemSelector::loadBackground()
{
    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(6);
    _background = Sprite::create("PROBattleItemSelectorBox.png");
    if (lowQuality)
        setAlphaFormat(7);
    _background->setAnchorPoint(Vec2(1.0f, 0.0f));
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _background->setPosition(Vec2(winSize().width - scale * 5.0f, scale * 70.0f));
    addChild(_background, 0);
}

// PORT: -[PROBattleItemSelector loadSlots]  @ 0x001501b8
void PROBattleItemSelector::loadSlots()
{
    if (!_slotsMenu)
    {
        _slotsMenu = Menu::create();
        _slotsMenu->setPosition(Vec2::ZERO);
        _background->addChild(_slotsMenu, 0);
    }
    else
    {
        _slotsMenu->removeAllChildrenWithCleanup(true);
    }

    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    const int first       = _scroller->index() * 3;
    // The grid is 3 columns by 4 rows; the scroller moves it by whole rows.
    for (int row = 0; row < 4; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            const int index = first + row * 3 + column;
            if (static_cast<int>(_itemsToDisplay.size()) <= index)
                return;

            if (lowQuality)
                setAlphaFormat(1);
            auto* slot = MenuItemImage::create("PROBattleItemSlot1.png", "PROBattleItemSlot2.png",
                                               [this](ax::Object* sender) { slotPressed(sender); });
            if (lowQuality)
                setAlphaFormat(7);
            slot->setAnchorPoint(Vec2(0.0f, 1.0f));

            const Size slotSize = slot->getContentSize();
            const float x       = (_usingIPad ? 14.0f : 7.0f) +
                            static_cast<float>(column) * (slotSize.width + (_usingIPad ? 8.0f : 4.0f));
            const float y = (_background->getContentSize().height - (_usingIPad ? 36.0f : 18.0f)) -
                            static_cast<float>(row) * slotSize.height;
            slot->setPosition(Vec2(x, y));
            _slotsMenu->addChild(slot, 0);
            slot->setTag(index);

            const std::string name = _itemsToDisplay[static_cast<size_t>(index)].asString();
            const ValueMap& item   = asMap(at(GameData::sharedData()->itemsData(), name));

            auto* icon = Sprite::create(objc::str(at(item, "Icon")));
            icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
            slot->addChild(icon, 0);

            auto* amountBox = Sprite::create("PROBattleItemSlotAmountBox.png");
            amountBox->setAnchorPoint(Vec2(1.0f, 0.0f));
            const float inset = _usingIPad ? 6.0f : 3.0f;
            amountBox->setPosition(Vec2(slotSize.width - inset, inset));
            slot->addChild(amountBox, 0);

            auto* amount =
                Label::createWithBMFont("Karnivore24.fnt", nsformat("x%d", objc::intValue(at(item, "Amount"))));
            amount->setScale(0.6f);
            amount->setAnchorPoint(Vec2(1.0f, 0.0f));
            amount->setPosition(Vec2(amountBox->getContentSize().width - inset, inset));
            amountBox->addChild(amount, 0);
        }
    }
}

// PORT: -[PROBattleItemSelector loadScroller]  @ 0x00150830
void PROBattleItemSelector::loadScroller()
{
    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(6);
    if (_scroller)
    {
        _scroller->removeFromParentAndCleanup(true);
        _scroller = nullptr;
    }
    _scroller = mm::create<PROVerticalScroller>();
    // TODO_PORT: -[PROVerticalScroller loadGraphicsWithBar:andButton:andCursor:] with "General_ScrollerBG.png",
    // "General_ScrollerArrowUp" and "General_ScrollerCursor.png" once its signature takes strings.
    TODO_PORT();
    _scroller->loadDataWithHeightAndElementsAndIndex(_usingIPad ? 216.0f : 108.0f, numberOfScrollerSteps(), 0);
    _background->addChild(_scroller, 10);
    const Size size = _background->getContentSize();
    _scroller->setPosition(Vec2(size.width - (_usingIPad ? 60.0f : 30.0f), size.height * 0.5f));
    if (lowQuality)
        setAlphaFormat(7);
}

// PORT: -[PROBattleItemSelector loadSelectionBoxOnSlot:]  @ 0x00150a60
void PROBattleItemSelector::loadSelectionBoxOnSlot(ax::Node* slot0)
{
    if (_selectionBox)
    {
        _selectionBox->removeFromParentAndCleanup(true);
        _selectionBox = nullptr;
    }
    _selectionBox = Sprite::create("PROBattleItemSlotSelectionBox.png");
    // Slots are anchored at their top left, so the box goes to the slot's centre.
    const Vec2 menuPosition = _slotsMenu->getPosition();
    const Vec2 slotPosition = slot0->getPosition();
    const Size slotSize     = slot0->getContentSize();
    _selectionBox->setPosition(Vec2(menuPosition.x + slotPosition.x + slotSize.width * 0.5f,
                                    menuPosition.y + slotPosition.y - slotSize.height * 0.5f));
    _background->addChild(_selectionBox, 10000);
}

// PORT: -[PROBattleItemSelector slotPressed:]  @ 0x00150c38
void PROBattleItemSelector::slotPressed(ax::Object* pressed0)
{
    auto* slot = static_cast<Node*>(pressed0);
    Audio::shared().playEffect("UI Cursor.wav");

    auto* menu  = dynamic_cast<PROBattleMenu*>(getParent());
    auto* scene = menu ? dynamic_cast<PROBattleScene*>(menu->getParent()) : nullptr;
    if (scene && scene->tutorial())
    {
        // The tutorial only lets the player pick the item it is currently explaining.
        const int step           = scene->tutorial()->step();
        const std::string chosen = lowercase(_itemsToDisplay[static_cast<size_t>(slot->getTag())].asString());
        if (step == 0x13)
        {
            if (chosen != "potion")
            {
                Audio::shared().playEffect("UI Error.wav");
                return;
            }
        }
        else if (step == 0x17)
        {
            if (chosen != "standard chip")
            {
                Audio::shared().playEffect("UI Error.wav");
                return;
            }
            scene->tutorial()->killLastSprite();
        }
    }

    loadSelectionBoxOnSlot(slot);
    // The menus stay locked until the item has been used.
    GameData::sharedData()->setMenuToEnabledValue(_slotsMenu, false);
    GameData::sharedData()->setMenuToEnabledValue(_scroller->menu(), false);
    GameData::sharedData()->setMenuToEnabledValue(menu ? menu->getPrimaryMenu() : nullptr, false);
    _chosenIndex = slot->getTag();
    schedule([this](float) { tryToUseCurrentItem(); }, 0.25f, "tryToUseCurrentItem");
}

// PORT: -[PROBattleItemSelector numberOfScrollerSteps]  @ 0x00150f30
int PROBattleItemSelector::numberOfScrollerSteps()
{
    // The grid shows 12 items; every further row of three adds one scroll step.
    const int count = static_cast<int>(_itemsToDisplay.size());
    if (count < 13 || count == 12)
        return 1;
    int steps = 1;
    for (int i = 0; i < count - 12; ++i)
    {
        if (i % 3 == 0)
            ++steps;
    }
    return steps;
}

// PORT: -[PROBattleItemSelector upButton]  @ 0x00150fac
void PROBattleItemSelector::upButton()
{
    loadSlots();
}

// PORT: -[PROBattleItemSelector downButton]  @ 0x00150fbc
void PROBattleItemSelector::downButton()
{
    loadSlots();
}

// PORT: -[PROBattleItemSelector tryToUseCurrentItem]  @ 0x00150fcc
void PROBattleItemSelector::tryToUseCurrentItem()
{
    unschedule("tryToUseCurrentItem");
    if (auto* menu = dynamic_cast<PROBattleMenu*>(getParent()))
        menu->itemChosen(_itemsToDisplay[static_cast<size_t>(_chosenIndex)].asString());
}

}  // namespace mm
