#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class DialogManager : public ax::Node
{
public:
    DialogManager() = default;
    ~DialogManager() override;

    bool init() override;      // -[DialogManager init]
    void clearCommunicator();  // -[DialogManager clearCommunicator]
    void displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
        const std::string& text0,
        const std::string& position1,
        const std::string& portrait2,
        const std::string& name3,
        const std::string& direction4);  // -[DialogManager
                                         // displayDialogWithText:andPosition:andPortrait:andName:andPortraitDirection:]
    void displayDialogWithTextAndPositionAndPortraitAndNameAndPreloaded(
        const std::string& text0,
        const std::string& position1,
        const std::string& portrait2,
        const std::string& name3,
        const std::string&
            preloaded4);  // -[DialogManager displayDialogWithText:andPosition:andPortrait:andName:andPreloaded:]
    void clearExistingDialogs();  // -[DialogManager clearExistingDialogs]
    bool isActive();              // -[DialogManager isActive]
    bool isDialogActive();        // -[DialogManager isDialogActive]
    bool newDialogIncoming() const
    {
        return _newDialogIncoming;
    }  // PORT: -[DialogManager newDialogIncoming] (generated)
    void setNewDialogIncoming(bool v)
    {
        _newDialogIncoming = v;
    }  // PORT: -[DialogManager setNewDialogIncoming:] (generated)

protected:
    // Retained here (the original kept a dangling pointer after the dialog was removed).
    GradualMessageBox* _dialog{nullptr};         // 0xe8
    DialogCommunicator* _communicator{nullptr};  // 0xec
    bool _newDialogIncoming{};                   // 0xf0
};
}  // namespace mm
