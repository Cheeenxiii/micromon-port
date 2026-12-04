#include "game/AlbumMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Where a touch was last seen; keeps the previous place when the touch isn't in the list.
Vec2 locationOf(const std::vector<ax::Touch*>& touches, int id, const Vec2& fallback)
{
    for (auto* touch : touches)
    {
        if (touch->getID() == id)
            return touch->getLocation();
    }
    return fallback;
}

// A slot's horizontal and vertical edges come in pairs: the upper one first, then the lower one.
float slotY(bool upper, float scale)
{
    return (upper ? 0x89 : 0x18) * scale;
}
}  // namespace

// PORT: -[AlbumMenu initWithAlbum:]  @ 0x00019d38
bool AlbumMenu::initWithAlbum(Album* album0)
{
    if (!Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesBegan = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesBeganWithEvent(t, e); };
    touches->onTouchesMoved = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesMovedWithEvent(t, e); };
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _monsters.clear();
    _items.clear();
    _album            = album0;
    _base             = Node::create();
    _accelX           = 0;
    _touching         = false;
    _hasCurrentTouch  = false;
    _enabled          = true;
    _mayTriggerButton = false;
    _usingIPad        = GameData::sharedData()->ipad();
    addChild(_base, 0);

    // How far each portrait is shifted (x, y; in iPhone points) to sit well inside its slot.
    _exceptions.clear();
    auto shift = [this](const char* name, int x, int y) { _exceptions[name] = Value(ValueVector{Value(x), Value(y)}); };
    shift("Ashran", 11, 0);
    shift("Dinoto", 7, 0);
    shift("Diroaster", 20, 0);
    shift("Capugle", 15, 0);
    shift("Fureon", 15, 0);
    shift("Grill", 20, 0);
    shift("Hotpot", 15, 0);
    shift("Caterpot", 23, 0);
    shift("Parco", 15, 0);
    shift("Phabra", 15, -15);
    shift("Spicus", 22, 0);
    shift("Primetoise", 0, -15);
    shift("Coronia", 9, 0);
    shift("Aquarion", 15, 0);
    shift("Findoran", 5, -12);
    shift("Teratail", 20, 0);
    shift("Coronia", 15, 0);
    shift("Tricrab", -8, 0);
    shift("Mayastic", -5, -18);
    shift("Mayaska", 3, -10);
    shift("Noctis", 7, 0);
    shift("Wizleon", 18, 0);
    return true;
}

// PORT: -[AlbumMenu loadWithMonsters:]  @ 0x0001a5dc
void AlbumMenu::loadWithMonsters(const ax::ValueVector& monsters0)
{
    _monsters = monsters0;
    _movable  = _monsters.size() > 13;
    loadInitialItems();
    if (!_movable)
        return;
    schedule([this](float) { updateAcceleration(); }, 0.005f, "updateAcceleration");
    schedule([this](float) { updateStability(); }, 0.005f, "updateStability");
    schedule([this](float) { queryXPosition(); }, 0.4f, "queryXPosition");
}

