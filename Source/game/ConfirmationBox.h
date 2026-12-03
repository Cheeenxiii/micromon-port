#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ConfirmationBox : public ax::Node
{
public:
    ConfirmationBox()           = default;
    ~ConfirmationBox() override = default;

    bool init() override;      // -[ConfirmationBox init]
    void startConfirmation();  // -[ConfirmationBox startConfirmation]
    void loadBackground();     // -[ConfirmationBox loadBackground]
    void loadMenu();           // -[ConfirmationBox loadMenu]
    void chooseYES();          // -[ConfirmationBox chooseYES]
    void chooseNO();           // -[ConfirmationBox chooseNO]
    void reportData();         // -[ConfirmationBox reportData]

protected:
    ax::Sprite* _background{nullptr};  // 0xe8
    bool _answer{};                    // 0xec
    bool _usingIPad{};                 // 0xed
};
}  // namespace mm
