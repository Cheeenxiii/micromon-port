#include "game/FriendList.h"

#include "core/Audio.h"
#include "game/All.h"
#include "game/GKNexus.h"

using namespace ax;

namespace mm
{
// PORT: -[FriendList init]  @ 0x001b1a88
bool FriendList::init()
{
    if (!ax::Layer::init())
        return false;
    _exiting = false;
    loadBackground();
    loadBackIcons();
    loadStatusLabel();
    loadBars();
    start();
    schedule([this](float) { spawnDot(); }, 0.65f, "spawnDot");
    return true;
}

// PORT: -[FriendList spawnDot]  @ 0x001b1c04
// A dot that slides along the status bar from the left edge to past the right edge.
void FriendList::spawnDot()
{
    auto* gd  = GameData::sharedData();
    auto* dot = Sprite::create("ProfileCreationDot.png");
    dot->setPosition(Vec2(gd->ipad() ? 324.0f : 162.0f, winSize().height - (gd->ipad() ? 46.0f : 23.0f)));
    addChild(dot, 1000);
    const float endX = winSize().width + (gd->ipad() ? 20.0f : 10.0f);
    dot->runAction(Sequence::create(MoveTo::create(0.4f, Vec2(endX, dot->getPositionY())),
                                    CallFuncN::create([this](Node* node) { killNode(node); }), nullptr));
    dot->setScale(1.3f);
}

// PORT: -[FriendList killNode:]  @ 0x001b1e70
void FriendList::killNode(ax::Node* node0)
{
    // Once the screen is leaving, the dots are left to the scene teardown.
    if (!_exiting)
        node0->removeFromParentAndCleanup(true);
    // (TFLog "SUPPPPP!!!" dropped)
}

// PORT: -[FriendList onExit]  @ 0x001b1eb8
void FriendList::onExit()
{
    // (TFLog "Exiting..." dropped)
    _exiting = true;
    unschedule("spawnDot");
    ax::Layer::onExit();
    // (TFLog "Exited..." dropped)
}

// PORT: -[FriendList loadBackIcons]  @ 0x001b1f84
void FriendList::loadBackIcons()
{
    // A huge tiled copy of the texture that scrolls diagonally behind the screen.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[FriendList repositionScrollingTexture]  @ 0x001b20e8
void FriendList::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[FriendList start]  @ 0x001b21c4
void FriendList::start()
{
    // Offline the local player is never authenticated: the status bar says so and nothing is requested.
    if (GKNexus::sharedNexus()->isLocalPlayerAuthenticated())
    {
        _statusLabel->setString("Retrieving friend list...");
        auto* player = gamekit::LocalPlayer::localPlayer();
        if (!player->isAuthenticated())
            return;
        // The error is ignored: without a list, the status stays at "Retrieving friend list...".
        player->loadFriendsWithCompletionHandler(
            [self = ax::RefPtr<FriendList>(this)](const std::vector<std::string>* friendIDs, offline::Error*) {
            if (friendIDs)
                self->friendsLoaded(*friendIDs);
        });
    }
    else
        _statusLabel->setString("You are not authenticated to Game Center.");
}

// PORT: -[FriendList loadBackground]  @ 0x001b22e8
void FriendList::loadBackground()
{
    auto* gd        = GameData::sharedData();
    auto* bg        = Sprite::create("OnlineArenaBG3.png");
    const auto size = winSize();
    bg->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    addChild(bg, 0);

    auto* title = Sprite::create("FriendListTitle.png");
    title->setPosition(Vec2(size.width * 0.5f, gd->ipad() ? 650.0f : 260.0f));
    addChild(title, 0);

    _table = Sprite::create("FriendListTable.png");
    _table->setPosition(Vec2(size.width * 0.5f, gd->ipad() ? 337.5f : 135.0f));
    addChild(_table, 0);

    auto* tag = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(gd->ipad() ? 10.0f : 5.0f, size.height - (gd->ipad() ? 12.5f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[FriendList loadStatusLabel]  @ 0x001b2638
void FriendList::loadStatusLabel()
{
    auto* gd   = GameData::sharedData();
    _statusBar = Sprite::create("FriendListStatusBar.png");
    _statusBar->setPosition(Vec2(winSize().width * 0.5f, gd->ipad() ? 320.0f : 160.0f));
    addChild(_statusBar, 10);

    _statusLabel       = Label::createWithBMFont("KarnivoreBlack22.fnt", "");
    const auto barSize = _statusBar->getContentSize();
    _statusLabel->setPosition(Vec2(barSize.width * 0.5f, barSize.height * 0.5f));
    _statusBar->addChild(_statusLabel, 0);
    _statusLabel->setScale(0.75f);
}

// PORT: -[FriendList loadMenu]  @ 0x001b2824
// One page of up to four friend slots, from the top down.
void FriendList::loadMenu()
{
    if (_menu)
    {
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }
    _menu = Node::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 2);

    auto* gd = GameData::sharedData();
    for (int index = _firstIndex, row = 0; index < _lastIndex; ++index, ++row)
    {
        const auto& player = _loadedFriendObjects.at(index);
        auto* slot         = mm::create<FriendSlot>(
            [&](FriendSlot* o) { return o->initWithPlayerIDAndAliasAndIndex(player.playerID, player.alias, index); });
        const float x = winSize().width * 0.5f;
        if (gd->ipad())
            slot->setPosition(Vec2(x, static_cast<float>(440 - 86 * row)));
        else
            slot->setPosition(Vec2(x, static_cast<float>(187 - 43 * row)));
        _menu->addChild(slot, 0);
    }
}

// PORT: -[FriendList loadBars]  @ 0x001b2b00
void FriendList::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
}

// PORT: -[FriendList loadArrowMenu]  @ 0x001b2b94
void FriendList::loadArrowMenu()
{
    auto* gd   = GameData::sharedData();
    _leftArrow = MenuItemImage::create("FriendListArrow1.png", "FriendListArrow2.png",
                                       [this](ax::Object*) { leftArrowPressed(); });
    static_cast<Sprite*>(_leftArrow->getNormalImage())->setFlippedX(true);
    static_cast<Sprite*>(_leftArrow->getSelectedImage())->setFlippedX(true);
    _rightArrow = MenuItemImage::create("FriendListArrow1.png", "FriendListArrow2.png",
                                        [this](ax::Object*) { rightArrowPressed(); });
    _leftArrow->setPosition(Vec2(gd->ipad() ? 40.0f : 20.0f, gd->ipad() ? 310.0f : 155.0f));
    _rightArrow->setPosition(Vec2(winSize().width - (gd->ipad() ? 40.0f : 20.0f), _leftArrow->getPositionY()));
    auto* menu = Menu::create(_leftArrow, _rightArrow, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 10);
    refreshArrows();
}

// PORT: -[FriendList refreshArrows]  @ 0x001b2e24
// An arrow that has nowhere to go is dimmed and disabled.
void FriendList::refreshArrows()
{
    const bool atStart = _firstIndex < 1;
    mm::setItemImagesOpacity(_leftArrow, atStart ? 100 : 255);
    _leftArrow->setEnabled(!atStart);
    const bool atEnd = _loadedFriendObjects.size() <= static_cast<size_t>(_lastIndex);
    mm::setItemImagesOpacity(_rightArrow, atEnd ? 100 : 255);
    _rightArrow->setEnabled(!atEnd);
}

// PORT: -[FriendList leftArrowPressed]  @ 0x001b2f10
void FriendList::leftArrowPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _firstIndex = std::max(_firstIndex - 4, 0);
    _lastIndex  = static_cast<int>(std::min(static_cast<size_t>(_firstIndex + 4), _loadedFriendObjects.size()));
    refreshArrows();
    loadMenu();
}

// PORT: -[FriendList rightArrowPressed]  @ 0x001b2fc4
void FriendList::rightArrowPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _firstIndex += 4;
    _lastIndex = static_cast<int>(std::min(static_cast<size_t>(_firstIndex + 4), _loadedFriendObjects.size()));
    refreshArrows();
    loadMenu();
}

// PORT: -[FriendList friendsLoaded:]  @ 0x001b3070
void FriendList::friendsLoaded(const std::vector<std::string>& loaded0)
{
    _loadedFriendIDs = loaded0;
    _statusLabel->setString("Loading friend information...");
    gamekit::loadPlayersForIdentifiers(
        _loadedFriendIDs,
        [self = ax::RefPtr<FriendList>(this)](const std::vector<gamekit::Player>* players, offline::Error* error) {
        if (error)
        {
            Audio::shared().playEffect("UI Error.wav");
            self->_statusLabel->setString(self->_loadedFriendIDs.empty() ? "You don't seem to have any friends!"
                                                                         : "Unable to load friend information!");
            self->_statusLabel->setColor(Color3B(255, 0, 0));
            // (TFLog with the error's description dropped)
        }
        // The two checks are independent: a list that arrives along with an error is still shown.
        if (players)
        {
            self->_loadedFriendObjects = *players;
            self->_firstIndex          = 0;
            self->_lastIndex           = static_cast<int>(std::min<size_t>(self->_loadedFriendIDs.size(), 4));
            self->_statusLabel->setString("Displaying friends...");
            self->_statusBar->setVisible(false);
            Audio::shared().playEffect("UI Select Option.wav");
            self->loadMenu();
            self->loadArrowMenu();
        }
    });
}

// The tail scoresLoaded:, battlesLoaded: and victoriesLoaded: share: once all three lists have arrived,
// show the first page.
void FriendList::showFriendsWhenAllLoaded()
{
    if (_loadedFriendScores.size() == _loadedFriendBattles.size() &&
        _loadedFriendBattles.size() == _loadedFriendVictories.size())
    {
        _firstIndex = 0;
        _lastIndex  = static_cast<int>(std::min<size_t>(_loadedFriendObjects.size(), 4));
        loadMenu();
        loadArrowMenu();
        _statusLabel->setString("Displaying friends...");
        _statusBar->setVisible(false);
        Audio::shared().playEffect("UI Select Option.wav");
    }
}

// PORT: -[FriendList scoresLoaded:]  @ 0x001b3368
void FriendList::scoresLoaded(const ax::ValueVector& loaded0)
{
    if (loaded0.size() != _loadedFriendObjects.size())
    {
        Audio::shared().playEffect("UI Error.wav");
        _statusLabel->setString("Failed processing friend statistics!");
        _statusLabel->setColor(Color3B(255, 0, 0));
        return;
    }
    _loadedFriendScores = loaded0;
    // (TFLog "scores" count dropped)
    showFriendsWhenAllLoaded();
}

// PORT: -[FriendList battlesLoaded:]  @ 0x001b35b0
void FriendList::battlesLoaded(const ax::ValueVector& loaded0)
{
    if (loaded0.size() != _loadedFriendObjects.size())
    {
        Audio::shared().playEffect("UI Error.wav");
        _statusLabel->setString("Failed processing friend statistics!");
        _statusLabel->setColor(Color3B(255, 0, 0));
        return;
    }
    _loadedFriendBattles = loaded0;
    // (TFLog "battles" count dropped)
    showFriendsWhenAllLoaded();
}

// PORT: -[FriendList victoriesLoaded:]  @ 0x001b37f8
void FriendList::victoriesLoaded(const ax::ValueVector& loaded0)
{
    if (loaded0.size() != _loadedFriendObjects.size())
    {
        Audio::shared().playEffect("UI Error.wav");
        _statusLabel->setString("Failed processing friend statistics!");
        _statusLabel->setColor(Color3B(255, 0, 0));
        return;
    }
    _loadedFriendVictories = loaded0;
    // (TFLog "victories" count dropped)
    showFriendsWhenAllLoaded();
}

// PORT: -[FriendList challengeButtonPressedForPlayerAtIndex:]  @ 0x001b3a44
// The challenge is not started here: the online arena picks the invited player up when this screen is popped
// and opens the friendly match search.
void FriendList::challengeButtonPressedForPlayerAtIndex(int index0)
{
    auto* gd = GameData::sharedData();
    gd->setFriendlyMatch(true);
    Audio::shared().playEffect("UI Select Option.wav");
    gd->setWillInvitePlayerAtOnlineArena(true);
    gd->setPlayerToInvite(_loadedFriendObjects.at(index0));
    Director::getInstance()->popScene();
}

// PORT: -[FriendList friendSlotPressed:]  @ 0x001b3b48
// Same as the challenge button, for the slot whose tag is the friend's index.
void FriendList::friendSlotPressed(ax::Node* pressed0)
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd = GameData::sharedData();
    gd->setWillInvitePlayerAtOnlineArena(true);
    gd->setPlayerToInvite(_loadedFriendObjects.at(pressed0->getTag()));
    Director::getInstance()->popScene();
}

// PORT: -[FriendList barsCloseButtonPressed]  @ 0x001b3c34
void FriendList::barsCloseButtonPressed()
{
    Director::getInstance()->popScene();
}

// PORT: +[FriendList scene]  @ 0x001b1a38
ax::Scene* FriendList::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<FriendList>());
    return scene;
}

}  // namespace mm
