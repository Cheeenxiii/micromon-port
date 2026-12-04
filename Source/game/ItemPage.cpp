#include "game/ItemPage.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 1)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// Tag of the hand cursor shown on the selected slot.
constexpr int kCursorTag = 0x4d2;

// Marks a slot as selected and adds the bobbing hand cursor to it.
void selectSlot(ax::MenuItemImage* slot, bool usingIPad)
{
    slot->setNormalImage(Sprite::create("BackpackItemSlotSelected.png"));
    auto* cursor = Sprite::create("HandCursor.png");
    cursor->setAnchorPoint(Vec2(1.0f, 0.0f));
    cursor->setTag(kCursorTag);
    slot->addChild(cursor, 1000);
    const Size size = slot->getContentSize();
    cursor->setPosition(Vec2(usingIPad ? 8.0f : 4.0f, size.height * 0.5f - (usingIPad ? 20.0f : 10.0f)));
    const float dx = usingIPad ? 14.0f : 7.0f;
    cursor->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.4f, Vec2(dx, 0.0f)), MoveBy::create(0.4f, Vec2(-dx, 0.0f)), nullptr)));
}
}  // namespace

// PORT: -[ItemPage initWithItems:]  @ 0x0012ed34
bool ItemPage::initWithItems(const ax::ValueVector& items0)
{
    if (!Node::init())
        return false;
    _selectedItem   = 0;
    _usingIPad      = GameData::sharedData()->ipad();
    _itemsToDisplay = items0;
    loadBackground();
    loadItems();
    loadArrowsMenu();
    return true;
}

// PORT: -[ItemPage loadBackground]  @ 0x0012ee0c
void ItemPage::loadBackground()
{
    _background = Sprite::create("ItemPageBackground.png");
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[ItemPage loadItems]  @ 0x0012ee84
void ItemPage::loadItems()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _background->addChild(_menu, 0);

    // Up to 3 rows of 4 slots, filled in order.
    const int scale = _usingIPad ? 2 : 1;
    const int count = static_cast<int>(_itemsToDisplay.size());
    int first       = 0;
    for (int row = 0; row < 3 && first < count; ++row)
    {
        int col = 0;
        do
        {
            const int index = first + col;
            auto* button    = itemButtonForItemWithTag(_itemsToDisplay[index].asString(), index);
            const Size size = button->getContentSize();
            const float x   = (_usingIPad ? 164.0f : 82.0f) + col * (size.width + 8 * scale);
            const float y   = 193 * scale - row * (size.height + (_usingIPad ? 20.0f : 10.0f));
            button->setPosition(Vec2(x, y));
            _menu->addChild(button, 0);
            ++col;
        } while (first + col < count && col < 4);
        first += col;
    }

    if (!_itemsToDisplay.empty())
        selectSlot(static_cast<MenuItemImage*>(_menu->getChildByTag(_selectedItem)), _usingIPad);
}

// PORT: -[ItemPage loadArrowsMenu]  @ 0x0012f2fc
void ItemPage::loadArrowsMenu()
{
    _arrowsMenu = Menu::create();
    _arrowsMenu->setPosition(Vec2::ZERO);
    _background->addChild(_arrowsMenu, 0);

    _rightArrow = MenuItemImage::create("BackpackPageArrow1.png", "BackpackPageArrow2.png",
                                        [this](ax::Object*) { rightArrowPressed(); });
    _leftArrow  = MenuItemImage::create("BackpackPageArrow1.png", "BackpackPageArrow2.png",
                                        [this](ax::Object*) { leftArrowPressed(); });
    _rightArrow->setRotation(180.0f);
    const float s = _usingIPad ? 2.0f : 1.0f;
    _rightArrow->setPosition(Vec2(335.0f * s, 127.0f * s));
    _leftArrow->setPosition(Vec2(25.0f * s, 127.0f * s));
    _arrowsMenu->addChild(_rightArrow, 0);
    _arrowsMenu->addChild(_leftArrow, 0);
    _leftArrow->setTag(1);
    _rightArrow->setTag(2);
}

