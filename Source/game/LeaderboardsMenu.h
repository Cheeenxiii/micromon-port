#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/LeaderboardsMenuSlot.h"

namespace mm
{
class LeaderboardsMenu : public ax::Layer
{
public:
    LeaderboardsMenu()           = default;
    ~LeaderboardsMenu() override = default;

    // An empty player profile stands for nil: the player has no entry of their own.
    bool initWithPlayerProfileAndTop100Profiles(
        const ax::ValueMap& profile0,
        const ax::ValueVector& profiles1);  // -[LeaderboardsMenu initWithPlayerProfile:andTop100Profiles:]
    void ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0,
                                 ax::Event* event1);  // -[LeaderboardsMenu ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0,
                                 ax::Event* event1);  // -[LeaderboardsMenu ccTouchesMoved:withEvent:]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[LeaderboardsMenu ccTouchesEnded:withEvent:]
    void pollPoint();                                 // -[LeaderboardsMenu pollPoint]
    void runMotor();                                  // -[LeaderboardsMenu runMotor]
    void loadInitialSlots();                          // -[LeaderboardsMenu loadInitialSlots]
    LeaderboardsMenuSlot* firstSlot();                // -[LeaderboardsMenu firstSlot]
    LeaderboardsMenuSlot* lastSlot();                 // -[LeaderboardsMenu lastSlot]
    void checkBounds();                               // -[LeaderboardsMenu checkBounds]

protected:
    ax::Sprite* _background{nullptr};            // 0xec
    ax::Sprite* _scrollBar{nullptr};             // 0xf0
    ax::Sprite* _scrollBarBall{nullptr};         // 0xf4
    ax::ValueMap _playerProfile{};               // 0xf8
    ax::ValueVector _top100Profiles{};           // 0xfc
    ax::Vector<LeaderboardsMenuSlot*> _slots{};  // 0x100
    ax::Node* _base{nullptr};                    // 0x104
    bool _hasCurrentTouch{};                     // 0x108: the drag's touch, followed through its last location
    ax::Vec2 _currentTouchLocation{};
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
