#include "game/RewardBoard.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "stubs/GKNexus.h"
#include "stubs/OnlineArena.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[RewardBoard init]  @ 0x00020a68
bool RewardBoard::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"rewardboard"]: Axmol has no disposal pools.
    auto* gd          = GameData::sharedData();
    _usingIPad        = gd->ipad();
    _totalRewards     = static_cast<int>(asList(at(gd->supportData(), "Rewards")).size());
    _savedBGM         = gd->tempBGMBeingPlayed();
    _usingOnlineArena = false;
    GKNexus::sharedNexus()->authenticateLocalPlayer();
    GKNexus::sharedNexus()->getBattlePointsForLocalPlayer();
    loadBackground();
    loadBackgroundIcons();
    loadBars();
    loadInitialMenu();
    return true;
}

// PORT: -[RewardBoard onEnter]  @ 0x00020c94
void RewardBoard::onEnter()
{
    ax::Layer::onEnter();
    // The arena may have changed the music while this screen was in the background.
    if (GameData::sharedData()->tempBGMBeingPlayed() != _savedBGM)
    {
        Audio::shared().playBackgroundMusic(_savedBGM);
        GameData::sharedData()->setTempBGMBeingPlayed(_savedBGM);
    }
    if (_usingOnlineArena)
    {
        _initialMenu->setVisible(true);
        _usingOnlineArena = false;
    }
}

// PORT: -[RewardBoard loadBackground]  @ 0x00020dc0
void RewardBoard::loadBackground()
{
    _background = Sprite::create("OnlineArenaBG3.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (_usingIPad)
        _background->setScale(1.3f);
}

// PORT: -[RewardBoard loadBackgroundIcons]  @ 0x00020e8c
void RewardBoard::loadBackgroundIcons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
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
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[RewardBoard loadBars]  @ 0x00021084
void RewardBoard::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);

    auto* header = Sprite::create("RewardsHeader.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));
    header->setPosition(Vec2(_usingIPad ? 16.0f : 8.0f, winSize().height - (_usingIPad ? 4.0f : 2.0f)));
    addChild(header, 2000);
    _bars->setBottomText("The more battles you win, the bigger the reward!");
}

// PORT: -[RewardBoard loadInitialMenu]  @ 0x00021218
void RewardBoard::loadInitialMenu()
{
    auto* claim =
        MenuItemImage::create("ClaimRewards1.png", "ClaimRewards2.png", [this](ax::Object*) { toRewardsPressed(); });
    auto* arena =
        MenuItemImage::create("EnterArena1.png", "EnterArena2.png", [this](ax::Object*) { toArenaPressed(); });
    _initialMenu = Menu::create(claim, arena, nullptr);
    _initialMenu->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    _initialMenu->alignItemsVerticallyWithPadding(_usingIPad ? 60.0f : 30.0f);
    addChild(_initialMenu, 1000);
}

// PORT: -[RewardBoard loadMenu]  @ 0x000213c4
void RewardBoard::loadMenu()
{
    for (auto* slot : _slots)
        slot->removeFromParentAndCleanup(true);
    _slots.clear();

    // Four boxes per page, in two columns and two rows.
    const int scale = _usingIPad ? 2 : 1;
    int column      = 0;
    int row         = 0;
    for (int id = _firstIndexBeingDisplayed; id <= _lastIndexBeingDisplayed; ++id)
    {
        auto* box      = mm::create<RewardBox>([&](RewardBox* o) { return o->initWithRewardID(id); });
        const int rowY = _usingIPad ? (row * -120 + 245) * scale : (row * -115 + 215) * scale;
        const float x =
            winSize().width * 0.5f - static_cast<float>(scale * 102) + static_cast<float>(column * scale * 210);
        box->setPosition(Vec2(x, static_cast<float>(rowY)));
        addChild(box, 100);
        _slots.pushBack(box);
        if (column > 0)
        {
            ++row;
            column = 0;
        }
        else
        {
            ++column;
        }
    }
}