// A slot's content: its number in the album, the portrait, the name, the captured badge, the price of the
// micromon and its rating.
void AlbumMenu::fillSlot(ax::Sprite* slot)
{
    const float s            = _usingIPad ? 2.0f : 1.0f;
    const Size slotSize      = slot->getContentSize();
    auto* gd                 = GameData::sharedData();
    const std::string name   = objc::str(at(_monsters, static_cast<size_t>(slot->getTag())));
    const ValueVector& order = asList(at(gd->mobimon(), "MICROMON_ORDER"));

    int number = -1;
    for (size_t i = 0; i < order.size(); ++i)
    {
        if (objc::str(order[i]) == name)
        {
            number = static_cast<int>(i);
            break;
        }
    }
    auto* numberLabel = Label::createWithBMFont("AlbumNameFont.fnt", replaceAll(nsformat("%d", number + 1), "0", "o"));
    numberLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
    numberLabel->setPosition(Vec2(5.0f * s, slotSize.height - 5.0f * s));
    slot->addChild(numberLabel, 10);

    auto* portrait = Sprite::create(nsformat("WheelPortrait_%@.png", name));
    portrait->setAnchorPoint(Vec2(0.5f, 0.0f));
    portrait->setPosition(Vec2(slotSize.width * 0.5f, 25.0f * s));
    auto exception = _exceptions.find(name);
    if (exception != _exceptions.end())
    {
        const ValueVector& offset = asList(exception->second);
        const Vec2 position       = portrait->getPosition();
        portrait->setPosition(
            Vec2(position.x + s * objc::intValue(at(offset, 0)), position.y + s * objc::intValue(at(offset, 1))));
    }
    slot->addChild(portrait, 0);
    // Tall portraits are shrunk to fit.
    if (portrait->getContentSize().height > 80.0f)
        portrait->setScale(0.75f);

    const bool seen = objc::containsObject(at(gd->playerData(), "SeenMicromon"), Value(name));
    auto* nameLabel = Label::createWithBMFont("AlbumNameFont.fnt", seen ? name : "???");
    nameLabel->setPosition(Vec2(slotSize.width * 0.5f, 20.0f * s));
    slot->addChild(nameLabel, 10);

    const bool captured = objc::containsObject(at(gd->playerData(), "CapturedMicromon"), Value(name));
    auto* badge         = Sprite::create(captured ? "AlbumMenuCaptured.png" : "AlbumMenuUncaptured.png");
    badge->setAnchorPoint(Vec2(1.0f, 1.0f));
    badge->setPosition(Vec2(slotSize.width - 5.0f * s, slotSize.height - 5.0f * s));
    badge->setTag(0x1c8);
    slot->addChild(badge, 0);

    auto* buy = Sprite::create("AlbumMenuBuy1.png");
    buy->setTag(0x7b);
    buy->setAnchorPoint(Vec2(1.0f, 0.0f));
    buy->setPosition(Vec2(slotSize.width - 5.0f * s, 5.0f * s));
    slot->addChild(buy, 10);

    auto* price = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d", gd->diamondPriceForMicromon(name)));
    price->setAnchorPoint(Vec2::ZERO);
    price->setPosition(Vec2(5.0f * s, 12.0f));
    price->setScale(0.75f);
    slot->addChild(price, 0);

    // The buy button and its price are not shown.
    buy->setVisible(false);
    price->setVisible(false);

    if (!seen)
    {
        // An unseen micromon shows as a silhouette.
        portrait->setColor(Color3B(0, 0, 0));
        return;
    }
    const float stars = static_cast<float>(gd->starsForMicromon(name));
    auto* rating      = mm::create<RatingStarsBar>(
        [&](RatingStarsBar* o) { return o->initWithStarsAndFlippedAndCompact(stars, false, true); });
    rating->setAnchorPoint(Vec2::ZERO);
    rating->setPosition(Vec2(((7.0f - stars) * 4.0f + 20.0f) * s, 5.0f * s));
    rating->setScale(0.75f);
    slot->addChild(rating, 0);
}

// PORT: -[AlbumMenu loadInitialItems]  @ 0x0001a6b8
void AlbumMenu::loadInitialItems()
{
    for (auto* item : _items)
        item->removeFromParentAndCleanup(true);
    _base->setPosition(Vec2::ZERO);
    _items.clear();

    const float s    = _usingIPad ? 2.0f : 1.0f;
    const size_t max = _movable ? 14 : _monsters.size();
    bool upper       = true;
    for (size_t i = 0; i < max; ++i)
    {
        // Slots come in columns of two; the upper one has the even index.
        auto* slot       = Sprite::create("AlbumMenuSlot1.png");
        const int column = upper ? static_cast<int>(i) : static_cast<int>(i) - 1;
        slot->setPosition(Vec2(static_cast<float>((column * 0x37 + 10) * static_cast<int>(s)), slotY(upper, s)));
        slot->setAnchorPoint(Vec2::ZERO);
        _base->addChild(slot, 0);
        _items.pushBack(slot);
        slot->setTag(static_cast<int>(i));
        upper = !upper;
        fillSlot(slot);
    }
}

