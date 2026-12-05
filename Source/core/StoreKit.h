#pragma once

#include <string>
#include <vector>

#include "axmol.h"
#include "core/Offline.h"

// The StoreKit classes the game talks to, as StoreKit behaves on an iPhone that can't reach the App Store:
// product requests fail, and a payment is added as "purchasing" and then fails. No product is ever loaded,
// so nothing can be bought this way. The shop's purchases go through PremiumView, which gives the items
// for free (see docs/design-principles.md).
namespace mm::storekit
{
// What an SKProduct gives the game.
struct Product
{
    std::string productIdentifier;
    std::string localizedTitle;
    std::string localizedDescription;
    std::string price;
};

// SKPayment.
struct Payment
{
    std::string productIdentifier;
};

// SKPaymentTransactionState.
enum class TransactionState
{
    Purchasing = 0,
    Purchased  = 1,
    Failed     = 2,
    Restored   = 3,
};

// SKPaymentTransaction.
class Transaction : public ax::Object
{
public:
    Transaction(Payment payment, TransactionState state, offline::Error* error)
        : _payment(std::move(payment)), _state(state), _error(error)
    {
        AX_SAFE_RETAIN(_error);
    }
    ~Transaction() override { AX_SAFE_RELEASE(_error); }

    const Payment& payment() const { return _payment; }
    TransactionState transactionState() const { return _state; }
    offline::Error* error() const { return _error; }
    // Only restored transactions have one; none is restored offline.
    Transaction* originalTransaction() const { return nullptr; }

private:
    Payment _payment;
    TransactionState _state;
    offline::Error* _error;
};

// SKPaymentTransactionObserver.
class PaymentTransactionObserver
{
public:
    virtual ~PaymentTransactionObserver()                                                       = default;
    virtual void paymentQueueUpdatedTransactions(const std::vector<Transaction*>& transactions) = 0;
    virtual void paymentQueueRestoreCompletedTransactionsFinished() {}
    virtual void paymentQueueRestoreCompletedTransactionsFailedWithError(offline::Error* error) {}
};

// SKPaymentQueue.
class PaymentQueue
{
public:
    static PaymentQueue* defaultQueue();
    // Purchases are allowed on the device; they fail because the App Store can't be reached.
    static bool canMakePayments() { return true; }

    void addTransactionObserver(PaymentTransactionObserver* observer);
    void removeTransactionObserver(PaymentTransactionObserver* observer);
    // The observers get the transaction as purchasing on the next frame, then as failed with
    // offline::storeKitError() on the frame after.
    void addPayment(const Payment& payment);
    void finishTransaction(Transaction* transaction) {}
    // Fails on the next frame with offline::storeKitError().
    void restoreCompletedTransactions();

private:
    void notify(Transaction* transaction);

    std::vector<PaymentTransactionObserver*> _observers;
};

class ProductsRequest;

// SKProductsRequestDelegate (with SKRequestDelegate's failure callback).
class ProductsRequestDelegate
{
public:
    virtual ~ProductsRequestDelegate() = default;
    virtual void productsRequestDidReceiveResponse(ProductsRequest* request,
                                                   const std::vector<Product>& products,
                                                   const std::vector<std::string>& invalidProductIdentifiers)
    {}
    virtual void requestDidFailWithError(ProductsRequest* request, offline::Error* error) {}
};

// SKProductsRequest. Once started it fails on the next frame with offline::storeKitError(), unless it was
// cancelled. The request keeps itself alive until then, as StoreKit holds a started request.
class ProductsRequest : public ax::Object
{
public:
    explicit ProductsRequest(std::vector<std::string> productIdentifiers)
        : _productIdentifiers(std::move(productIdentifiers))
    {}

    const std::vector<std::string>& productIdentifiers() const { return _productIdentifiers; }
    ProductsRequestDelegate* delegate() const { return _delegate; }
    void setDelegate(ProductsRequestDelegate* delegate) { _delegate = delegate; }
    void start();
    void cancel() { _cancelled = true; }

private:
    std::vector<std::string> _productIdentifiers;
    ProductsRequestDelegate* _delegate{nullptr};
    bool _cancelled{false};
};
}  // namespace mm::storekit
