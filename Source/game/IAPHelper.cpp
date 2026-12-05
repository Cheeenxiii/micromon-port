#include "game/IAPHelper.h"

#include "game/GameData.h"
#include "game/IAPBuyer.h"

using namespace ax;

namespace mm
{
namespace
{
// Failed or finished transactions restart the animation that buyProduct: stopped for the store's window.
void resumeDirectorAnimation()
{
    auto* gd = GameData::sharedData();
    if (!gd->directorAnimationRunning())
    {
        gd->setDirectorAnimationRunning(true);
        Director::getInstance()->startAnimation();
    }
}
}  // namespace

IAPHelper::~IAPHelper()
{
    storekit::PaymentQueue::defaultQueue()->removeTransactionObserver(this);
    AX_SAFE_RELEASE(_productsRequest);
}

// PORT: -[IAPHelper initWithProductIdentifiers:]  @ 0x001d8aec
bool IAPHelper::initWithProductIdentifiers(const std::vector<std::string>& identifiers0)
{
    _productIdentifiers = identifiers0;
    _purchasedProductIdentifiers.clear();
    for (const auto& identifier : _productIdentifiers)
    {
        if (UserDefault::getInstance()->getBoolForKey(identifier.c_str(), false))
            _purchasedProductIdentifiers.insert(identifier);
    }
    storekit::PaymentQueue::defaultQueue()->addTransactionObserver(this);
    return true;
}

// PORT: -[IAPHelper requestProductsWithCompletionHandler:]  @ 0x001d8c8c
void IAPHelper::requestProductsWithCompletionHandler(ProductsCompletionHandler handler0)
{
    _completionHandler = std::move(handler0);
    AX_SAFE_RELEASE(_productsRequest);
    _productsRequest = new storekit::ProductsRequest(_productIdentifiers);
    _productsRequest->setDelegate(this);
    _productsRequest->start();
}

// PORT: -[IAPHelper productPurchased:]  @ 0x001d8d24
bool IAPHelper::productPurchased(const std::string& purchased0)
{
    return _purchasedProductIdentifiers.count(purchased0) != 0;
}

// PORT: -[IAPHelper buyProduct:]  @ 0x001d8d44
void IAPHelper::buyProduct(const storekit::Product& product0)
{
    auto* gd = GameData::sharedData();
    if (gd->directorAnimationRunning())
    {
        gd->setDirectorAnimationRunning(false);
        // The original also stops the director here while the App Store's window is up. The offline
        // StoreKit answers on the following frames, so the director keeps running.
    }
    // (TFLog "Buying %@..." dropped)
    storekit::PaymentQueue::defaultQueue()->addPayment(storekit::Payment{product0.productIdentifier});
}

// PORT: -[IAPHelper productsRequest:didReceiveResponse:]  @ 0x001d8e44
void IAPHelper::productsRequestDidReceiveResponse(storekit::ProductsRequest* request0,
                                                  const std::vector<storekit::Product>& products1,
                                                  const std::vector<std::string>& invalidProductIdentifiers2)
{
    // (TFLog of each invalid product id, "Loaded list of products..." and each found product dropped)
    AX_SAFE_RELEASE_NULL(_productsRequest);
    if (_completionHandler)
        _completionHandler(true, products1);
    _completionHandler = nullptr;
}

// PORT: -[IAPHelper request:didFailWithError:]  @ 0x001d9070
void IAPHelper::requestDidFailWithError(storekit::ProductsRequest* request0, offline::Error* error1)
{
    // (TFLog "Failed to load list of products." dropped)
    AX_SAFE_RELEASE_NULL(_productsRequest);
    if (_completionHandler)
        _completionHandler(false, {});
    _completionHandler = nullptr;
}

// PORT: -[IAPHelper paymentQueue:updatedTransactions:]  @ 0x001d90bc
void IAPHelper::paymentQueueUpdatedTransactions(const std::vector<storekit::Transaction*>& transactions1)
{
    for (auto* transaction : transactions1)
    {
        switch (transaction->transactionState())
        {
        case storekit::TransactionState::Restored:
            restoreTransaction(transaction);
            break;
        case storekit::TransactionState::Failed:
            failedTransaction(transaction);
            break;
        case storekit::TransactionState::Purchased:
            completeTransaction(transaction);
            break;
        default:
            break;
        }
    }
}

// PORT: -[IAPHelper completeTransaction:]  @ 0x001d91c0
void IAPHelper::completeTransaction(storekit::Transaction* transaction0)
{
    // (TFLog "completeTransaction..." dropped)
    provideContentForProductIdentifier(transaction0->payment().productIdentifier);
    storekit::PaymentQueue::defaultQueue()->finishTransaction(transaction0);
    auto* gd = GameData::sharedData();
    gd->setLastPurchasedProduct(gd->productForProductID(transaction0->payment().productIdentifier));
    if (gd->currentBuyer())
        gd->currentBuyer()->transactionSuccessful();
    resumeDirectorAnimation();
}

// PORT: -[IAPHelper restoreTransaction:]  @ 0x001d9368
void IAPHelper::restoreTransaction(storekit::Transaction* transaction0)
{
    // (TFLog "restoreTransaction..." dropped)
    provideContentForProductIdentifier(transaction0->originalTransaction()->payment().productIdentifier);
    storekit::PaymentQueue::defaultQueue()->finishTransaction(transaction0);
    auto* gd = GameData::sharedData();
    gd->setLastPurchasedProduct(gd->productForProductID(transaction0->payment().productIdentifier));
    if (gd->currentBuyer())
        gd->currentBuyer()->transactionSuccessful();
    resumeDirectorAnimation();
}

// PORT: -[IAPHelper failedTransaction:]  @ 0x001d9520
void IAPHelper::failedTransaction(storekit::Transaction* transaction0)
{
    auto* gd = GameData::sharedData();
    // Error code 2 is SKErrorPaymentCancelled: the player backed out of the store's window.
    if (transaction0->error()->code() == 2)
    {
        // (TFLog "Transaction cancelled..." dropped)
        if (gd->currentBuyer())
            gd->currentBuyer()->transactionCancelled();
    }
    else
    {
        // (TFLog "Transaction error: %@" dropped)
        if (gd->currentBuyer())
            gd->currentBuyer()->transactionError();
    }
    storekit::PaymentQueue::defaultQueue()->finishTransaction(transaction0);
    resumeDirectorAnimation();
}

// PORT: -[IAPHelper provideContentForProductIdentifier:]  @ 0x001d96fc
void IAPHelper::provideContentForProductIdentifier(const std::string& identifier0)
{
    _purchasedProductIdentifiers.insert(identifier0);
    UserDefault::getInstance()->setBoolForKey(identifier0.c_str(), true);
    UserDefault::getInstance()->flush();
    // NSNotification "IAPHelperProductPurchasedNotification" with the product identifier as object.
    std::string identifier = identifier0;
    Director::getInstance()->getEventDispatcher()->dispatchCustomEvent("IAPHelperProductPurchasedNotification",
                                                                       &identifier);
}

// PORT: -[IAPHelper restoreCompletedTransactions]  @ 0x001d97b0
void IAPHelper::restoreCompletedTransactions()
{
    storekit::PaymentQueue::defaultQueue()->restoreCompletedTransactions();
}

}  // namespace mm
