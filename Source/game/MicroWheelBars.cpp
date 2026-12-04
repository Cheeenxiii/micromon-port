#include "game/MicroWheelBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The original asks its parent with respondsToSelector: and sends the message; the screens that host these bars
// have no common base class.
template <class F>
void sendToParent(ax::Node* parent, F&& call)
{
    if (auto* p = dynamic_cast<MicroWheelSelection*>(parent))
        call(p);
    else if (auto* w = dynamic_cast<MicroWheel*>(parent))
        call(w);
}
}  // namespace

// PORT: -[MicroWheelBars init]  @ 0x001c986c
bool MicroWheelBars::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadBars();
    loadMenu();
    loadCloseButton();
    loadDiamonds();
    loadSilverEggs();
    loadGoldenEgg();
    loadBottomLabel();
    schedule([this](float) { updateDisplay(); }, 0.05f, "updateDisplay");
    return true;
}

// PORT: -[MicroWheelBars loadBars]  @ 0x001c9980
void MicroWheelBars::loadBars()
{
    _bars        = Sprite::create("MicroWheelBarsTop.png");
    auto* bottom = Sprite::create("MicroWheelBarsBottom.png");
    _bars->addChild(bottom, -1);
    addChild(_bars, 0);
    if (!_usingIPad)
    {
        _bars->setAnchorPoint(Vec2::ZERO);
        _bars->setPosition(Vec2::ZERO);
        bottom->setAnchorPoint(Vec2::ZERO);
        bottom->setPosition(Vec2::ZERO);
    }
    else
    {
        _bars->setAnchorPoint(Vec2(0.0f, 1.0f));
        _bars->setPosition(Vec2(0.0f, winSize().height));
        bottom->setAnchorPoint(Vec2::ZERO);
        bottom->setPosition(Vec2(0.0f, -128.0f));
    }
}

// PORT: -[MicroWheelBars loadMenu]  @ 0x001c9b0c
void MicroWheelBars::loadMenu()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 2);
}

// PORT: -[MicroWheelBars instant]  @ 0x001c9b7c
void MicroWheelBars::instant()
{
    _decidedChange = 1000;
    return;
}

// PORT: -[MicroWheelBars loadCloseButton]  @ 0x001c9b90
void MicroWheelBars::loadCloseButton()
{
    _closeButton = MenuItemImage::create("MicroWheelBarsClose1.png", "MicroWheelBarsClose2.png",
                                         [this](ax::Object*) { closeButtonPressed(); });
    _closeButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    const Size ws = winSize();
    _closeButton->setPosition(Vec2(ws.width - (_usingIPad ? 12.0f : 6.0f), ws.height - (_usingIPad ? 4.0f : 2.0f)));
    _menu->addChild(_closeButton, 0);
}

// PORT: -[MicroWheelBars loadDiamonds]  @ 0x001c9d18
void MicroWheelBars::loadDiamonds()
{
    auto* icon = Sprite::create("MicroWheelBarsDiamond.png");
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    const Size ws = winSize();
    icon->setPosition(Vec2(_usingIPad ? 20.0f : 10.0f, ws.height - (_usingIPad ? 6.0f : 3.0f)));
    addChild(icon, 1);

    _buyDiamondsButton = MenuItemImage::create("MicroWheelBarsDiamondPlus1.png", "MicroWheelBarsDiamondPlus2.png",
                                               [this](ax::Object*) { buyDiamondsButtonPressed(); });
    _buyDiamondsButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    _buyDiamondsButton->setPosition(
        Vec2(icon->getPosition().x + (_usingIPad ? 290.0f : 145.0f), ws.height - (_usingIPad ? 18.0f : 9.0f)));
    _menu->addChild(_buyDiamondsButton, 0);

    _diamondsLabel =
        Label::createWithBMFont("Karnivore20Yellow.fnt", nsformat("%d", GameData::sharedData()->diamonds()));
    _diamondsLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _diamondsLabel->setPosition(Vec2(57.0f * scale, 9.0f * scale));
    icon->addChild(_diamondsLabel, 0);
    _displayingDiamonds = GameData::sharedData()->diamonds();
}

// PORT: -[MicroWheelBars loadSilverEggs]  @ 0x001ca060
void MicroWheelBars::loadSilverEggs()
{
    auto* icon = Sprite::create("MicroWheelBarsSilverEggs.png");
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    float x = _usingIPad ? 330.0f : 165.0f;
    if (GameData::sharedData()->iphone5())
        x += 25.0f;
    const Size ws = winSize();
    icon->setPosition(Vec2(x, ws.height - (_usingIPad ? 6.0f : 3.0f)));
    addChild(icon, 1);

    _buySilverEggsButton = MenuItemImage::create("MicroWheelBarsEggPlus1.png", "MicroWheelBarsEggPlus2.png",
                                                 [this](ax::Object*) { buySilverEggsButtonPressed(); });
    _buySilverEggsButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    _buySilverEggsButton->setPosition(
        Vec2(icon->getPosition().x + (_usingIPad ? 260.0f : 130.0f), ws.height - (_usingIPad ? 18.0f : 9.0f)));
    _menu->addChild(_buySilverEggsButton, 0);

    _silverEggsLabel =
        Label::createWithBMFont("Karnivore20White.fnt", nsformat("%d", GameData::sharedData()->silverEggs()));
    _silverEggsLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _silverEggsLabel->setPosition(Vec2(49.0f * scale, 9.0f * scale));
    icon->addChild(_silverEggsLabel, 0);
}

