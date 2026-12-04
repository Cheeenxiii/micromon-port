#include "game/MLinkerDatabase.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
MLinkerDatabase::~MLinkerDatabase()
{
    AX_SAFE_RELEASE(_slotOverlay);
}

// PORT: -[MLinkerDatabase init]  @ 0x0017b6d0
bool MLinkerDatabase::init()
{
    if (!Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadScroller();
    loadSlots();
    loadArrows();
    updateArrows();
    return true;
}

// PORT: -[MLinkerDatabase onEnter]  @ 0x0017b7b4
void MLinkerDatabase::onEnter()
{
    Layer::onEnter();
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
        linker->setComment("Micromon database.");
}

// PORT: -[MLinkerDatabase loadBackground]  @ 0x0017b810
void MLinkerDatabase::loadBackground()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _background   = Sprite::create("General_MLinkerDialog.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(Vec2(winSize().width, winSize().height * 0.5f - 3.0f * m));
    addChild(_background, 0);

    auto* title = Sprite::create("MLinkerDatabaseTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(26.0f * m, _background->getContentSize().height - 10.0f * m));
    _background->addChild(title, 1);
}

// PORT: -[MLinkerDatabase loadScroller]  @ 0x0017b9fc
void MLinkerDatabase::loadScroller()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    if (_scroller)
    {
        _scroller->removeFromParentAndCleanup(true);
        _scroller = nullptr;
    }
    _scroller = mm::create<PROVerticalScroller>();
    _scroller->loadGraphicsWithBarAndButtonAndCursor("General_ScrollerBG.png", "General_ScrollerArrowUp",
                                                     "General_ScrollerCursor.png");
    _scroller->loadDataWithHeightAndElementsAndIndex(107.5f * m, numberOfScrollerSteps(), 0);
    addChild(_scroller, 10);
    _scroller->setPosition(Vec2(winSize().width - 35.0f * m, winSize().height * 0.5f - 5.0f * m));
}

// PORT: -[MLinkerDatabase loadSlots]  @ 0x0017bbd0
void MLinkerDatabase::loadSlots()
{
    auto* gd       = GameData::sharedData();
    const float m  = _usingIPad ? 2.0f : 1.0f;
    _selectedIndex = -1;
    if (_slotsMenu)
    {
        _slotsMenu->removeFromParentAndCleanup(true);
        _slotsMenu = nullptr;
    }
    _slotsMenu = Menu::create();
    _slotsMenu->setPosition(Vec2::ZERO);
    _background->addChild(_slotsMenu, 0);

    const ValueVector& order    = asList(at(gd->mobimon(), "MICROMON_ORDER"));
    const ValueVector& captured = asList(at(gd->playerData(), "CapturedMicromon"));
    const ValueVector& seen     = asList(at(gd->playerData(), "SeenMicromon"));
    const int count             = static_cast<int>(order.size());

    // Three slots per row, three rows per page; the scroller moves by one row.
    const int first = _scroller->index() * 3;
    const int last  = std::min(first + 9, count);
    std::string pad = "00";
    for (int idx = first; idx < last; ++idx)
    {
        const int row = (idx - first) / 3;
        const int col = (idx - first) % 3;

        auto* slot          = MenuItemImage::create("MLinkerDatabaseSlot1.png", "MLinkerDatabaseSlot2.png",
                                                    [this](ax::Object* sender) { slotPressed(sender); });
        const Size slotSize = slot->getContentSize();
        slot->setPosition(
            Vec2(43.0f * m + col * (slotSize.width + 4.0f * m), 182.0f * m - row * (slotSize.height + 4.0f * m)));
        _slotsMenu->addChild(slot);

        auto* info = Sprite::create("MLinkerDatabaseSlotInfoOverlay.png");
        info->setAnchorPoint(Vec2(0.5f, 0.5f));
        info->setPosition(Vec2(slotSize.width * 0.5f, static_cast<float>(slotSize.height * 0.5f - 1.0 * m)));
        slot->addChild(info, 100);

        // The number is padded to three digits.
        if (idx > 8)
        {
            if (pad.size() == 2)
                pad = "0";
            else if (idx >= 99 && pad.size() == 1)
                pad = "";
        }
        auto* number = Label::createWithBMFont("Karnivore24.fnt", nsformat("MCR-%@%d", pad, idx + 1));
        number->setScale(0.5f);
        number->setAnchorPoint(Vec2::ZERO);
        number->setPosition(Vec2(5.0f * m, 48.0f * m));
        slot->addChild(number, 0x65);

        const std::string name = objc::str(at(order, static_cast<size_t>(idx)));
        auto* nameLabel        = Label::createWithBMFont("KarnivoreBlack22.fnt", name);
        nameLabel->setScale(0.5f);
        nameLabel->setAnchorPoint(Vec2::ZERO);
        nameLabel->setPosition(Vec2(5.0f * m, 2.0f * m));
        slot->addChild(nameLabel, 0x65);

        const bool isCaptured = objc::containsObject(captured, Value(name));
        const bool isSeen     = objc::containsObject(seen, Value(name));
        const Vec2 center(slotSize.width * 0.5f, slotSize.height * 0.5f);

        // The captured mark sits in the slot's top right corner.
        auto addMark = [&](const char* file, bool dim) {
            auto* mark = Sprite::create(file);
            mark->setPosition(Vec2(static_cast<float>(slotSize.width - 8.5 * m), slotSize.height - 10.0f * m));
            slot->addChild(mark, 200);
            if (dim)
                mark->setOpacity(0xaa);
        };
        if (!isSeen)
        {
            auto* unknown = Label::createWithBMFont("KarnivoreBlack22.fnt", "???");
            unknown->setScale(0.7f);
            unknown->setAnchorPoint(Vec2(0.5f, 0.5f));
            unknown->setPosition(center);
            slot->addChild(unknown, 0x32);
            // Only a monster that is neither seen nor captured gets the dimmed mark.
            if (!isCaptured)
                addMark("MLinkerDatabaseNotCaptured.png", true);
        }
        else
        {
            auto* portrait = Sprite::create(nsformat("%@_ATB.png", name));
            portrait->setPosition(center);
            slot->addChild(portrait, 0x32);
            portrait->setScale(1.38f);
            if (isCaptured)
                addMark("MLinkerDatabaseCaptured.png", false);
            else
                addMark("MLinkerDatabaseNotCaptured.png", true);
        }
        slot->setTag(idx);
    }
}

// PORT: -[MLinkerDatabase loadArrows]  @ 0x0017c690
void MLinkerDatabase::loadArrows()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    const Size bg = _background->getContentSize();
    _upArrow      = Sprite::create("MLinkerDatabaseUpArrow.png");
    _upArrow->setPosition(Vec2(bg.width * 0.5f - 30.0f * m, bg.height - 30.0f * m));
    _background->addChild(_upArrow, 100);

    _downArrow = Sprite::create("MLinkerDatabaseUpArrow.png");
    _downArrow->setRotation(180.0f);
    _downArrow->setPosition(Vec2(_upArrow->getPosition().x, 20.0f * m));
    _background->addChild(_downArrow, 100);
}

