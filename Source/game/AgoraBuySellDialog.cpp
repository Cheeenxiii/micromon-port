#include "game/AgoraBuySellDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The item table's entry for the dialog's item (the stock count lives there).
ValueMap* itemEntry(const ValueMap& data)
{
    auto& items = GameData::sharedData()->itemsData();
    auto it     = items.find(at(data, "Name").asString());
    if (it == items.end() || it->second.getType() != Value::Type::MAP)
        return nullptr;
    return &it->second.asValueMap();
}

int amountOf(const ValueMap& data)
{
    const ValueMap* entry = itemEntry(data);
    return entry ? objc::intValue(at(*entry, "Amount")) : 0;
}
}  // namespace

// PORT: -[AgoraBuySellDialog initWithData:andCurrency:andMode:]  @ 0x0014ccec
bool AgoraBuySellDialog::initWithDataAndCurrencyAndMode(const ax::ValueMap& data0,
                                                        int currency1,
                                                        const std::string& mode2)
{
    if (!ax::Node::init())
        return false;
    _data      = data0;
    _mode      = mode2;
    _currency  = currency1;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadLabels();
    loadMenu();
    return true;
}

// PORT: -[AgoraBuySellDialog onEnter]  @ 0x0014cde0
void AgoraBuySellDialog::onEnter()
{
    ax::Node::onEnter();
    // The shop's own buttons are locked while the dialog is open.
    auto* viewer = getParent();
    auto* agora  = viewer ? dynamic_cast<Agora*>(viewer->getParent()) : nullptr;
    if (!agora)
        return;
    if (auto* back = agora->getBackButton())
        back->setEnabled(false);
    if (auto* currency = agora->getCurrencyView())
        currency->deactivate();
    auto* buy  = agora->getBuyButton();
    auto* sell = agora->getSellButton();
    if (sell)
        sell->setEnabled(false);
    if (buy)
        buy->setEnabled(false);
}

// PORT: -[AgoraBuySellDialog loadBackground]  @ 0x0014ceac
void AgoraBuySellDialog::loadBackground()
{
    // Darkens the shop behind the dialog.
    auto* shade = Sprite::create("BlackScreen.png");
    shade->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(shade, 0);
    shade->setOpacity(180);

    _background = Sprite::create("AgoraBuyDialog.png");
    _background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f + (_usingIPad ? 50.0f : 25.0f)));
    addChild(_background, 1);
}

// PORT: -[AgoraBuySellDialog loadLabels]  @ 0x0014d09c
void AgoraBuySellDialog::loadLabels()
{
    _quantity      = 1;
    _quantityLabel = Label::createWithBMFont("Karnivore24.fnt", "1");
    _priceLabel    = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", getCurrentPrice()));
    const float k  = _usingIPad ? 2.0f : 1.0f;
    _quantityLabel->setPosition(Vec2(130.0f * k, 19.0f * k));
    _priceLabel->setPosition(Vec2(240.0f * k, 21.0f * k));
    _background->addChild(_quantityLabel, 0);
    _background->addChild(_priceLabel, 0);

    auto* icon = Sprite::create(at(_data, "Icon").asString());
    icon->setPosition(Vec2(43.0f * k, 52.0f * k));
    _background->addChild(icon, 100);

    auto* gold = Sprite::create("General_Gold.png");
    gold->setPosition(Vec2(189.0f * k, 21.0f * k));
    gold->setScale(1.0f);
    _background->addChild(gold, 100);
}