// PORT: -[RewardBoard loadArrows]  @ 0x000216c4
void RewardBoard::loadArrows()
{
    _rightArrow = MenuItemImage::create("CPArrow1.png", "CPArrow2.png", [this](ax::Object*) { rightPressed(); });
    _leftArrow  = MenuItemImage::create("CPArrow1.png", "CPArrow2.png", [this](ax::Object*) { leftPressed(); });
    static_cast<Sprite*>(_leftArrow->getNormalImage())->setFlippedX(true);
    static_cast<Sprite*>(_leftArrow->getSelectedImage())->setFlippedX(true);

    const float scale = _usingIPad ? 2.0f : 1.0f;
    if (!_usingIPad)
    {
        _rightArrow->setPosition(Vec2(winSize().width - 26.0f * scale, 160.0f * scale));
        _leftArrow->setPosition(Vec2(26.0f * scale, 145.0f * scale));
    }
    else
    {
        _rightArrow->setPosition(Vec2(winSize().width - 26.0f * scale, 185.0f * scale));
        _leftArrow->setPosition(Vec2(26.0f * scale, 185.0f * scale));
    }
    _arrowsMenu = Menu::create(_leftArrow, _rightArrow, nullptr);
    _arrowsMenu->setPosition(Vec2::ZERO);
    addChild(_arrowsMenu, 10);

    // An arrow is dimmed when there is no page in its direction.
    mm::setItemImagesOpacity(_leftArrow, _firstIndexBeingDisplayed > 0 ? 255 : 30);
    mm::setItemImagesOpacity(_rightArrow, _lastIndexBeingDisplayed < _totalRewards - 1 ? 255 : 30);
}

// PORT: -[RewardBoard buttonPressed:]  @ 0x000219e4
void RewardBoard::buttonPressed(ax::Object* pressed0)
{
    // Does nothing in the original.
}

// PORT: -[RewardBoard toRewardsPressed]  @ 0x000219e8
void RewardBoard::toRewardsPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _initialMenu->setVisible(false);
    _firstIndexBeingDisplayed = 0;
    _lastIndexBeingDisplayed  = std::min(_totalRewards - 1, 3);
    loadMenu();
    if (_totalRewards < 5)
        return;
    loadArrows();
}

// PORT: -[RewardBoard toArenaPressed]  @ 0x00021aa8
void RewardBoard::toArenaPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _initialMenu->setVisible(false);
    _usingOnlineArena = true;
    if (auto* arena = OnlineArena::scene())
        Director::getInstance()->pushScene(arena);
}

// PORT: -[RewardBoard rightPressed]  @ 0x00021b68
void RewardBoard::rightPressed()
{
    if (_lastIndexBeingDisplayed >= _totalRewards - 1)
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    _firstIndexBeingDisplayed += 4;
    _lastIndexBeingDisplayed = std::min(_lastIndexBeingDisplayed + 4, _totalRewards - 1);
    loadMenu();
    mm::setItemImagesOpacity(_leftArrow, _firstIndexBeingDisplayed > 0 ? 255 : 30);
    mm::setItemImagesOpacity(_rightArrow, _lastIndexBeingDisplayed < _totalRewards - 1 ? 255 : 30);
}

// PORT: -[RewardBoard leftPressed]  @ 0x00021c78
void RewardBoard::leftPressed()
{
    if (_firstIndexBeingDisplayed < 1)
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    const int oldFirst        = _firstIndexBeingDisplayed;
    _firstIndexBeingDisplayed = oldFirst - 4;
    _lastIndexBeingDisplayed  = std::min(_totalRewards - 1, oldFirst - 1);
    loadMenu();
    mm::setItemImagesOpacity(_leftArrow, _firstIndexBeingDisplayed > 0 ? 255 : 30);
    mm::setItemImagesOpacity(_rightArrow, _lastIndexBeingDisplayed < _totalRewards - 1 ? 255 : 30);
}

// PORT: -[RewardBoard repositionScrollingTexture]  @ 0x00021d80
void RewardBoard::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[RewardBoard barsWantToBuyDiamonds]  @ 0x00021e5c
void RewardBoard::barsWantToBuyDiamonds()
{
    Audio::shared().playEffect("UI Open Menu.wav");
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())
        Director::getInstance()->pushScene(scene);
}

// PORT: -[RewardBoard barsWantToBuyGold]  @ 0x00021ee8
void RewardBoard::barsWantToBuyGold()
{
    Audio::shared().playEffect("UI Open Menu.wav");
    if (auto* scene = PremiumShop::sceneForBuyingGold())
        Director::getInstance()->pushScene(scene);
}

// PORT: -[RewardBoard barsCloseButtonPressed]  @ 0x00021f74
void RewardBoard::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Close Menu.wav");
    if (_initialMenu->isVisible())
    {
        Director::getInstance()->popScene();
        return;
    }
    // Back from the reward list to the first menu.
    _initialMenu->setVisible(true);
    for (auto* slot : _slots)
        slot->removeFromParentAndCleanup(true);
    _slots.clear();
    if (_arrowsMenu)
    {
        _arrowsMenu->removeFromParentAndCleanup(true);
        _arrowsMenu = nullptr;
    }
}

// PORT: +[RewardBoard scene]  @ 0x00020a18
ax::Scene* RewardBoard::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<RewardBoard>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