// PORT: -[AlbumMenu ccTouchesBegan:withEvent:]  @ 0x0001b1e0
void AlbumMenu::ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0, ax::Event* event1)
{
    auto* gd = GameData::sharedData();
    if (gd->hasPrompt())
    {
        gd->removePrompt();
        if (auto* album = dynamic_cast<Album*>(getParent()))
            album->enable();
        return;
    }
    if (!_enabled || _touching || began0.empty())
        return;
    _touching             = true;
    _hasCurrentTouch      = true;
    _currentTouchId       = began0.front()->getID();
    _currentTouchLocation = began0.front()->getLocation();
    const Vec2 location   = _currentTouchLocation;
    _pressedSprite        = nullptr;

    const float s = _usingIPad ? 2.0f : 1.0f;
    // A slot can only be pressed while the strip is (nearly) at rest.
    if (_accelX <= 5.0f * s && _accelX >= -5.0f * s)
    {
        for (auto* item : _items)
        {
            if (item->getTag() >= static_cast<int>(_monsters.size()))
                continue;
            const Vec2 origin = _base->getPosition() + item->getPosition();
            const Rect slotRect(origin.x, origin.y, item->getContentSize().width, item->getContentSize().height);
            if (!slotRect.containsPoint(location))
                continue;
            _pressedSprite = item;
            Node* buy      = item->getChildByTag(0x7b);
            // The buy button takes presses a little outside its picture.
            const Size buySize = buy->getContentSize();
            const Vec2 buyPos  = origin + buy->getPosition();
            const Rect buyRect(buyPos.x - buySize.width - 10.0f * s, buyPos.y - 10.0f * s, buySize.width + 20.0f * s,
                               buySize.height + 20.0f * s);
            Node* highlighted = buyRect.containsPoint(location) ? buy : item;
            static_cast<Sprite*>(highlighted)->setOpacity(100);
            _mayTriggerButton = true;
            break;
        }
    }
    if (_movable)
    {
        _startX    = static_cast<int>(location.x);
        _originalX = static_cast<int>(_base->getPositionX());
        queryXPosition();
        _accelX = 0;
    }
}

// PORT: -[AlbumMenu ccTouchesMoved:withEvent:]  @ 0x0001b8c0
void AlbumMenu::ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0, ax::Event* event1)
{
    if (GameData::sharedData()->hasPrompt() || !_enabled || !_touching)
        return;
    _currentTouchLocation = locationOf(moved0, _currentTouchId, _currentTouchLocation);
    const float x         = _currentTouchLocation.x;
    // Moving the finger far enough turns the press into a drag.
    if (std::fabs(static_cast<float>(_startX) - x) > (_usingIPad ? 40.0 : 20.0))
        _mayTriggerButton = false;
    if (_movable)
        _base->setPosition(Vec2(static_cast<float>(_originalX) + (x - static_cast<float>(_startX)), 0.0f));
}

// PORT: -[AlbumMenu ccTouchesEnded:withEvent:]  @ 0x0001ba78
void AlbumMenu::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    auto* gd = GameData::sharedData();
    if (gd->hasPrompt() || !_enabled)
        return;
    if (_pressedSprite)
    {
        Audio::shared().playEffect("UI Cursor.wav");
        Node* buy = _pressedSprite->getChildByTag(0x7b);
        if (_mayTriggerButton)
        {
            const std::string name = objc::str(at(_monsters, static_cast<size_t>(_pressedSprite->getTag())));
            if (!objc::containsObject(at(gd->playerData(), "SeenMicromon"), Value(name)))
            {
                Audio::shared().playEffect("UI Error.wav");
                gd->showPromptWithTextAndDarkScreen("You haven't seen this micromon yet!", true);
                if (auto* album = dynamic_cast<Album*>(getParent()))
                    album->disable();
            }
            else
            {
                _album->showInfoForMicromon(name);
            }
        }
        _pressedSprite->setOpacity(0xff);
        static_cast<Sprite*>(buy)->setOpacity(0xff);
    }
    _pressedSprite = nullptr;
    if (!_touching)
    {
        _mayTriggerButton = false;
        return;
    }
    _touching             = false;
    _currentTouchLocation = locationOf(ended0, _currentTouchId, _currentTouchLocation);
    _hasCurrentTouch      = false;
    if (_movable)
    {
        // A flick leaves the strip coasting at a speed that follows how far the finger moved since the last
        // query.
        const float moved = static_cast<float>(static_cast<int>(_currentTouchLocation.x)) - _queriedXPosition;
        const double s    = _usingIPad ? 2.0 : 1.0;
        if (std::fabs(moved) <= (_usingIPad ? 20.0 : 10.0))
        {
            _accelX = 0.0f;
        }
        else
        {
            _accelX = static_cast<float>(static_cast<double>(moved) / (_usingIPad ? 13.0 : 6.5));
            if (_accelX <= 0.0f)
            {
                if (static_cast<double>(_accelX) > s * -10.0)
                    _accelX = static_cast<float>(s * -10.0);
                if (static_cast<double>(_accelX) < (_usingIPad ? -80.0 : -40.0))
                    _accelX = _usingIPad ? -80.0f : -40.0f;
            }
            else
            {
                if (static_cast<double>(_accelX) < s * 10.0)
                    _accelX = static_cast<float>(s * 10.0);
                if (static_cast<double>(_accelX) > (_usingIPad ? 80.0 : 40.0))
                    _accelX = _usingIPad ? 80.0f : 40.0f;
            }
        }
        _queriedXPosition = 0;
    }
    _mayTriggerButton = false;
}

