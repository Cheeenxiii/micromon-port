#include "game/ShoppingBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[ShoppingBars init]  @ 0x001cd2ac
bool ShoppingBars::init()
{
    if (!ax::Layer::init())
        return false;
    {
        _usingIPad             = GameData::sharedData()->ipad();
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = false;
        this->loadBars();
        this->loadMenu();
        this->loadCloseButton();
        this->loadDiamonds();
        this->loadGold();
        this->loadBottomLabel();
        this->schedule([this](float dt) {
            (void)dt;
            updateDisplayedData();
        }, 0.08f, "updateDisplayedData");
    }
    return true;
}

// PORT: -[ShoppingBars initForMLinker]  @ 0x001cd3d8
bool ShoppingBars::initForMLinker()
{
    if (!ax::Layer::init())
        return false;
    {
        _usingIPad             = GameData::sharedData()->ipad();
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = false;
        _mLinkerMode           = true;
        this->loadBars();
        this->loadMenu();
        this->loadDiamonds();
        this->loadGold();
        this->schedule([this](float dt) {
            (void)dt;
            updateDisplayedData();
        }, 0.08f, "updateDisplayedData");
    }
    return true;
}

// PORT: -[ShoppingBars initForManual]  @ 0x001cd4f0
bool ShoppingBars::initForManual()
{
    if (!ax::Layer::init())
        return false;
    {
        _usingIPad             = GameData::sharedData()->ipad();
        _decidedChange         = 0;
        _decidedChangeDiamonds = 0;
        _enteredOnce           = false;
        _manualMode            = true;
        this->loadBars();
        this->loadMenu();
        this->loadCloseButton();
        this->loadBottomLabel();
    }
    return true;
}

// PORT: -[ShoppingBars onEnter]  @ 0x001cd5e4
void ShoppingBars::onEnter()
{
    ax::Layer::onEnter();
    if (!_enteredOnce)
    {
        _enteredOnce = true;
        return;
    }
    _displayedGold     = GameData::sharedData()->gold();
    _displayedDiamonds = GameData::sharedData()->diamonds();
    if (_goldLabel)
        _goldLabel->setString(nsformat("%d", _displayedGold));
    if (_diamondsLabel)
        _diamondsLabel->setString(nsformat("%d", _displayedDiamonds));
}

// PORT: -[ShoppingBars loadBars]  @ 0x001cd720
void ShoppingBars::loadBars()
{
    _bars = Sprite::create("MicroWheelBarsTop.png");
    _bars->setAnchorPoint(Vec2::ZERO);
    _bars->setPosition(Vec2::ZERO);
    if (_usingIPad)
    {
        _bars->setAnchorPoint(Vec2(0.0f, 1.0f));
        _bars->setPosition(Vec2(0.0f, winSize().height));
    }
    addChild(_bars, 0);
    if (!_mLinkerMode)
    {
        auto* bottom = Sprite::create("MicroWheelBarsBottom.png");
        bottom->setAnchorPoint(Vec2::ZERO);
        bottom->setPosition(Vec2::ZERO);
        if (_usingIPad)
            bottom->setPosition(Vec2(0.0f, -130.0f));
        _bars->addChild(bottom, -1);
        bottom->setTag(100);
    }
}

// PORT: -[ShoppingBars hideBotBar]  @ 0x001cd8bc
void ShoppingBars::hideBotBar()
{
    if (_bars->getChildByTag(100) == nullptr)
        return;
    _bars->getChildByTag(100)->setVisible(false);
}

// PORT: -[ShoppingBars hideCloseButton]  @ 0x001cd90c
void ShoppingBars::hideCloseButton()
{
    if (_closeButton == nullptr)
        return;
    _closeButton->setVisible(false);
}

// PORT: -[ShoppingBars loadMenu]  @ 0x001cd934
void ShoppingBars::loadMenu()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 2);
}

// PORT: -[ShoppingBars loadCloseButton]  @ 0x001cd9a4
void ShoppingBars::loadCloseButton()
{
    _closeButton = MenuItemImage::create("MicroWheelBarsClose1.png", "MicroWheelBarsClose2.png",
                                         [this](ax::Object*) { closeButtonPressed(); });
    _closeButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    const Size ws = winSize();
    _closeButton->setPosition(Vec2(ws.width - (_usingIPad ? 12.0f : 6.0f), ws.height - (_usingIPad ? 4.0f : 2.0f)));
    _menu->addChild(_closeButton, 0);
}

