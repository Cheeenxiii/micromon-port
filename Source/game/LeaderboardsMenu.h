#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LeaderboardsMenu : public ax::Layer
{
public:
    LeaderboardsMenu()           = default;
    ~LeaderboardsMenu() override = default;

    bool initWithPlayerProfileAndTop100Profiles(
        ax::Object* profile0,
        ax::Object* profiles1);  // -[LeaderboardsMenu initWithPlayerProfile:andTop100Profiles:]
    void ccTouchesBeganWithEvent(ax::Object* began0,
                                 const ax::ValueVector& event1);  // -[LeaderboardsMenu ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(ax::Object* moved0,
                                 const ax::ValueVector& event1);  // -[LeaderboardsMenu ccTouchesMoved:withEvent:]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[LeaderboardsMenu ccTouchesEnded:withEvent:]
    void pollPoint();                                             // -[LeaderboardsMenu pollPoint]
    void runMotor();                                              // -[LeaderboardsMenu runMotor]
    void loadInitialSlots();                                      // -[LeaderboardsMenu loadInitialSlots]
    ax::ValueVector firstSlot();                                  // -[LeaderboardsMenu firstSlot]
    ax::ValueVector lastSlot();                                   // -[LeaderboardsMenu lastSlot]
    void checkBounds();                                           // -[LeaderboardsMenu checkBounds]

protected:
    ax::Sprite* _background{nullptr};         // 0xec
    ax::Sprite* _scrollBar{nullptr};          // 0xf0
    ax::Sprite* _scrollBarBall{nullptr};      // 0xf4
    ax::ValueMap _playerProfile{};            // 0xf8
    ax::ValueVector _top100Profiles{};        // 0xfc
    ax::ValueVector _slots{};                 // 0x100
    ax::Node* _base{nullptr};                 // 0x104
    void* /*UITouch*/ _currentTouch{};        // 0x108
    ax::Vec2 _originalTouchPoint{};           // 0x10c
    ax::Vec2 _originalBasePosition{};         // 0x114
    int _topLimit{};                          // 0x11c
    int _botLimit{};                          // 0x120
    int _slotPadding{};                       // 0x124
    int _totalMenuHeight{};                   // 0x128
    int _bottomYForScrollBarBall{};           // 0x12c
    float _topYForScrollBarBall{};            // 0x130
    float _scrollBarBallPixelsPerMovement{};  // 0x134
    ax::Vec2 _lastPolledPoint{};              // 0x138
    int _motor{};                             // 0x140
    bool _usingIPad{};                        // 0x144
};
}  // namespace mm
