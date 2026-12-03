#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class NotificationManager : public ax::Layer
{
public:
    NotificationManager()           = default;
    ~NotificationManager() override = default;

    bool init() override;  // -[NotificationManager init]
    void addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
        const ax::ValueVector& lines0,
        const std::string& icon1,
        const std::string& sound2,
        float duration3,
        const std::string& background4,
        const std::string& header5);  // -[NotificationManager
                                      // addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:]
    void addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeaderWithDelay(
        const ax::ValueVector& lines0,
        const std::string& icon1,
        const std::string& sound2,
        float duration3,
        const std::string& background4,
        const std::string& header5,
        float delay6);  // -[NotificationManager
                        // addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:withDelay:]
    void executeNotification();                            // -[NotificationManager executeNotification]
    void playSavedSound();                                 // -[NotificationManager playSavedSound]
    void toggleVisibility(ax::Node* node);                 // -[NotificationManager toggleVisibility:]
    void fadeOutNotification(ax::Node* notification);      // -[NotificationManager fadeOutNotification:]
    void setPaddingForLabelTo(ax::Node* label, float to);  // -[NotificationManager setPaddingForLabel:to:]
    void notificationDone(ax::Node* node);                 // -[NotificationManager notificationDone:]
    void clearAllNotifications();                          // -[NotificationManager clearAllNotifications]

protected:
    ax::ValueVector _notifications{};  // 0xec
    bool _runningNotification{};       // 0xf0
    bool _usingIPad{};                 // 0xf1
    std::string _savedSound{};         // 0xf4
};
}  // namespace mm
