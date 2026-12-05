#include "game/IAPBuyer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/MicromonIAPHelper.h"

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

// Removes a node whose own callback may still be running (a button asks the window to remove its menu).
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

// The product list the game keeps (GameData iapProducts) holds one dictionary per SKProduct.
ValueMap productToValue(const storekit::Product& product)
{
    ValueMap m;
    m["productIdentifier"]    = Value(product.productIdentifier);
    m["localizedTitle"]       = Value(product.localizedTitle);
    m["localizedDescription"] = Value(product.localizedDescription);
    m["price"]                = Value(product.price);
    return m;
}

storekit::Product valueToProduct(const ValueMap& m)
{
    storekit::Product product;
    product.productIdentifier    = at(m, "productIdentifier").asString();
    product.localizedTitle       = at(m, "localizedTitle").asString();
    product.localizedDescription = at(m, "localizedDescription").asString();
    product.price                = at(m, "price").asString();
    return product;
}

const Color3B kRed(230, 0, 0);
const Color3B kGreen(0, 255, 0);
const Color3B kWhite(255, 255, 255);
}  // namespace

// PORT: -[IAPBuyer initWithProductID:andReceiveData:]  @ 0x001d9830
bool IAPBuyer::initWithProductIDAndReceiveData(const std::string& id0, const ax::ValueMap& data1)
{
    if (!Layer::init())
        return false;
    _usingIPad   = GameData::sharedData()->ipad();
    _productID   = id0;
    _receiveData = data1;
    loadBackground();
    loadLabel();
    schedule([this](float) { purchase(); }, 1.0f, "purchase");
    return true;
}

// PORT: -[IAPBuyer onEnter]  @ 0x001d9928
void IAPBuyer::onEnter()
{
    Layer::onEnter();
    GameData::sharedData()->setCurrentBuyer(this);
}

// PORT: -[IAPBuyer loadBackground]  @ 0x001d9984
void IAPBuyer::loadBackground()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    auto* background = Sprite::create("IAPBuyerBG.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(background, 0);
}

// PORT: -[IAPBuyer loadLabel]  @ 0x001d9af4
void IAPBuyer::loadLabel()
{
    _statusLabel = Label::createWithBMFont("Karnivore20White.fnt", "Establishing internet connection...");
    _statusLabel->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_statusLabel, 1);
}

// PORT: -[IAPBuyer purchase]  @ 0x001d9c00
void IAPBuyer::purchase()
{
    unschedule("purchase");
    auto* gd = GameData::sharedData();
    if (!gd->connectedToInternet())
    {
        // (TFLog "INTERNET NOT WORKING" dropped)
        Audio::shared().playEffect("UI Error.wav");
        _statusLabel->setColor(kRed);
        _statusLabel->setString("Failure: Could not connect to the internet!");
        loadRetryAndCancelButtons();
        return;
    }

    gd->setCurrentBuyer(this);
    _statusLabel->setString("Contacting iTunes Store...");
    if (!gd->iapProducts().empty())
    {
        // (TFLog "TRYING TO USE CACHE." dropped)
        for (const auto& entry : gd->iapProducts())
        {
            const ValueMap& cached = asMap(entry);
            if (lowercase(at(cached, "productIdentifier").asString()) == lowercase(_productID))
            {
                MicromonIAPHelper::sharedInstance()->buyProduct(valueToProduct(cached));
                return;
            }
        }
    }
    // (TFLog "COULDN'T USE CACHE. RELOADING NOW." dropped)
    // The completion handler holds the buyer, as the block does.
    MicromonIAPHelper::sharedInstance()->requestProductsWithCompletionHandler(
        [self = RefPtr<IAPBuyer>(this)](bool success, const std::vector<storekit::Product>& products) {
        if (success)
        {
            auto* data = GameData::sharedData();
            data->iapProducts().clear();
            for (const auto& product : products)
                data->iapProducts().push_back(Value(productToValue(product)));
            for (const auto& product : products)
            {
                if (lowercase(product.productIdentifier) == lowercase(self->_productID))
                {
                    MicromonIAPHelper::sharedInstance()->buyProduct(product);
                    return;
                }
            }
            self->_statusLabel->setColor(kRed);
            self->_statusLabel->setString("Failure: Requested product not found!");
            self->loadRetryAndCancelButtons();
        }
        else
        {
            self->_statusLabel->setColor(kRed);
            self->_statusLabel->setString("Failure: Could not receive product data!");
            self->loadRetryAndCancelButtons();
        }
    });
}

