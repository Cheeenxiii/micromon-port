#include "game/LeaderboardsMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LeaderboardsMenu initWithPlayerProfile:andTop100Profiles:]  @ 0x00059700
bool LeaderboardsMenu::initWithPlayerProfileAndTop100Profiles(const ax::ValueMap& profile0,
                                                              const ax::ValueVector& profiles1)
{
    if (!ax::Layer::init())
        return false;
    _playerProfile  = profile0;
    _usingIPad      = GameData::sharedData()->ipad();
    _top100Profiles = profiles1;
    _slots.clear();
    _base = Node::create();

    // The list is clipped between these two lines (distance from the screen bottom / from the top bar).
    _topLimit    = static_cast<int>(winSize().height - (_usingIPad ? 80.0f : 40.0f));
    _botLimit    = _usingIPad ? 40 : 20;
    _slotPadding = 0;
    _background  = Sprite::create("LeaderboardsMenuBG.png");
    _background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    _background->setScaleY(_usingIPad ? 1.2f : 1.0f);
    addChild(_background, 0);

    // The scroll bar runs along the right edge of the background.
    _scrollBar = Sprite::create("LeaderboardsScrollBar.png");
    _scrollBar->setAnchorPoint(Vec2::ZERO);
    _scrollBar->setPosition(Vec2(_background->getPosition().x + _background->getContentSize().width * 0.5f, 0.0f));
    _scrollBar->setScaleY(_usingIPad ? 1.25f : 1.0f);
    addChild(_scrollBar, 0);

    _scrollBarBall = Sprite::create("LeaderboardsScrollBarBall.png");
    _scrollBarBall->setAnchorPoint(Vec2(0.5f, 0.0f));
    _scrollBarBall->setPosition(Vec2(
        _scrollBar->getContentSize().width * 0.5f,
        _scrollBar->getContentSize().height - (_usingIPad ? 80.0f : 40.0f) - _scrollBarBall->getContentSize().height));
    _bottomYForScrollBarBall = _usingIPad ? 40 : 20;
    _scrollBar->addChild(_scrollBarBall, 0);
    addChild(_base, 1);
    loadInitialSlots();

    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesBegan = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesBeganWithEvent(t, e); };
    touches->onTouchesMoved = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesMovedWithEvent(t, e); };
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    schedule([this](float) { checkBounds(); }, 0.05f, "checkBounds");

    // Entries beyond the first four make the list scroll: 49 points each (twice that on the iPad)
    // minus the part that is on screen.
    unsigned entries = static_cast<unsigned>(_top100Profiles.size());
    if (!_playerProfile.empty())
        entries += 1;
    int totalHeight = 0;
    if (entries > 4)
        totalHeight = (static_cast<int>(entries) * 49 - 190) * (_usingIPad ? 2 : 1);
    _totalMenuHeight = totalHeight;

    // How far the scroll bar ball moves for one point of list movement. An empty list divides by zero.
    _topYForScrollBarBall = _scrollBarBall->getPosition().y;
    _scrollBarBallPixelsPerMovement =
        (_scrollBarBall->getPosition().y - (_usingIPad ? 40.0f : 20.0f)) / static_cast<float>(_totalMenuHeight);
    _scrollBarBallPixelsPerMovement = _scrollBarBallPixelsPerMovement * (_usingIPad ? 2.0f : 1.0f);

    schedule([this](float) { pollPoint(); }, 0.002f, "pollPoint");
    schedule([this](float) { runMotor(); }, 0.02f, "runMotor");
    return true;
}

// PORT: -[LeaderboardsMenu ccTouchesBegan:withEvent:]  @ 0x00059dd0
void LeaderboardsMenu::ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0, ax::Event* event1)
{
    if (_hasCurrentTouch || began0.empty())
        return;
    _hasCurrentTouch      = true;
    _currentTouchLocation = began0.front()->getLocation();
    _originalTouchPoint   = _currentTouchLocation;
    // Only a touch between the bottom bar and the top bar starts a drag.
    const float y = _originalTouchPoint.y;
    if ((_usingIPad ? 30.0f : 15.0f) < y && y < winSize().height - (_usingIPad ? 70.0f : 35.0f))
    {
        _originalBasePosition = _base->getPosition();
        _motor                = 0;
        _lastPolledPoint      = _originalTouchPoint;
        return;
    }
    _hasCurrentTouch = false;
}

// PORT: -[LeaderboardsMenu ccTouchesMoved:withEvent:]  @ 0x0005a000
void LeaderboardsMenu::ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0, ax::Event* event1)
{
    if (!_hasCurrentTouch || moved0.empty())
        return;
    _currentTouchLocation = moved0.front()->getLocation();
    _base->setPosition(
        Vec2(_originalBasePosition.x, _originalBasePosition.y + (_currentTouchLocation.y - _originalTouchPoint.y)));
    _motor = 0;
    checkBounds();
}

