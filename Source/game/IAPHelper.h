#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class IAPHelper : public ax::Object
{
public:
    IAPHelper()           = default;
    ~IAPHelper() override = default;

    bool initWithProductIdentifiers(ax::Object* identifiers0);  // -[IAPHelper initWithProductIdentifiers:]
    void requestProductsWithCompletionHandler(ax::Object* handler0,
                                              int arg1);  // -[IAPHelper requestProductsWithCompletionHandler:]
    bool productPurchased(ax::Object* purchased0);        // -[IAPHelper productPurchased:]
    void buyProduct(ax::Object* product0);                // -[IAPHelper buyProduct:]
    void productsRequestDidReceiveResponse(ax::Object* request0,
                                           ax::Object* response1);  // -[IAPHelper productsRequest:didReceiveResponse:]
    void requestDidFailWithError(ax::Object* request0, ax::Object* error1);  // -[IAPHelper request:didFailWithError:]
    void paymentQueueUpdatedTransactions(ax::Object* queue0,
                                         ax::Object* transactions1);  // -[IAPHelper paymentQueue:updatedTransactions:]
    void completeTransaction(ax::Object* transaction0);               // -[IAPHelper completeTransaction:]
    void restoreTransaction(ax::Object* transaction0);                // -[IAPHelper restoreTransaction:]
    void failedTransaction(ax::Object* transaction0);                 // -[IAPHelper failedTransaction:]
    void provideContentForProductIdentifier(
        ax::Object* identifier0);         // -[IAPHelper provideContentForProductIdentifier:]
    void restoreCompletedTransactions();  // -[IAPHelper restoreCompletedTransactions]

protected:
    void* /*SKProductsRequest*/ __productsRequest{};  // 0x4
    int __completionHandler{};                        // 0x8
    ax::ValueVector __productIdentifiers{};           // 0xc
    ax::ValueVector __purchasedProductIdentifiers{};  // 0x10
};
}  // namespace mm