// PORT: -[MLinkerDatabase loadOverlayOnSlot:]  @ 0x0017c864
void MLinkerDatabase::loadOverlayOnSlot(ax::Node* slot0)
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    if (_handCursor)
    {
        _handCursor->removeFromParentAndCleanup(true);
        _handCursor = nullptr;
    }
    if (_slotOverlay)
    {
        _slotOverlay->removeFromParentAndCleanup(true);
        AX_SAFE_RELEASE_NULL(_slotOverlay);
    }
    _slotOverlay = Sprite::create("MLinkerDatabaseSlotOverlay.png");
    if (!slot0)
        return;
    const Size slotSize = slot0->getContentSize();
    _slotOverlay->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
    slot0->addChild(_slotOverlay, 100000);
    _slotOverlay->retain();

    // A hand bobs sideways next to the selected slot.
    _handCursor = Sprite::create("HandCursor.png");
    _handCursor->setAnchorPoint(Vec2(1.0f, 0.0f));
    _slotOverlay->addChild(_handCursor, 1000);
    _handCursor->setPosition(Vec2(-2.0f * m, _slotOverlay->getContentSize().height - 22.0f * m));
    _handCursor->runAction(RepeatForever::create(Sequence::create(
        MoveBy::create(0.4f, Vec2(7.0f * m, 0.0f)), MoveBy::create(0.4f, Vec2(-7.0f * m, 0.0f)), nullptr)));
}