// PORT: -[ShoppingBars loadDiamonds]  @ 0x001cdb2c
void ShoppingBars::loadDiamonds()
{
    _displayedDiamonds = GameData::sharedData()->diamonds();
    auto* icon         = Sprite::create("MicroWheelBarsDiamond.png");
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    const Size ws = winSize();
    float x, y;
    if (!_mLinkerMode)
    {
        if (!_usingIPad)
        {
            x = GameData::sharedData()->iphone5() ? 175.0f : 130.0f;
            y = ws.height - 2.0f;
        }
        else
        {
            x = 320.0f;
            y = ws.height - 4.0f;
        }
    }
    else if (!_usingIPad)
    {
        x = ws.width - 310.0f;
        y = ws.height - 2.0f;
    }
    else
    {
        x = ws.width - 620.0f;
        y = ws.height - 4.0f;
    }
    icon->setPosition(Vec2(x, y));
    addChild(icon, 1);

    _buyDiamondsButton = MenuItemImage::create("MicroWheelBarsDiamondPlus1.png", "MicroWheelBarsDiamondPlus2.png",
                                               [this](ax::Object*) { buyDiamondsButtonPressed(); });
    _buyDiamondsButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    _buyDiamondsButton->setPosition(
        Vec2(icon->getPosition().x + (_usingIPad ? 290.0f : 145.0f), ws.height - (_usingIPad ? 16.0f : 8.0f)));
    _menu->addChild(_buyDiamondsButton, 0);

    _diamondsLabel = Label::createWithBMFont("Karnivore20Yellow.fnt", nsformat("%d", _displayedDiamonds));
    _diamondsLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    _diamondsLabel->setPosition(_usingIPad ? Vec2(114.0f, 16.0f) : Vec2(57.0f, 8.0f));
    icon->addChild(_diamondsLabel, 0);
}

// PORT: -[ShoppingBars loadGold]  @ 0x001cdff4
void ShoppingBars::loadGold()
{
    _displayedGold = GameData::sharedData()->gold();
    auto* icon     = Sprite::create("ShoppingBarsGold.png");
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    const Size ws = winSize();
    float x, y;
    if (!_mLinkerMode)
    {
        if (!_usingIPad)
        {
            x = GameData::sharedData()->iphone5() ? 340.0f : 280.0f;
            y = ws.height - 2.0f;
        }
        else
        {
            x = 650.0f;
            y = ws.height - 4.0f;
        }
    }
    else if (!_usingIPad)
    {
        x = ws.width - 155.0f;
        y = ws.height - 2.0f;
    }
    else
    {
        x = ws.width - 310.0f;
        y = ws.height - 4.0f;
    }
    icon->setPosition(Vec2(x, y));
    addChild(icon, 1);

    _buyGoldButton = MenuItemImage::create("ShoppingBarsBuyGold1.png", "ShoppingBarsBuyGold2.png",
                                           [this](ax::Object*) { buyGoldButtonPressed(); });
    _buyGoldButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    _buyGoldButton->setPosition(
        Vec2(icon->getPosition().x + (_usingIPad ? 290.0f : 145.0f), ws.height - (_usingIPad ? 18.0f : 9.0f)));
    _menu->addChild(_buyGoldButton, 0);

    _goldLabel = Label::createWithBMFont("Karnivore20White.fnt", nsformat("%d", _displayedGold));
    _goldLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    _goldLabel->setPosition(_usingIPad ? Vec2(110.0f, 16.0f) : Vec2(57.0f, 8.0f));
    icon->addChild(_goldLabel, 0);
}

// PORT: -[ShoppingBars loadBottomLabel]  @ 0x001ce4bc
void ShoppingBars::loadBottomLabel()
{
    _bottomLabel = Label::createWithBMFont("Karnivore20White.fnt", "");
    _bottomLabel->setAnchorPoint(Vec2::ZERO);
    _bottomLabel->setPosition(Vec2(2.0f, 2.0f));
    addChild(_bottomLabel, 2);
}

