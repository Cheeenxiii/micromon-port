#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class IAPBuyer : public ax::Layer
{
public:
    IAPBuyer()           = default;
    ~IAPBuyer() override = default;

    bool initWithProductIDAndReceiveData(const std::string& id0,
                                         const ax::ValueMap& data1);  // -[IAPBuyer initWithProductID:andReceiveData:]
    void onEnter() override;                                          // -[IAPBuyer onEnter]
    void loadBackground();                                            // -[IAPBuyer loadBackground]
    void loadLabel();                                                 // -[IAPBuyer loadLabel]
    void purchase();                                                  // -[IAPBuyer purchase]
    void loadRetryAndCancelButtons();                                 // -[IAPBuyer loadRetryAndCancelButtons]
    void loadOKButtons();                                             // -[IAPBuyer loadOKButtons]
    void retryButtonPressed();                                        // -[IAPBuyer retryButtonPressed]
    void cancelButtonPressed();                                       // -[IAPBuyer cancelButtonPressed]
    void okButtonPressed();                                           // -[IAPBuyer okButtonPressed]
    void transactionSuccessful();                                     // -[IAPBuyer transactionSuccessful]
    void transactionCancelled();                                      // -[IAPBuyer transactionCancelled]
    void transactionError();                                          // -[IAPBuyer transactionError]

protected:
    std::string _productID{};             // 0xec
    ax::Label* _statusLabel{nullptr};     // 0xf0
    ax::Menu* _retryCancelMenu{nullptr};  // 0xf4
    ax::Menu* _okMenu{nullptr};           // 0xf8
    ax::ValueMap _receiveData{};          // 0xfc
    bool _usingIPad{};                    // 0x100
};
}  // namespace mm
