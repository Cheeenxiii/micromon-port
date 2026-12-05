#include "game/FriendSlot.h"

#include "core/Compat.h"
#include "game/All.h"
#include "game/MicroBoards.h"

using namespace ax;

namespace mm
{
// PORT: -[FriendSlot initWithPlayerID:andAlias:andIndex:]  @ 0x000d7558
bool FriendSlot::initWithPlayerIDAndAliasAndIndex(const std::string& id0, const std::string& alias1, int index2)
{
    if (!ax::Layer::init())
        return false;
    _playerID = id0;
    _alias    = alias1;
    _index    = index2;
    load();
    return true;
}

// PORT: -[FriendSlot request:finishedWithData:]  @ 0x000d761c
void FriendSlot::requestFinishedWithData(WebRequest* request0, const std::string& data1)
{
    if (_profileRequest != request0)
        return;
    request0->release();
    _profileRequest     = nullptr;
    const int score     = MicroBoards::parseProfileForScore(data1);
    const int victories = MicroBoards::parseProfileForVictories(data1);
    const int defeats   = MicroBoards::parseProfileForDefeats(data1);
    _battlePointsLabel->setString(nsformat("%d", score));
    _victoriesLabel->setString(nsformat("%d", victories));
    _battlesLabel->setString(nsformat("%d", defeats + victories));
    _rotator->setVisible(false);
    _battlesLabel->setVisible(true);
    _victoriesLabel->setVisible(true);
    _battlePointsLabel->setVisible(true);
}

// PORT: -[FriendSlot request:failedWithError:]  @ 0x000d77c4
void FriendSlot::requestFailedWithError(WebRequest* request0, offline::Error* error1)
{
    // The statistics stay hidden and the rotator keeps spinning.
    if (_profileRequest != request0)
        return;
    request0->release();
    _profileRequest = nullptr;
}

// PORT: -[FriendSlot load]  @ 0x000d77f8
void FriendSlot::load()
{
    auto* gd = GameData::sharedData();
    _slot    = Sprite::create("FriendListSlot.png");
    _slot->setPosition(Vec2::ZERO);
    addChild(_slot, 0);
    // The slot's own image is invisible; only what is drawn on it shows.
    _slot->setOpacity(0);
    const Size slotSize = _slot->getContentSize();

    if (!gd->isNormalText(_alias))
    {
        // PORT: the original uses the system font HiraKakuProN-W3 (11 pt, 22 on iPad) for aliases outside the
        // game's own character set; only the game's KKK.ttf is available.
        _japaneseNameLabel = Label::createWithTTF(_alias, "KKK.ttf", gd->ipad() ? 22.0f : 11.0f);
        _japaneseNameLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
        _japaneseNameLabel->setPosition(
            Vec2(gd->ipad() ? 10.0f : 5.0f, slotSize.height - (gd->ipad() ? 24.0f : 12.0f)));
        _slot->addChild(_japaneseNameLabel, 0);
    }
    else
    {
        _nameLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", _alias);
        _nameLabel->setAnchorPoint(Vec2(0.0f, 1.0f));
        _nameLabel->setPosition(Vec2(gd->ipad() ? 10.0f : 5.0f, slotSize.height - (gd->ipad() ? 18.0f : 9.0f)));
        _slot->addChild(_nameLabel, 0);
    }

    // The statistics start at 0, with the original's 0 → "o" swap for these labels.
    const std::string zero = replaceAll(nsformat("%d", 0), "0", "o");
    const float statsY     = slotSize.height - (gd->ipad() ? 18.0f : 9.0f);
    _battlePointsLabel     = Label::createWithBMFont("KarnivoreBlack22.fnt", zero);
    _battlePointsLabel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _battlePointsLabel->setPosition(Vec2(gd->ipad() ? 284.0f : 142.0f, statsY));
    _slot->addChild(_battlePointsLabel, 0);

    _battlesLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", zero);
    _battlesLabel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _battlesLabel->setPosition(Vec2(gd->ipad() ? 434.0f : 217.0f, statsY));
    _slot->addChild(_battlesLabel, 0);

    _victoriesLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", zero);
    _victoriesLabel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _victoriesLabel->setPosition(Vec2(gd->ipad() ? 560.0f : 280.0f, statsY));
    _slot->addChild(_victoriesLabel, 0);

    auto* challenge = MenuItemImage::create("FriendListInvite1.png", "FriendListInvite2.png",
                                            [this](ax::Object*) { challengePressed(); });
    challenge->setAnchorPoint(Vec2(1.0f, 0.5f));
    challenge->setPosition(Vec2(slotSize.width - (gd->ipad() ? 10.0f : 5.0f), slotSize.height * 0.5f));
    auto* menu = Menu::create(challenge, nullptr);
    menu->setPosition(Vec2::ZERO);
    _slot->addChild(menu, 2);

    _profileRequest = MicroBoards::getProfileForPlayerWithDelegate(_playerID, this);
    AX_SAFE_RETAIN(_profileRequest);

    _rotator = Sprite::create("MiniRotator.png");
    _rotator->setPosition(Vec2(slotSize.width * 0.5f, _slot->getContentSize().height * 0.5f));
    _slot->addChild(_rotator, 3);
    _rotator->runAction(RepeatForever::create(RotateBy::create(0.75f, 360.0f)));

    // The statistics stay hidden until the profile arrives.
    _victoriesLabel->setVisible(false);
    _battlesLabel->setVisible(false);
    _battlePointsLabel->setVisible(false);
}

// PORT: -[FriendSlot challengePressed]  @ 0x000d8174
// The slot sits in the list's menu node, which is a child of the friend list.
void FriendSlot::challengePressed()
{
    static_cast<FriendList*>(getParent()->getParent())->challengeButtonPressedForPlayerAtIndex(_index);
}

// PORT: -[FriendSlot dealloc]  @ 0x000d81b8
FriendSlot::~FriendSlot()
{
    // The port's requests outlive the release: stop the callback to a freed slot.
    if (_profileRequest)
    {
        _profileRequest->cancel();
        _profileRequest->setDelegate(nullptr);
        _profileRequest->release();
        _profileRequest = nullptr;
    }
}

}  // namespace mm