// PORT: -[AlbumMenu minIndexToDisplay]  @ 0x0001bf60
int AlbumMenu::minIndexToDisplay()
{
    int x = _base ? static_cast<int>(_base->getPositionX()) : 0;
    if (x < 0)
        x = -x;
    return static_cast<int>(static_cast<double>(x) / 110.0 * (_usingIPad ? 2.0 : 1.0));
}

// PORT: -[AlbumMenu updateAcceleration]  @ 0x0001bff8
void AlbumMenu::updateAcceleration()
{
    if (!_enabled || !_movable)
        return;
    if (!_touching)
    {
        const float s = _usingIPad ? 2.0f : 1.0f;
        // The strip coasts and slows down.
        _base->setPosition(Vec2(_base->getPositionX() + _accelX, _base->getPositionY()));
        const double friction = _usingIPad ? 1.0 : 0.5;
        if (_accelX > 0.0f)
        {
            _accelX = static_cast<float>(static_cast<double>(_accelX) - friction);
            if (_accelX < 0.0f)
                _accelX = 0.0f;
        }
        else if (_accelX < 0.0f)
        {
            _accelX = static_cast<float>(static_cast<double>(_accelX) + friction);
            if (_accelX > 0.0f)
                _accelX = 0.0f;
        }
        // Past the first slot, the strip stops.
        if (_base->getPositionX() > 240.0f * s)
        {
            if (_base->getPositionX() > 400.0f * s)
                _base->setPosition(Vec2(240.0f * s, _base->getPositionY()));
            _accelX = 0;
        }
        // Past the last slot.
        Sprite* last = _items.back();
        auto strip   = [&] { return _base->getPositionX() + last->getPositionX() + last->getContentSize().width; };
        if (strip() < 240.0f * s)
        {
            if (strip() < 50.0f * s)
                _base->setPosition(Vec2(50.0f * s - last->getPositionX(), _base->getPositionY()));
            _accelX = 0;
        }
    }
    updateItemView();
}

// PORT: -[AlbumMenu updateStability]  @ 0x0001c440
void AlbumMenu::updateStability()
{
    if (!_enabled || !_movable)
        return;
    if (!_touching)
    {
        const float s     = _usingIPad ? 2.0f : 1.0f;
        const double step = _usingIPad ? 24.0 : 12.0;
        bool pulledBack   = false;
        // Dragged past the first slot: the strip eases back.
        if (_base->getPositionX() > 10.0f * s && !(static_cast<double>(_accelX) > 2.0 * s))
        {
            pulledBack = true;
            _accelX    = 0;
            _base->setPosition(
                Vec2(static_cast<float>(static_cast<double>(_base->getPositionX()) - step), _base->getPositionY()));
            if (_base->getPositionX() < 10.0f * s)
                _base->setPosition(Vec2(10.0f * s, _base->getPositionY()));
        }
        if (!pulledBack)
        {
            // Dragged past the last slot: the same, from the other side.
            Sprite* last = _items.back();
            auto strip   = [&] { return _base->getPositionX() + last->getPositionX() + last->getContentSize().width; };
            if (last->getTag() >= static_cast<int>(_monsters.size()) - 1 && strip() < winSize().width - 10.0f * s &&
                !(static_cast<double>(_accelX) < -2.0 * s))
            {
                _accelX = 0;
                _base->setPosition(
                    Vec2(static_cast<float>(static_cast<double>(_base->getPositionX()) + step), _base->getPositionY()));
                if (strip() > winSize().width - 10.0f * s)
                    _base->setPosition(
                        Vec2(winSize().width - 10.0f * s - last->getPositionX() - last->getContentSize().width,
                             _base->getPositionY()));
            }
        }
    }
    updateItemView();
}