// PORT: -[LeaderboardsMenu ccTouchesEnded:withEvent:]  @ 0x0005a130
void LeaderboardsMenu::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_hasCurrentTouch)
        return;
    if (!ended0.empty())
        _currentTouchLocation = ended0.front()->getLocation();
    // The list keeps gliding at the speed of the last drag, at least 30 points a tick (60 on the iPad).
    _motor = static_cast<int>(_currentTouchLocation.y - _lastPolledPoint.y);
    if (_motor > 0)
    {
        const int minimum = _usingIPad ? 60 : 30;
        if (_motor < minimum)
        {
            _motor           = minimum;
            _hasCurrentTouch = false;
            return;
        }
    }
    if (_motor < 0)
    {
        const int maximum = _usingIPad ? -60 : -30;
        if (maximum < _motor)
            _motor = maximum;
    }
    _hasCurrentTouch = false;
}

// PORT: -[LeaderboardsMenu pollPoint]  @ 0x0005a26c
void LeaderboardsMenu::pollPoint()
{
    // Where the finger was a moment ago, to measure its speed on release.
    if (_hasCurrentTouch)
        _lastPolledPoint = _currentTouchLocation;
}

// PORT: -[LeaderboardsMenu runMotor]  @ 0x0005a324
void LeaderboardsMenu::runMotor()
{
    if (_motor == 0)
        return;
    const Vec2 position = _base->getPosition();
    _base->setPosition(Vec2(position.x, position.y + static_cast<float>(_motor)));
    // Friction: the speed drops by 2 points a tick (4 on the iPad) until it stops.
    const int friction = _usingIPad ? 4 : 2;
    if (_motor >= 1)
    {
        _motor -= friction;
        if (_motor < 0)
            _motor = 0;
    }
    else if (_motor < 0)
    {
        _motor += friction;
        if (_motor > 0)
            _motor = 0;
    }
    checkBounds();
}

// PORT: -[LeaderboardsMenu loadInitialSlots]  @ 0x0005a42c
void LeaderboardsMenu::loadInitialSlots()
{
    _slots.clear();
    _base->removeAllChildrenWithCleanup(true);
    // Position 0 is the player's own entry; the top 100 start at 1. Five rows fill the screen.
    auto rowCount = [this] {
        unsigned count = static_cast<unsigned>(_top100Profiles.size()) + (_playerProfile.empty() ? 0u : 1u);
        return count > 5 ? 5u : count;
    };
    for (int position = _playerProfile.empty() ? 1 : 0; position < static_cast<int>(rowCount()); ++position)
    {
        ValueMap profile = _playerProfile;
        if (position != 0)
        {
            unsigned last = static_cast<unsigned>(_top100Profiles.size());
            if (!_playerProfile.empty())
                last -= 1;
            unsigned index = static_cast<unsigned>(position) - (_playerProfile.empty() ? 0u : 1u);
            if (last <= index)
                index = last;
            profile = asMap(at(_top100Profiles, index));
        }
        auto* slot = mm::create<LeaderboardsMenuSlot>(
            [&](LeaderboardsMenuSlot* o) { return o->initWithLeaderboardPositionAndProfile(position, profile); });
        _base->addChild(slot);
        LeaderboardsMenuSlot* previous = lastSlot();
        slot->setAnchorPoint(Vec2(0.5f, 1.0f));
        float y;
        if (previous == nullptr)
            y = static_cast<float>(_topLimit);
        else
            y = previous->getPosition().y - previous->getSprite()->getContentSize().height -
                static_cast<float>(_slotPadding);
        slot->setPosition(Vec2(winSize().width * 0.5f, y));
        _slots.pushBack(slot);
        slot->setTag(position);
    }
}

// PORT: -[LeaderboardsMenu firstSlot]  @ 0x0005a784
LeaderboardsMenuSlot* LeaderboardsMenu::firstSlot()
{
    if (_slots.empty())
        return nullptr;
    return _slots.front();
}

// PORT: -[LeaderboardsMenu lastSlot]  @ 0x0005a7c8
LeaderboardsMenuSlot* LeaderboardsMenu::lastSlot()
{
    if (_slots.empty())
        return nullptr;
    return _slots.back();
}

