#include "game/NotificationManager.h"

using namespace ax;

namespace mm
{
// PORT: -[NotificationManager init]  @ 0x0018d4e4
bool NotificationManager::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[NotificationManager addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:]  @ 0x0018d5a4
void NotificationManager::addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(const ax::ValueVector& lines0, ax::Object* icon1, const std::string& sound2, float duration3, ax::Object* background4, ax::Object* header5)
{
    TODO_PORT();
}

// PORT: -[NotificationManager addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:withDelay:]  @ 0x0018d5ec
void NotificationManager::addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeaderWithDelay(const ax::ValueVector& lines0, ax::Object* icon1, const std::string& sound2, float duration3, ax::Object* background4, ax::Object* header5, float delay6)
{
    TODO_PORT();
}

// PORT: -[NotificationManager executeNotification]  @ 0x0018d738
void NotificationManager::executeNotification()
{
    TODO_PORT();
}

// PORT: -[NotificationManager playSavedSound]  @ 0x0018e4a0
void NotificationManager::playSavedSound()
{
    TODO_PORT();
}

// PORT: -[NotificationManager toggleVisibility:]  @ 0x0018e5a4
void NotificationManager::toggleVisibility(ax::Object* visibility0)
{
    TODO_PORT();
}

// PORT: -[NotificationManager fadeOutNotification:]  @ 0x0018e5dc
void NotificationManager::fadeOutNotification(ax::Object* notification0)
{
    TODO_PORT();
}

// PORT: -[NotificationManager setPaddingForLabel:to:]  @ 0x0018e6f4
void NotificationManager::setPaddingForLabelTo(const std::string& label0, float to1)
{
    TODO_PORT();
}

// PORT: -[NotificationManager notificationDone:]  @ 0x0018e814
void NotificationManager::notificationDone(ax::Object* done0)
{
    TODO_PORT();
}

// PORT: -[NotificationManager clearAllNotifications]  @ 0x0018e878
void NotificationManager::clearAllNotifications()
{
    TODO_PORT();
}

}  // namespace mm
