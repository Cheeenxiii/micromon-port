#pragma once

#include <functional>
#include <set>
#include <string>
#include <vector>

#include "core/Compat.h"
#include "core/StoreKit.h"
#include "game/Forward.h"

namespace mm
{
// The StoreKit side of in-app purchases: asks the App Store for the products, buys them and remembers
// which ones were bought.
class IAPHelper : public ax::Object,
                  public storekit::ProductsRequestDelegate,
                  public storekit::PaymentTransactionObserver
{
public:
    // Called with YES and the products, or NO and no products when the request failed.
    using ProductsCompletionHandler = std::function<void(bool success, const std::vector<storekit::Product>& products)>;

    IAPHelper() = default;
    ~IAPHelper() override;

    bool initWithProductIdentifiers(
        const std::vector<std::string>& identifiers0);  // -[IAPHelper initWithProductIdentifiers:]
    void requestProductsWithCompletionHandler(
        ProductsCompletionHandler handler0);               // -[IAPHelper requestProductsWithCompletionHandler:]
    bool productPurchased(const std::string& purchased0);  // -[IAPHelper productPurchased:]
    void buyProduct(const storekit::Product& product0);    // -[IAPHelper buyProduct:]
    void productsRequestDidReceiveResponse(storekit::ProductsRequest* request0,
                                           const std::vector<storekit::Product>& products1,
                                           const std::vector<std::string>& invalidProductIdentifiers2)
        override;  // -[IAPHelper productsRequest:didReceiveResponse:]
    void requestDidFailWithError(storekit::ProductsRequest* request0,
                                 offline::Error* error1) override;  // -[IAPHelper request:didFailWithError:]
    void paymentQueueUpdatedTransactions(const std::vector<storekit::Transaction*>& transactions1)
        override;                                                   // -[IAPHelper paymentQueue:updatedTransactions:]
    void completeTransaction(storekit::Transaction* transaction0);  // -[IAPHelper completeTransaction:]
    void restoreTransaction(storekit::Transaction* transaction0);   // -[IAPHelper restoreTransaction:]
    void failedTransaction(storekit::Transaction* transaction0);    // -[IAPHelper failedTransaction:]
    void provideContentForProductIdentifier(
        const std::string& identifier0);  // -[IAPHelper provideContentForProductIdentifier:]
    void restoreCompletedTransactions();  // -[IAPHelper restoreCompletedTransactions]

protected:
    storekit::ProductsRequest* _productsRequest{nullptr};  // 0x4
    ProductsCompletionHandler _completionHandler{};        // 0x8
    std::vector<std::string> _productIdentifiers{};        // 0xc
    std::set<std::string> _purchasedProductIdentifiers{};  // 0x10
};
}  // namespace mm