namespace
{
// The original asks its parent with respondsToSelector: and sends the message. The screens that host the bars
// have no common base class, so each one is tried in turn.
template <class F>
void sendToParent(ax::Node* parent, F&& call)
{
    auto tryOne = [&]<class T>(T*) {
        if (auto* p = dynamic_cast<T*>(parent))
        {
            call(p);
            return true;
        }
        return false;
    };
    (void)(tryOne(static_cast<Agora*>(nullptr)) || tryOne(static_cast<Album*>(nullptr)) ||
           tryOne(static_cast<AudioMenu*>(nullptr)) || tryOne(static_cast<FastTravel*>(nullptr)) ||
           tryOne(static_cast<Hatchery*>(nullptr)) || tryOne(static_cast<ManualScene*>(nullptr)) ||
           tryOne(static_cast<MicroWheel*>(nullptr)) || tryOne(static_cast<MicroWheelSelection*>(nullptr)) ||
           tryOne(static_cast<PremiumShop*>(nullptr)) || tryOne(static_cast<RewardBoard*>(nullptr)) ||
           tryOne(static_cast<FriendList*>(nullptr)) || tryOne(static_cast<Leaderboards*>(nullptr)) ||
           tryOne(static_cast<MatchMaker*>(nullptr)) || tryOne(static_cast<OnlineArena*>(nullptr)) ||
           tryOne(static_cast<OnlinePostBattle*>(nullptr)));
}
}  // namespace

// PORT: -[ShoppingBars closeButtonPressed]  @ 0x001ce54c
void ShoppingBars::closeButtonPressed()
{
    if (GameData::sharedData()->hasPrompt())
        return;
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsCloseButtonPressed(); })
            p->barsCloseButtonPressed();
    });
}

// PORT: -[ShoppingBars buyDiamondsButtonPressed]  @ 0x001ce5d4
void ShoppingBars::buyDiamondsButtonPressed()
{
    if (GameData::sharedData()->hasPrompt())
        return;
    if (_mLinkerMode)
    {
        Audio::shared().playEffect("UI Select Option.wav");
        ax::Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
        return;
    }
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuyDiamonds(); })
            p->barsWantToBuyDiamonds();
    });
}

// PORT: -[ShoppingBars buyGoldButtonPressed]  @ 0x001ce6f4
void ShoppingBars::buyGoldButtonPressed()
{
    if (GameData::sharedData()->hasPrompt())
        return;
    if (_mLinkerMode)
    {
        Audio::shared().playEffect("UI Select Option.wav");
        ax::Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
        return;
    }
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuyGold(); })
            p->barsWantToBuyGold();
    });
}

// PORT: -[ShoppingBars setBottomText:]  @ 0x001ce814
void ShoppingBars::setBottomText(const std::string& text0)
{
    _bottomLabel->setString(text0);
}

// PORT: -[ShoppingBars updateData]  @ 0x001ce834
void ShoppingBars::updateData()
{
    if (_diamondsLabel)
        _diamondsLabel->setString(nsformat("%d", _displayedDiamonds));
    if (_goldLabel)
        _goldLabel->setString(nsformat("%d", _displayedGold));
}

namespace
{
// How many units the counter moves per tick: bigger gaps count faster.
int counterStep(int gap)
{
    if (gap < 0)
        gap = -gap;
    if (gap < 301)
        return 15;
    if (gap < 701)
        return 50;
    if (gap < 1501)
        return 180;
    if (gap < 2001)
        return 350;
    if (gap < 2801)
        return 580;
    return 800;
}

// Moves the shown value towards the real one and returns true when the label needs refreshing.
bool stepCounter(int& shown, int& step, int target)
{
    if (shown == target)
    {
        step = 0;
        return false;
    }
    if (step == 0)
        step = counterStep(shown - target);
    if (shown < target)
    {
        Audio::shared().playEffect("Chiching SFX.wav");
        shown = std::min(target, step + shown);
    }
    else if (target < shown)
    {
        Audio::shared().playEffect("Chiching SFX.wav");
        shown = std::max(target, shown - step);
    }
    return true;
}
}  // namespace

// PORT: -[ShoppingBars updateDisplayedData]  @ 0x001ce8d8
void ShoppingBars::updateDisplayedData()
{
    if (_goldLabel)
    {
        if (stepCounter(_displayedGold, _decidedChange, GameData::sharedData()->gold()))
            _goldLabel->setString(nsformat("%d", _displayedGold));
    }
    if (_diamondsLabel)
    {
        if (stepCounter(_displayedDiamonds, _decidedChangeDiamonds, GameData::sharedData()->diamonds()))
            _diamondsLabel->setString(nsformat("%d", _displayedDiamonds));
    }
}

// PORT: -[ShoppingBars disable]  @ 0x001cedc0
void ShoppingBars::disable()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(false);
}

// PORT: -[ShoppingBars enable]  @ 0x001cee98
void ShoppingBars::enable()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(true);
}

}  // namespace mm