// PORT: -[MicroWheelBars loadGoldenEgg]  @ 0x001ca3b8
void MicroWheelBars::loadGoldenEgg()
{
    auto* icon = Sprite::create("MicroWheelBarsGoldenEggs.png");
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    float x = _usingIPad ? 600.0f : 300.0f;
    if (GameData::sharedData()->iphone5())
        x += 50.0f;
    const Size ws = winSize();
    icon->setPosition(Vec2(x, ws.height - (_usingIPad ? 6.0f : 3.0f)));
    addChild(icon, 1);

    _buyGoldenEggsButton = MenuItemImage::create("MicroWheelBarsEggPlus1.png", "MicroWheelBarsEggPlus2.png",
                                                 [this](ax::Object*) { buyGoldenEggsButtonPressed(); });
    _buyGoldenEggsButton->setAnchorPoint(Vec2(1.0f, 1.0f));
    _buyGoldenEggsButton->setPosition(
        Vec2(icon->getPosition().x + (_usingIPad ? 260.0f : 130.0f), ws.height - (_usingIPad ? 18.0f : 9.0f)));
    _menu->addChild(_buyGoldenEggsButton, 0);

    _goldenEggsLabel =
        Label::createWithBMFont("Karnivore20White.fnt", nsformat("%d", GameData::sharedData()->goldenEggs()));
    _goldenEggsLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
    const float scale = _usingIPad ? 2.0f : 1.0f;
    _goldenEggsLabel->setPosition(Vec2(49.0f * scale, 9.0f * scale));
    icon->addChild(_goldenEggsLabel, 0);
}

// PORT: -[MicroWheelBars loadBottomLabel]  @ 0x001ca710
void MicroWheelBars::loadBottomLabel()
{
    _bottomLabel = Label::createWithBMFont("Karnivore20White.fnt", "");
    _bottomLabel->setAnchorPoint(Vec2::ZERO);
    const float inset = _usingIPad ? 4.0f : 2.0f;
    _bottomLabel->setPosition(Vec2(inset, inset));
    addChild(_bottomLabel, 2);
}

// PORT: -[MicroWheelBars closeButtonPressed]  @ 0x001ca7b4
void MicroWheelBars::closeButtonPressed()
{
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsCloseButtonPressed(); })
            p->barsCloseButtonPressed();
    });
}

// PORT: -[MicroWheelBars buyDiamondsButtonPressed]  @ 0x001ca808
void MicroWheelBars::buyDiamondsButtonPressed()
{
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuyDiamonds(); })
            p->barsWantToBuyDiamonds();
    });
}

// PORT: -[MicroWheelBars buyGoldButtonPressed]  @ 0x001ca85c
void MicroWheelBars::buyGoldButtonPressed()
{
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuyGold(); })
            p->barsWantToBuyGold();
    });
}

// PORT: -[MicroWheelBars buySilverEggsButtonPressed]  @ 0x001ca8b0
void MicroWheelBars::buySilverEggsButtonPressed()
{
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuySilverEgg(); })
            p->barsWantToBuySilverEgg();
    });
}

// PORT: -[MicroWheelBars buyGoldenEggsButtonPressed]  @ 0x001ca904
void MicroWheelBars::buyGoldenEggsButtonPressed()
{
    sendToParent(getParent(), [](auto* p) {
        if constexpr (requires { p->barsWantToBuyGoldenEgg(); })
            p->barsWantToBuyGoldenEgg();
    });
}

// PORT: -[MicroWheelBars setBottomText:]  @ 0x001ca958
void MicroWheelBars::setBottomText(const std::string& text0)
{
    _bottomLabel->setString(text0);
}

// PORT: -[MicroWheelBars updateData]  @ 0x001ca978
void MicroWheelBars::updateData()
{
    _silverEggsLabel->setString(nsformat("%d", GameData::sharedData()->silverEggs()));
    _goldenEggsLabel->setString(nsformat("%d", GameData::sharedData()->goldenEggs()));
}

// PORT: -[MicroWheelBars updateDisplay]  @ 0x001caa60
void MicroWheelBars::updateDisplay()
{
    const int diamonds = GameData::sharedData()->diamonds();
    if (_displayingDiamonds == diamonds)
    {
        _decidedChange = 0;
        return;
    }
    // The counter picks its speed from the size of the change when it starts, so big jumps don't take long.
    if (_decidedChange == 0)
    {
        int difference = _displayingDiamonds - diamonds;
        if (difference < 0)
            difference = -difference;
        if (difference < 301)
            _decidedChange = 50;
        else if (difference < 701)
            _decidedChange = 80;
        else if (difference < 1501)
            _decidedChange = 220;
        else if (difference < 2001)
            _decidedChange = 400;
        else if (difference < 2801)
            _decidedChange = 620;
        else
            _decidedChange = 900;
    }
    if (_displayingDiamonds < diamonds)
    {
        Audio::shared().playEffect("Chiching SFX.wav");
        _displayingDiamonds = std::min(diamonds, _displayingDiamonds + _decidedChange);
    }
    else if (diamonds < _displayingDiamonds)
    {
        Audio::shared().playEffect("Chiching SFX.wav");
        _displayingDiamonds = std::max(diamonds, _displayingDiamonds - _decidedChange);
    }
    _diamondsLabel->setString(nsformat("%d", _displayingDiamonds));
}

// PORT: -[MicroWheelBars disable]  @ 0x001cacf0
void MicroWheelBars::disable()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(false);
}

// PORT: -[MicroWheelBars enable]  @ 0x001cadc8
void MicroWheelBars::enable()
{
    for (auto* child : _menu->getChildren())
        static_cast<ax::MenuItem*>(child)->setEnabled(true);
}

// PORT: -[MicroWheelBars getCloseButton]  @ 0x001caea0
ax::MenuItemImage* MicroWheelBars::getCloseButton()
{
    return _closeButton;
}

}  // namespace mm
