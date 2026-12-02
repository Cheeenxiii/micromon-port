#include "game/DialogManager.h"

using namespace ax;

namespace mm
{
// PORT: -[DialogManager init]  @ 0x000bbec0
bool DialogManager::init()
{
    TODO_PORT();
    return ax::Node::init();
}

// PORT: -[DialogManager clearCommunicator]  @ 0x000bbf6c
void DialogManager::clearCommunicator()
{
    TODO_PORT();
}

// PORT: -[DialogManager displayDialogWithText:andPosition:andPortrait:andName:andPortraitDirection:]  @ 0x000bbf94
void DialogManager::displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(const std::string& text0, ax::Object* position1, const std::string& portrait2, const std::string& name3, const std::string& direction4)
{
    TODO_PORT();
}

// PORT: -[DialogManager displayDialogWithText:andPosition:andPortrait:andName:andPreloaded:]  @ 0x000bc72c
void DialogManager::displayDialogWithTextAndPositionAndPortraitAndNameAndPreloaded(const std::string& text0, ax::Object* position1, const std::string& portrait2, const std::string& name3, ax::Object* preloaded4)
{
    TODO_PORT();
}

// PORT: -[DialogManager clearExistingDialogs]  @ 0x000bcb60
void DialogManager::clearExistingDialogs()
{
    TODO_PORT();
}

// PORT: -[DialogManager isActive]  @ 0x000bcbb8
bool DialogManager::isActive()
{
    TODO_PORT(); return {};
}

// PORT: -[DialogManager isDialogActive]  @ 0x000bcbf8
bool DialogManager::isDialogActive()
{
    TODO_PORT(); return {};
}

}  // namespace mm