// PORT: -[MLinkerDatabase slotPressed:]  @ 0x0017cb4c
void MLinkerDatabase::slotPressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto* slot    = static_cast<Node*>(pressed0);
    const int tag = slot->getTag();
    loadOverlayOnSlot(slot);
    // A second press on the selected slot opens its entry, if the monster has been seen.
    if (tag == _selectedIndex)
    {
        auto* gd               = GameData::sharedData();
        const std::string name = objc::str(at(asList(at(gd->mobimon(), "MICROMON_ORDER")), static_cast<size_t>(tag)));
        if (!objc::containsObject(asList(at(gd->playerData(), "SeenMicromon")), Value(name)))
        {
            Audio::shared().playEffect("UI Error.wav");
        }
        else
        {
            Audio::shared().playEffect("UI Open Menu.wav");
            _infoDialog = mm::create<MLinkerDatabaseInfoDialog>(
                [&](MLinkerDatabaseInfoDialog* o) { return o->initWithMicromonName(name); });
            _infoDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
            addChild(_infoDialog, 1000);
            gd->setMenuToEnabledValue(_slotsMenu, false);
            gd->setMenuToEnabledValue(_scroller->menu(), false);
            if (auto* linker = dynamic_cast<MLinker*>(getParent()))
            {
                linker->deactivateMenu();
                linker->deactivateBackMenu();
            }
        }
    }
    _selectedIndex = tag;
}

// PORT: -[MLinkerDatabase upButton]  @ 0x0017ce84
void MLinkerDatabase::upButton()
{
    loadSlots();
    updateArrows();
}

// PORT: -[MLinkerDatabase downButton]  @ 0x0017ceb4
void MLinkerDatabase::downButton()
{
    loadSlots();
    updateArrows();
}

// PORT: -[MLinkerDatabase numberOfScrollerSteps]  @ 0x0017cee4
int MLinkerDatabase::numberOfScrollerSteps()
{
    const int count = static_cast<int>(asList(at(GameData::sharedData()->mobimon(), "MICROMON_ORDER")).size());
    int steps       = 1;
    int adjust;
    if (count < 1)
    {
        adjust = -3;
    }
    else
    {
        for (int i = 1; i <= count; ++i)
        {
            if (i % 3 == 0)
                ++steps;
        }
        adjust = (count % 3 == 0) ? -3 : -2;
    }
    int result = steps + adjust;
    if (count < 9)
        result = 1;
    return result;
}

// PORT: -[MLinkerDatabase updateArrows]  @ 0x0017cf90
void MLinkerDatabase::updateArrows()
{
    _upArrow->setVisible(_scroller->index() > 0);
    _downArrow->setVisible(_scroller->index() < numberOfScrollerSteps() - 1);
}

// PORT: -[MLinkerDatabase closeInfoDialog]  @ 0x0017d058
void MLinkerDatabase::closeInfoDialog()
{
    if (_infoDialog)
        _infoDialog->removeFromParentAndCleanup(true);
    _infoDialog = nullptr;
    auto* gd    = GameData::sharedData();
    gd->setMenuToEnabledValue(_slotsMenu, true);
    gd->setMenuToEnabledValue(_scroller->menu(), true);
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
    {
        linker->activateMenu();
        linker->activateBackMenu();
    }
}

}  // namespace mm