// PORT: -[AlbumMenu updateItemView]  @ 0x0001ca10
void AlbumMenu::updateItemView()
{
    if (!_enabled)
        return;
    const float s = _usingIPad ? 2.0f : 1.0f;
    // Only a few columns of slots exist at a time. Whenever the strip has moved a column off one end, the
    // slots of that column are dropped and a new column is made at the other end.
    while (true)
    {
        Sprite* first      = _items.at(0);
        Sprite* second     = _items.at(1);
        Sprite* secondLast = _items.at(_items.size() - 2);
        Sprite* last       = _items.back();

        if (_base->getPositionX() + first->getPositionX() < -200.0f * s &&
            last->getTag() < static_cast<int>(_monsters.size()) - 1)
        {
            // The first column left the screen: add the next one at the right end.
            _items.eraseObject(first);
            _items.eraseObject(second);
            first->removeFromParentAndCleanup(true);
            second->removeFromParentAndCleanup(true);
            Audio::shared().playEffect("UI Cursor.wav");
            bool upper = true;
            for (int step = 1; step <= 2; ++step)
            {
                auto* slot = Sprite::create("AlbumMenuSlot1.png");
                slot->setPosition(
                    Vec2(10.0f * s + last->getPositionX() + last->getContentSize().width, slotY(upper, s)));
                slot->setAnchorPoint(Vec2::ZERO);
                _base->addChild(slot, 0);
                _items.pushBack(slot);
                slot->setTag(last->getTag() + step);
                if (slot->getTag() < static_cast<int>(_monsters.size()))
                    fillSlot(slot);
                upper = !upper;
            }
            continue;
        }

        if (_base->getPositionX() + last->getPositionX() <= 680.0f * s)
            return;
        if (first->getTag() < 2)
            return;
        // The last column is beyond the right edge: add the previous one at the left end.
        _items.eraseObject(last);
        _items.eraseObject(secondLast);
        last->removeFromParentAndCleanup(true);
        secondLast->removeFromParentAndCleanup(true);
        Audio::shared().playEffect("UI Cursor.wav");
        bool upper = false;
        for (int step = 1; step <= 2; ++step)
        {
            auto* slot = Sprite::create("AlbumMenuSlot1.png");
            slot->setPosition(Vec2(first->getPositionX() - first->getContentSize().width - 10.0f * s, slotY(upper, s)));
            slot->setAnchorPoint(Vec2::ZERO);
            _base->addChild(slot, 0);
            _items.insert(0, slot);
            slot->setTag(first->getTag() - step);
            fillSlot(slot);
            upper = !upper;
        }
    }
}

// PORT: -[AlbumMenu queryXPosition]  @ 0x0001defc
void AlbumMenu::queryXPosition()
{
    if (_enabled && _touching && _hasCurrentTouch)
        _queriedXPosition = _currentTouchLocation.x;
}

// PORT: -[AlbumMenu buyButtonPressed:]  @ 0x0001dfc0
void AlbumMenu::buyButtonPressed(ax::Object* pressed0) {}

// PORT: -[AlbumMenu purchasedMicromonNamed:]  @ 0x0001dfc4
void AlbumMenu::purchasedMicromonNamed(const std::string& named0)
{
    int index = -1;
    for (size_t i = 0; i < _monsters.size(); ++i)
    {
        if (objc::str(_monsters[i]) == named0)
        {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index < 0)
        return;
    Node* slot = _base->getChildByTag(index);
    if (!slot)
        return;
    // The slot's badge switches to "captured".
    auto* badge = dynamic_cast<Sprite*>(slot->getChildByTag(0x1c8));
    auto* fresh = Sprite::create("AlbumMenuCaptured.png");
    badge->setTexture(fresh->getTexture());
    badge->setTextureRect(fresh->getTextureRect());
}

// PORT: -[AlbumMenu enable]  @ 0x0001e0d0
void AlbumMenu::enable()
{
    _enabled          = true;
    _mayTriggerButton = false;
}

// PORT: -[AlbumMenu disable]  @ 0x0001e0f4
void AlbumMenu::disable()
{
    _enabled          = false;
    _mayTriggerButton = false;
}

}  // namespace mm