// PORT: -[AgoraBuySellDialog loadMenu]  @ 0x0014d344
void AgoraBuySellDialog::loadMenu()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _background->addChild(_menu, 100);
    const float k = _usingIPad ? 2.0f : 1.0f;

    // The two arrows raise and lower the quantity.
    auto* more = MenuItemImage::create("AgoraBuyDialogArrow1.png", "AgoraBuyDialogArrow2.png",
                                       [this](ax::Object* sender) { buttonPressed(sender); });
    more->setPosition(Vec2(92.0f * k, 21.0f * k));
    _menu->addChild(more);

    auto* less = MenuItemImage::create("AgoraBuyDialogArrow1.png", "AgoraBuyDialogArrow2.png",
                                       [this](ax::Object* sender) { buttonPressed(sender); });
    less->setPosition(Vec2(165.0f * k, 21.0f * k));
    less->setRotation(180.0f);
    _menu->addChild(less);
    more->setTag(1);
    less->setTag(2);

    auto* buy = MenuItemImage::create("AgoraBuyDialogBuy1.png", "AgoraBuyDialogBuy2.png",
                                      [this](ax::Object*) { buyButtonPressed(); });
    buy->setPosition(Vec2(237.0f * k, -15.0f * k));
    _menu->addChild(buy, 100);

    auto* cancel = MenuItemImage::create("AgoraBuyDialogCancel1.png", "AgoraBuyDialogCancel2.png",
                                         [this](ax::Object*) { cancelButtonPressed(); });
    cancel->setPosition(Vec2(130.0f * k, -15.0f * k));
    _menu->addChild(cancel, 100);
}

// PORT: -[AgoraBuySellDialog getCurrentPrice]  @ 0x0014d620
int AgoraBuySellDialog::getCurrentPrice()
{
    return _quantity * objc::intValue(at(_data, "Price"));
}

// PORT: -[AgoraBuySellDialog buttonPressed:]  @ 0x0014d670
void AgoraBuySellDialog::buttonPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    const int old = _quantity;
    if (tag == 1)
    {
        _quantity = old - 1;
        if (_quantity != 0 && old > 0)
        {
            Audio::shared().playEffect("UI Cursor.wav");
        }
        else
        {
            // The quantity never drops below one.
            _quantity = 1;
            Audio::shared().playEffect("UI Error.wav");
        }
    }
    else
    {
        _quantity = old + 1;
        Audio::shared().playEffect("UI Cursor.wav");
    }

    // The quantity is also capped by what the player owns (selling) or can pay (buying).
    bool withinLimit;
    if (lowercase(_mode) == "buy")
        withinLimit = getCurrentPrice() <= _currency;
    else
        withinLimit = _quantity <= amountOf(_data);
    if (!withinLimit)
    {
        Audio::shared().playEffect("UI Error.wav");
        _quantity -= 1;
    }
    _priceLabel->setString(nsformat("%d", getCurrentPrice()));
    _quantityLabel->setString(nsformat("%d", _quantity));
}

// PORT: -[AgoraBuySellDialog buyButtonPressed]  @ 0x0014d910
void AgoraBuySellDialog::buyButtonPressed()
{
    auto* viewer      = dynamic_cast<AgoraItemViewer*>(getParent());
    auto* agora       = viewer ? dynamic_cast<Agora*>(viewer->getParent()) : nullptr;
    auto* gd          = GameData::sharedData();
    const bool buying = lowercase(_mode) == "buy";
    const int amount  = amountOf(_data);
    ValueMap* entry   = itemEntry(_data);
    if (!buying)
    {
        if (entry)
            (*entry)["Amount"] = Value(amount - _quantity);
        gd->addGold(getCurrentPrice());
        if (agora && agora->getBuyButton())
            agora->getBuyButton()->setEnabled(true);
        Audio::shared().playEffect("UI Select Option.wav");
    }
    else
    {
        if (entry)
            (*entry)["Amount"] = Value(amount + _quantity);
        gd->addGold(-getCurrentPrice());
        if (agora && agora->getSellButton())
            agora->getSellButton()->setEnabled(true);
        Audio::shared().playEffect("UI Select Option.wav");
        if (agora)
            agora->getBars()->enable();
    }
    if (agora && agora->getBackButton())
        agora->getBackButton()->setEnabled(true);
    if (viewer)
        viewer->itemBoughtOrSold();
}

// PORT: -[AgoraBuySellDialog cancelButtonPressed]  @ 0x0014dca4
void AgoraBuySellDialog::cancelButtonPressed()
{
    auto* viewer = dynamic_cast<AgoraItemViewer*>(getParent());
    if (auto* agora = viewer ? dynamic_cast<Agora*>(viewer->getParent()) : nullptr)
        agora->getBars()->enable();
    if (viewer)
        viewer->cancelButtonPressed();
}

}  // namespace mm
