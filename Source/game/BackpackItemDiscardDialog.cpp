#include "game/BackpackItemDiscardDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Menu item tags of the two arrows.
constexpr int kLeftArrowTag  = 10;
constexpr int kRightArrowTag = 0x14;

const ValueMap& itemInfo(const std::string& name)
{
    return asMap(at(GameData::sharedData()->itemsData(), name));
}
}  // namespace

// PORT: -[BackpackItemDiscardDialog initWithItem:]  @ 0x00136274
bool BackpackItemDiscardDialog::initWithItem(const std::string& item0)
{
    if (!ax::Node::init())
        return false;
    _item              = item0;
    _quantityToDiscard = 1;
    _usingIPad         = GameData::sharedData()->ipad();
    calculateMaxQuantityToDiscardValue();
    loadDialogWindow();
    loadItemIcon();
    loadItemQuantityToDiscard();
    loadActionButtons();
    updateArrows();
    return true;
}

// PORT: -[BackpackItemDiscardDialog onEnter]  @ 0x00136370
void BackpackItemDiscardDialog::onEnter()
{
    ax::Node::onEnter();
    const float s = _usingIPad ? 2.0f : 1.0f;
    const Vec2 p  = getPosition();
    setPosition(Vec2(p.x - 8.0f * s, p.y + 21.0f * s));
}

// PORT: -[BackpackItemDiscardDialog calculateMaxQuantityToDiscardValue]  @ 0x0013646c
void BackpackItemDiscardDialog::calculateMaxQuantityToDiscardValue()
{
    _maxQuantity = objc::intValue(at(itemInfo(_item), "Amount"));
}

// PORT: -[BackpackItemDiscardDialog loadDialogWindow]  @ 0x001364f0
void BackpackItemDiscardDialog::loadDialogWindow()
{
    _dialog = Sprite::create("BackpackItemDiscardDialogNew.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_dialog, 0);
}

// PORT: -[BackpackItemDiscardDialog loadItemIcon]  @ 0x001365f4
void BackpackItemDiscardDialog::loadItemIcon()
{
    auto* icon = Sprite::create(at(itemInfo(_item), "Icon").asString());
    icon->setAnchorPoint(Vec2(0.5f, 0.5f));
    const float s = _usingIPad ? 2.0f : 1.0f;
    icon->setPosition(Vec2(43.0f * s, 54.0f * s));
    _dialog->addChild(icon, 0);
}

// PORT: -[BackpackItemDiscardDialog loadItemName]  @ 0x00136700
void BackpackItemDiscardDialog::loadItemName()
{
    auto* name = Label::createWithBMFont("KarnivoreBlack22.fnt", at(itemInfo(_item), "Name").asString());
    name->setAnchorPoint(Vec2(0.0f, 0.5f));
    name->setPosition(
        Vec2(_usingIPad ? 30.0f : 15.0f, _dialog->getContentSize().height - (_usingIPad ? 140.0f : 70.0f)));
    name->setColor(Color3B(0, 0, 0));
    _dialog->addChild(name, 0);
}

// PORT: -[BackpackItemDiscardDialog loadItemDescription]  @ 0x00136870
void BackpackItemDiscardDialog::loadItemDescription()
{
    // The original used Arial 11.5; the port has no system fonts, so the game's TTF stands in.
    auto* description = Label::createWithTTF(at(itemInfo(_item), "Description").asString(), "KKK.ttf", 11.5f);
    description->setAnchorPoint(Vec2(0.0f, 0.5f));
    description->setPosition(
        Vec2(_usingIPad ? 30.0f : 15.0f, _dialog->getContentSize().height - (_usingIPad ? 180.0f : 90.0f)));
    description->setColor(Color3B(0, 0, 0));
    _dialog->addChild(description, 0);
}

// PORT: -[BackpackItemDiscardDialog loadItemQuantity]  @ 0x001369e8
void BackpackItemDiscardDialog::loadItemQuantity()
{
    auto* quantity = Label::createWithBMFont("Karnivore24.fnt",
                                             nsformat("Quantity: %d", objc::intValue(at(itemInfo(_item), "Amount"))));
    quantity->setAnchorPoint(Vec2(0.0f, 0.5f));
    quantity->setScale(0.6f);
    quantity->setPosition(
        Vec2(_usingIPad ? 64.0f : 32.0f, _dialog->getContentSize().height - (_usingIPad ? 320.0f : 160.0f)));
    _dialog->addChild(quantity, 0);
}

// PORT: -[BackpackItemDiscardDialog loadItemQuantityToDiscard]  @ 0x00136b98
void BackpackItemDiscardDialog::loadItemQuantityToDiscard()
{
    _itemsToDiscardLabel = Label::createWithBMFont("Karnivore24.fnt", "1");
    const int s          = _usingIPad ? 2 : 1;
    _itemsToDiscardLabel->setPosition(
        Vec2(_dialog->getContentSize().width * 0.5f + static_cast<float>(s * 0x1c), static_cast<float>(s * 0x13)));
    _itemsToDiscardLabel->setScale(0.85f);
    _dialog->addChild(_itemsToDiscardLabel, 100);
}

// PORT: -[BackpackItemDiscardDialog loadActionButtons]  @ 0x00136cac
void BackpackItemDiscardDialog::loadActionButtons()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _dialog->addChild(_menu, 0);
    loadArrowButton("left");
    loadArrowButton("right");
    loadDiscardButton();
    loadCancelButton();
}

