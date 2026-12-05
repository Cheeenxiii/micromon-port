#include "core/StoreKit.h"

#include <algorithm>

namespace mm::storekit
{
PaymentQueue* PaymentQueue::defaultQueue()
{
    static PaymentQueue queue;
    return &queue;
}

void PaymentQueue::addTransactionObserver(PaymentTransactionObserver* observer)
{
    if (observer && std::find(_observers.begin(), _observers.end(), observer) == _observers.end())
        _observers.push_back(observer);
}

void PaymentQueue::removeTransactionObserver(PaymentTransactionObserver* observer)
{
    _observers.erase(std::remove(_observers.begin(), _observers.end(), observer), _observers.end());
}

void PaymentQueue::notify(Transaction* transaction)
{
    // An observer may remove itself while being told; work on a copy.
    const auto observers = _observers;
    for (auto* observer : observers)
        if (std::find(_observers.begin(), _observers.end(), observer) != _observers.end())
            observer->paymentQueueUpdatedTransactions({transaction});
}

void PaymentQueue::addPayment(const Payment& payment)
{
    offline::later([this, payment] {
        auto* purchasing = new Transaction(payment, TransactionState::Purchasing, nullptr);
        notify(purchasing);
        purchasing->release();
        offline::later([this, payment] {
            auto* failed = new Transaction(payment, TransactionState::Failed, offline::storeKitError());
            notify(failed);
            failed->release();
        });
    });
}

void PaymentQueue::restoreCompletedTransactions()
{
    offline::later([this] {
        const auto observers = _observers;
        for (auto* observer : observers)
            if (std::find(_observers.begin(), _observers.end(), observer) != _observers.end())
                observer->paymentQueueRestoreCompletedTransactionsFailedWithError(offline::storeKitError());
    });
}

void ProductsRequest::start()
{
    retain();
    offline::later([this] {
        if (!_cancelled && _delegate)
            _delegate->requestDidFailWithError(this, offline::storeKitError());
        release();
    });
}
}  // namespace mm::storekit
