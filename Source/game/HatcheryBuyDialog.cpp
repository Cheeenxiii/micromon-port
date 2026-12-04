#include "game/HatcheryBuyDialog.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryBuyDialog initWithData:andCurrency:]  @ 0x001492f4
bool HatcheryBuyDialog::initWithDataAndCurrency(const ax::ValueMap& data0, int currency1)
{
    if (!ax::Node::init())
        return false;
    _data     = data0;
    _currency = currency1;
    loadBackground();
    loadLabels();
    loadMenu();

    // The dialog has no parent yet, so (as in the original) the walk up to the Hatchery finds nothing here.
    if (auto* list = getParent())
        if (auto* hatchery = dynamic_cast<Hatchery*>(list->getParent()))
            if (auto* backMenu = hatchery->navigation() ? hatchery->navigation()->backMenu() : nullptr)
                if (auto* item = dynamic_cast<ax::MenuItem*>(backMenu->getChildByTag(99)))
                    item->setEnabled(false);
    return true;
}

// PORT: -[HatcheryBuyDialog loadBackground]  @ 0x001493f0
void HatcheryBuyDialog::loadBackground()
{
    auto* blackScreen = Sprite::create("BlackScreen.png");
    blackScreen->setPosition(Vec2(240.0f, 160.0f));
    blackScreen->setOpacity(170);
    addChild(blackScreen, 0);

    _background = Sprite::create("HatcheryBuyDialog.png");
    _background->setPosition(Vec2(240.0f, 170.0f));
    addChild(_background, 1);

    // The egg shows the element of the micromon inside.
    const std::string micromonName = at(_data, "MicromonName").asString();
    const std::string element = at(asMap(at(GameData::sharedData()->mobimon(), micromonName)), "Element").asString();
    auto* egg                 = Sprite::create(nsformat("Egg_%@.png", element));
    egg->setPosition(Vec2(43.0f, 54.0f));
    egg->setScale(0.8f);
    _background->addChild(egg, 1000);
}

// PORT: -[HatcheryBuyDialog loadLabels]  @ 0x001495bc
void HatcheryBuyDialog::loadLabels()
{
    _quantity      = 1;
    _quantityLabel = Label::createWithBMFont("Karnivore24.fnt", "1");
    _priceLabel    = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", getCurrentPrice()));
    _quantityLabel->setPosition(Vec2(128.0f, 21.0f));
    _priceLabel->setPosition(Vec2(240.0f, 21.0f));
    _background->addChild(_quantityLabel, 0);
    _background->addChild(_priceLabel, 0);

    auto* goldIcon = Sprite::create("General_Gold.png");
    goldIcon->setScale(0.7f);
    goldIcon->setPosition(Vec2(187.0f, 20.0f));
    _background->addChild(goldIcon, 100);
}

// PORT: -[HatcheryBuyDialog loadMenu]  @ 0x00149750
void HatcheryBuyDialog::loadMenu()
{
    auto* menu = Menu::create();
    menu->setPosition(Vec2::ZERO);
    _background->addChild(menu, 100);

    // The two arrows share one handler and are told apart by their tags (1 = less, 2 = more).
    auto* lessItem =
        MenuItemImage::create("HatcheryBuyDialogArrow1.png", "HatcheryBuyDialogArrow2.png",
                              [this](ax::Object* sender) { buttonPressed(static_cast<ax::Node*>(sender)); });
    lessItem->setPosition(Vec2(90.0f, 20.0f));
    menu->addChild(lessItem);

    auto* moreItem =
        MenuItemImage::create("HatcheryBuyDialogArrow1.png", "HatcheryBuyDialogArrow2.png",
                              [this](ax::Object* sender) { buttonPressed(static_cast<ax::Node*>(sender)); });
    moreItem->setPosition(Vec2(165.0f, 20.0f));
    moreItem->setRotation(180.0f);
    menu->addChild(moreItem);
    lessItem->setTag(1);
    moreItem->setTag(2);

    auto* buyItem = MenuItemImage::create("HatcheryBuyDialogBuy1.png", "HatcheryBuyDialogBuy2.png",
                                          [this](ax::Object*) { buyButtonPressed(); });
    buyItem->setPosition(Vec2(245.0f, -20.0f));
    menu->addChild(buyItem, 100);

    auto* cancelItem = MenuItemImage::create("HatcheryBuyDialogCancel1.png", "HatcheryBuyDialogCancel2.png",
                                             [this](ax::Object*) { cancelButtonPressed(); });
    cancelItem->setPosition(Vec2(135.0f, -20.0f));
    menu->addChild(cancelItem, 100);
}

// PORT: -[HatcheryBuyDialog getCurrentPrice]  @ 0x00149974
int HatcheryBuyDialog::getCurrentPrice()
{
    return _quantity * at(_data, "Price").asInt();
}

// PORT: -[HatcheryBuyDialog buttonPressed:]  @ 0x001499c4
void HatcheryBuyDialog::buttonPressed(ax::Node* pressed0)
{
    int change;
    if (pressed0->getTag() == 1)
        change = (_quantity > 1) ? -1 : 0;
    else
        change = 1;
    _quantity += change;
    // The player cannot raise the quantity beyond what the currency pays for.
    if (_currency < getCurrentPrice())
        _quantity -= 1;
    _priceLabel->setString(nsformat("%d", getCurrentPrice()));
    _quantityLabel->setString(nsformat("%d", _quantity));
}

// PORT: -[HatcheryBuyDialog buyButtonPressed]  @ 0x00149ad4
void HatcheryBuyDialog::buyButtonPressed()
{
    auto* gd               = GameData::sharedData();
    const std::string name = at(_data, "Name").asString();
    auto entry             = gd->itemsData().find(name);
    if (entry != gd->itemsData().end() && entry->second.getType() == ax::Value::Type::MAP)
    {
        ax::ValueMap& itemEntry = entry->second.asValueMap();
        itemEntry["Amount"]     = ax::Value(_quantity + at(itemEntry, "Amount").asInt());
    }
    gd->setGold(_currency - getCurrentPrice());
    if (auto* list = dynamic_cast<HatcheryList*>(getParent()))
        list->shopEggsBought();
}

// PORT: -[HatcheryBuyDialog cancelButtonPressed]  @ 0x00149cc4
void HatcheryBuyDialog::cancelButtonPressed()
{
    auto* list       = getParent();
    auto* hatchery   = list ? dynamic_cast<Hatchery*>(list->getParent()) : nullptr;
    auto* navigation = hatchery ? hatchery->navigation() : nullptr;
    if (!navigation)
        return;
    if (auto* backMenu = navigation->backMenu())
        if (auto* item = dynamic_cast<ax::MenuItem*>(backMenu->getChildByTag(99)))
            item->setEnabled(true);
    auto* closeButton = ax::Node::create();
    closeButton->setTag(99);
    navigation->buttonPressed(closeButton);
}

}  // namespace mm