// PORT: -[BackpackItemDiscardDialog loadArrowButton:]  @ 0x00136d7c
void BackpackItemDiscardDialog::loadArrowButton(const std::string& button0)
{
    const std::string which = lowercase(button0);
    auto* arrow             = MenuItemImage::create("HatcheryBuyDialogArrow1.png", "HatcheryBuyDialogArrow2.png",
                                                    [this](ax::Object* sender) { arrowButtonPressed(sender); });
    const float s           = _usingIPad ? 2.0f : 1.0f;
    const float half_w      = _dialog->getContentSize().width * 0.5f;
    float x;
    int tag;
    if (which == "right")
    {
        arrow->setRotation(180.0f);
        x   = half_w + 0x49 * s;
        tag = kRightArrowTag;
    }
    else
    {
        x   = half_w - 17.0f * s;
        tag = kLeftArrowTag;
    }
    arrow->setPosition(Vec2(x, 0x16 * s));
    arrow->setTag(tag);
    _menu->addChild(arrow, 0);
}

// PORT: -[BackpackItemDiscardDialog loadDiscardButton]  @ 0x00136f48
void BackpackItemDiscardDialog::loadDiscardButton()
{
    auto* discard = MenuItemImage::create("HatcheryBuyDialogBuy1.png", "HatcheryBuyDialogBuy2.png",
                                          [this](ax::Object* sender) { discardButtonPressed(sender); });
    const float s = _usingIPad ? 2.0f : 1.0f;
    discard->setPosition(Vec2(0xeb * s, -16.0f * s));
    _menu->addChild(discard, 0);
}

// PORT: -[BackpackItemDiscardDialog loadCancelButton]  @ 0x00137014
void BackpackItemDiscardDialog::loadCancelButton()
{
    auto* cancel  = MenuItemImage::create("HatcheryBuyDialogCancel1.png", "HatcheryBuyDialogCancel2.png",
                                          [this](ax::Object* sender) { cancelButtonPressed(sender); });
    const float s = _usingIPad ? 2.0f : 1.0f;
    cancel->setPosition(Vec2(130.0f * s, -16.0f * s));
    _menu->addChild(cancel, 0);
}

// PORT: -[BackpackItemDiscardDialog arrowButtonPressed:]  @ 0x001370e0
void BackpackItemDiscardDialog::arrowButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (tag == kLeftArrowTag)
        _quantityToDiscard -= 1;
    else if (tag == kRightArrowTag)
        _quantityToDiscard += 1;
    _itemsToDiscardLabel->setString(nsformat("%d", _quantityToDiscard));
    updateArrows();
}

// PORT: -[BackpackItemDiscardDialog discardButtonPressed:]  @ 0x001371c8
void BackpackItemDiscardDialog::discardButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto& items = GameData::sharedData()->itemsData();
    auto it     = items.find(_item);
    if (it != items.end() && it->second.getType() == Value::Type::MAP)
        it->second.asValueMap()["Amount"] = Value(_maxQuantity - _quantityToDiscard);
    if (auto* dialog = dynamic_cast<BackpackItemDialog*>(getParent()))
        dialog->discardDialogDiscarded();
}

// PORT: -[BackpackItemDiscardDialog cancelButtonPressed:]  @ 0x001372dc
void BackpackItemDiscardDialog::cancelButtonPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Back.wav");
    if (auto* dialog = dynamic_cast<BackpackItemDialog*>(getParent()))
        dialog->discardDialogCancel();
}

// PORT: -[BackpackItemDiscardDialog updateArrows]  @ 0x00137340
void BackpackItemDiscardDialog::updateArrows()
{
    auto* left  = static_cast<ax::MenuItem*>(_menu->getChildByTag(kLeftArrowTag));
    auto* right = static_cast<ax::MenuItem*>(_menu->getChildByTag(kRightArrowTag));
    left->setEnabled(_quantityToDiscard > 1);
    right->setEnabled(_quantityToDiscard < _maxQuantity);
}

}  // namespace mm