// PORT: -[ItemPage buttonPressed:]  @ 0x0012f4ec
void ItemPage::buttonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag          = static_cast<ax::Node*>(pressed0)->getTag();
    auto* backpack         = dynamic_cast<Backpack*>(backpackScene());
    const std::string name = _itemsToDisplay[tag].asString();
    if (_selectedItem == tag)
    {
        backpack->itemConfirmed(name);
        return;
    }

    // Move the selection from the previous slot to the pressed one.
    auto* previous = static_cast<MenuItemImage*>(_menu->getChildByTag(_selectedItem));
    previous->setNormalImage(Sprite::create("BackpackItemSlot1.png"));
    previous->removeChildByTag(kCursorTag, true);
    _selectedItem = tag;
    selectSlot(static_cast<MenuItemImage*>(_menu->getChildByTag(tag)), _usingIPad);
    backpack->itemSelected(name);
}

// PORT: -[ItemPage rightArrowPressed]  @ 0x0012f878
void ItemPage::rightArrowPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    dynamic_cast<Backpack*>(getParent())->arrowButtonPressed(_rightArrow);
}

// PORT: -[ItemPage leftArrowPressed]  @ 0x0012f8e8
void ItemPage::leftArrowPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    dynamic_cast<Backpack*>(getParent())->arrowButtonPressed(_leftArrow);
}

// PORT: -[ItemPage itemButtonForItem:withTag:]  @ 0x0012f958
ax::MenuItemImage* ItemPage::itemButtonForItemWithTag(const std::string& item0, int tag1)
{
    const ValueMap& info   = asMap(at(GameData::sharedData()->itemsData(), item0));
    const std::string icon = at(info, "Icon").asString();
    const int amount       = objc::intValue(at(info, "Amount"));

    const bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        setAlphaFormat(1);
    auto* button = MenuItemImage::create("BackpackItemSlot1.png", "BackpackItemSlot2.png",
                                         [this](ax::Object* o) { buttonPressed(o); });
    if (low)
        setAlphaFormat(7);
    button->setPosition(Vec2::ZERO);

    const Size size  = button->getContentSize();
    auto* iconSprite = Sprite::create(icon);
    iconSprite->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    button->addChild(iconSprite, 1);

    const float s = _usingIPad ? 2.0f : 1.0f;
    auto* box     = Sprite::create("BackpackItemSlotAmountBox.png");
    box->setAnchorPoint(Vec2(1.0f, 0.0f));
    box->setPosition(Vec2(size.width - 3 * s, 4 * s));
    button->addChild(box, 10);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("x%d", amount));
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(_usingIPad ? 4.0f : 2.0f, _usingIPad ? 4.0f : 2.0f));
    box->addChild(label, 0);
    label->setScale(0.7f);
    button->setTag(tag1);
    return button;
}

// PORT: -[ItemPage setMenuActive:]  @ 0x0012fcd0
void ItemPage::setMenuActive(bool active0)
{
    GameData::sharedData()->setMenuToEnabledValue(_menu, active0);
}

// PORT: -[ItemPage backpackScene]  @ 0x0012fd18
ax::Node* ItemPage::backpackScene()
{
    return getParent();
}

// PORT: -[ItemPage getFirstItemName]  @ 0x0012fd28
std::string ItemPage::getFirstItemName()
{
    if (_itemsToDisplay.empty())
        return {};
    return _itemsToDisplay[0].asString();
}

// PORT: -[ItemPage getCurrentItemName]  @ 0x0012fd6c
std::string ItemPage::getCurrentItemName()
{
    if (_itemsToDisplay.empty())
        return {};
    return _itemsToDisplay[_selectedItem].asString();
}

// PORT: -[ItemPage getRightArrow]  @ 0x0012fdbc
ax::Object* ItemPage::getRightArrow()
{
    return _rightArrow;
}

// PORT: -[ItemPage getLeftArrow]  @ 0x0012fdcc
ax::Object* ItemPage::getLeftArrow()
{
    return _leftArrow;
}

}  // namespace mm