// PORT: -[IAPBuyer loadRetryAndCancelButtons]  @ 0x001da1d8
void IAPBuyer::loadRetryAndCancelButtons()
{
    detach(_retryCancelMenu);
    auto* retry      = MenuItemImage::create("IAPBuyerFailRetry1.png", "IAPBuyerFailRetry2.png",
                                             [this](ax::Object*) { retryButtonPressed(); });
    auto* cancel     = MenuItemImage::create("IAPBuyerFailCancel1.png", "IAPBuyerFailCancel2.png",
                                             [this](ax::Object*) { cancelButtonPressed(); });
    _retryCancelMenu = Menu::create(cancel, retry, nullptr);
    // The menu starts below the screen and slides up.
    _retryCancelMenu->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? -200.0f : -100.0f));
    _retryCancelMenu->alignItemsHorizontallyWithPadding(_usingIPad ? 50.0f : 25.0f);
    addChild(_retryCancelMenu, 10);
    _retryCancelMenu->runAction(MoveBy::create(0.5f, Vec2(0.0f, _usingIPad ? 340.0f : 170.0f)));
}

// PORT: -[IAPBuyer loadOKButtons]  @ 0x001da3c8
void IAPBuyer::loadOKButtons()
{
    detach(_okMenu);
    auto* ok = MenuItemImage::create("IAPBuyerOK1.png", "IAPBuyerOK2.png", [this](ax::Object*) { okButtonPressed(); });
    _okMenu  = Menu::create(ok, nullptr);
    _okMenu->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? -200.0f : -100.0f));
    addChild(_okMenu, 10);
    _okMenu->runAction(MoveBy::create(0.5f, Vec2(0.0f, _usingIPad ? 340.0f : 170.0f)));
}

// PORT: -[IAPBuyer retryButtonPressed]  @ 0x001da55c
void IAPBuyer::retryButtonPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_retryCancelMenu);
    _statusLabel->setColor(kWhite);
    _statusLabel->setString("Establishing connection...");
    schedule([this](float) { purchase(); }, 1.5f, "purchase");
}

// PORT: -[IAPBuyer cancelButtonPressed]  @ 0x001da620
void IAPBuyer::cancelButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_retryCancelMenu);
    static_cast<PremiumView*>(getParent())->closeInappBuyer();
}

// PORT: -[IAPBuyer okButtonPressed]  @ 0x001da6a8
void IAPBuyer::okButtonPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_okMenu);
    static_cast<PremiumView*>(getParent())->closeInappBuyer();
}

// PORT: -[IAPBuyer transactionSuccessful]  @ 0x001da730
void IAPBuyer::transactionSuccessful()
{
    Audio::shared().playEffect("Chiching SFX.wav");
    _statusLabel->setColor(kGreen);
    _statusLabel->setString("Transaction successful!");
    auto* gd = GameData::sharedData();
    // The items of the product the store reported, else the ones this window was opened with.
    if (gd->lastPurchasedProduct().empty())
        gd->receiveItemsFromPurchaseWithData(_receiveData);
    else
        gd->receiveItemsFromPurchaseWithData(asMap(at(gd->lastPurchasedProduct(), "PlayerReceives")));
    static_cast<PremiumShop*>(getParent()->getParent())->getBars()->updateData();
    loadOKButtons();
    gd->saveGame();
    gd->showNowSaving();
}

// PORT: -[IAPBuyer transactionCancelled]  @ 0x001da8d8
void IAPBuyer::transactionCancelled()
{
    Audio::shared().playEffect("UI Back.wav");
    static_cast<PremiumView*>(getParent())->closeInappBuyer();
}

// PORT: -[IAPBuyer transactionError]  @ 0x001da93c
void IAPBuyer::transactionError()
{
    Audio::shared().playEffect("UI Error.wav");
    _statusLabel->setColor(kRed);
    _statusLabel->setString("Failure: An unknown error ocurred\nwhile contacting store.");
    loadRetryAndCancelButtons();
}

// PORT: -[IAPBuyer dealloc]  @ 0x001da9cc
IAPBuyer::~IAPBuyer()
{
    GameData::sharedData()->setCurrentBuyer(nullptr);
}

}  // namespace mm