// PORT: -[LeaderboardsMenu checkBounds]  @ 0x0005a7e8
void LeaderboardsMenu::checkBounds()
{
    // Keeps the list inside its limits and builds or drops rows as they scroll into or out of view. The
    // screen plays one cursor sound per call, however many rows it adds.
    bool soundPlayed = false;
    auto newSlot     = [this, &soundPlayed](int position, const ValueMap& profile) {
        auto* slot = mm::create<LeaderboardsMenuSlot>(
            [&](LeaderboardsMenuSlot* o) { return o->initWithLeaderboardPositionAndProfile(position, profile); });
        _base->addChild(slot);
        slot->setAnchorPoint(Vec2(0.5f, 1.0f));
        return slot;
    };
    auto cursorSound = [&soundPlayed] {
        if (!soundPlayed)
        {
            Audio::shared().playEffect("UI Cursor.wav");
            soundPlayed = true;
        }
    };
    auto baseY           = [this] { return _base->getPosition().y; };
    const unsigned count = static_cast<unsigned>(_top100Profiles.size());
    const float width    = winSize().width;

    for (;;)
    {
        // A row removed below stays valid until the end of the pass, as freed rows did in the original.
        RefPtr<LeaderboardsMenuSlot> first = firstSlot();
        RefPtr<LeaderboardsMenuSlot> last  = lastSlot();

        // The first row can't drop below the top limit.
        if (first)
        {
            const int top = static_cast<int>(baseY() + first->getPosition().y);
            if (top < _topLimit)
            {
                const Vec2 position = _base->getPosition();
                _base->setPosition(Vec2(position.x, static_cast<float>(_topLimit - top) + position.y));
            }
        }

        if (last)
        {
            // The last entry of the top 100 can't rise above the bottom limit.
            const unsigned tag = static_cast<unsigned>(last->getTag());
            if (!(tag < count - 1))
            {
                const int bottom =
                    static_cast<int>(baseY() + last->getPosition().y - last->getSprite()->getContentSize().height);
                if (_botLimit < bottom)
                {
                    const Vec2 position = _base->getPosition();
                    _base->setPosition(Vec2(position.x, position.y - static_cast<float>(bottom - _botLimit)));
                }
            }
            // A last row that has scrolled below the screen goes away.
            if (baseY() + last->getPosition().y < 0.0f)
            {
                _slots.eraseObject(last);
                last->removeFromParentAndCleanup(true);
                last = nullptr;
            }
        }

        // A first row that has scrolled above the screen goes away.
        if (first)
        {
            const float bottom = baseY() + first->getPosition().y - first->getSprite()->getContentSize().height -
                                 (_usingIPad ? 40.0f : 20.0f);
            if (winSize().height < bottom)
            {
                _slots.eraseObject(first);
                first->removeFromParentAndCleanup(true);
                first = nullptr;
            }
        }

        // The bottom row has room under it: add the next one.
        bool added = false;
        if (last)
        {
            const unsigned tag = static_cast<unsigned>(last->getTag());
            if (tag < count && baseY() + last->getPosition().y - last->getSprite()->getContentSize().height > 0.0f)
            {
                const int position = static_cast<int>(tag) + 1;
                ValueMap profile   = _playerProfile;
                if (position != 0)
                    profile = asMap(at(_top100Profiles, tag < count - 1 ? tag : count - 1));
                auto* slot = newSlot(position, profile);
                slot->setPosition(Vec2(width * 0.5f, last->getPosition().y -
                                                         last->getSprite()->getContentSize().height -
                                                         static_cast<float>(_slotPadding)));
                _slots.pushBack(slot);
                slot->setTag(position);
                cursorSound();
                added = true;
            }
        }

        // The top row has room above it: add the previous one.
        if (first)
        {
            const int tag = first->getTag();
            if ((_playerProfile.empty() ? 1 : 0) < tag && baseY() + first->getPosition().y < winSize().height)
            {
                const int position = tag - 1;
                ValueMap profile   = _playerProfile;
                if (position != 0)
                {
                    const unsigned previous = static_cast<unsigned>(tag) - 2;
                    profile                 = asMap(at(_top100Profiles, previous < count - 1 ? previous : count - 1));
                }
                auto* slot = newSlot(position, profile);
                slot->setPosition(Vec2(width * 0.5f, first->getPosition().y +
                                                         first->getSprite()->getContentSize().height +
                                                         static_cast<float>(_slotPadding)));
                _slots.insert(0, slot);
                slot->setTag(position);
                cursorSound();
                continue;
            }
        }

        if (!added)
        {
            _scrollBarBall->setPosition(Vec2(_scrollBarBall->getPosition().x,
                                             _topYForScrollBarBall - baseY() * _scrollBarBallPixelsPerMovement));
            return;
        }
    }
}

}  // namespace mm
