#include "game/EagleViewController.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Timing constants of the minimap open/close animation: [normal, fastOpen] pairs read from the binary.
inline float pick(bool fast, float normal, float fastValue)
{
    return fast ? fastValue : normal;
}
}  // namespace

// PORT: -[EagleViewController init]  @ 0x0012a3f0
bool EagleViewController::init()
{
    if (!ax::Layer::init())
        return false;
    _canOpen  = true;
    _fastOpen = false;
    loadButton();
    loadArrow();
    loadPixel();
    loadRemoveButton();
    loadNoDataSprite();
    if (GameData::sharedData()->minimapOpen())
    {
        // Re-open the minimap instantly when the map was open before the scene was rebuilt.
        _fastOpen = true;
        buttonPressed();
        _fastOpen = false;
    }
    return true;
}

// PORT: -[EagleViewController loadButton]  @ 0x0012a4f4
void EagleViewController::loadButton()
{
    auto* menu = Menu::create();
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 9);
    _button =
        MenuItemImage::create("MinimapButton1.png", "MinimapButton2.png", [this](ax::Object*) { buttonPressed(); });
    menu->addChild(_button, 0);
    _button->setPosition(Vec2(winSize().width - _button->getContentSize().width * 0.5f, 270.0f));
    if (at(GameData::sharedData()->switches(), "HaveMLinker").asString() == "NO")
        _button->setOpacity(0x6e);
}

// PORT: -[EagleViewController loadArrow]  @ 0x0012a6dc
void EagleViewController::loadArrow()
{
    _arrow = Sprite::create("MinimapArrow.png");
    _arrow->setPosition(Vec2(winSize().width - 26.0f, 290.0f));
    if (GameData::sharedData()->ipad())
        _arrow->setPosition(Vec2(_arrow->getPositionX() - 30.0f, _arrow->getPositionY() + 20.0f));
    addChild(_arrow, 0xc);
    _originalArrowPosition = _arrow->getPosition();
    // Bobbing arrow pointing at the minimap button.
    _arrow->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.5f, Vec2(0, 5)), MoveBy::create(0.5f, Vec2(0, -5)), nullptr)));
    if (at(GameData::sharedData()->switches(), "HaveMLinker").asString() == "NO")
    {
        _arrow->setOpacity(0x6e);
        _arrow->stopAllActions();
    }
}

// PORT: -[EagleViewController loadMapWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]  @
// 0x0012a9d8
void EagleViewController::loadMapWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(
    const ax::ValueVector& rectangles0,
    int width1,
    int height2,
    const std::string& name3,
    const ax::Vector<Event*>& events4,
    const ax::ValueVector& entradas5)
{
    EagleView* view = mm::create<EagleView>([&](EagleView* o) {
        return o->initWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(rectangles0, width1, height2,
                                                                                          name3, events4, entradas5);
    });
    setMap(view);  // kept alive by addChild below
    _map->setPosition(Vec2(winSize().width - 92.0f, 244.0f));
    if (GameData::sharedData()->ipad())
        _map->setPosition(Vec2(_map->getPositionX() - 97.0f, _map->getPositionY() - 34.0f));
    addChild(_map, 10);
    _map->setScale(0.15873f);
    _map->setVisible(false);
}

// PORT: -[EagleViewController loadPixel]  @ 0x0012abe8
void EagleViewController::loadPixel()
{
    _pixel = Sprite::create("WhitePixel.png");
    _pixel->setAnchorPoint(Vec2(0.0f, 0.5f));
    _pixel->setOpacity(0xdc);
    _pixel->setPosition(Vec2::ZERO);
    addChild(_pixel, 0xb);
}

// PORT: -[EagleViewController loadRemoveButton]  @ 0x0012ac8c
void EagleViewController::loadRemoveButton()
{
    auto* menu = Menu::create();
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 9);
    _removeButton = MenuItemImage::create("MinimapRemoveButton.png", "MinimapRemoveButton.png",
                                          [this](ax::Object*) { removeButtonPressed(); });
    menu->addChild(_removeButton, 0);
    const Size cs = _removeButton->getContentSize();
    _removeButton->setPosition(Vec2(winSize().width - cs.width * 0.5f, 320.0f - cs.height * 0.5f));
    _removeButton->setVisible(false);
}

// PORT: -[EagleViewController loadNoDataSprite]  @ 0x0012ae38
void EagleViewController::loadNoDataSprite()
{
    _noDataSprite = Sprite::create("World_NoData.png");
    const Size cs = _noDataSprite->getContentSize();
    _noDataSprite->setPosition(Vec2(winSize().width - cs.width * 0.5f, 320.0f - cs.height * 0.5f - 30.0f));
    addChild(_noDataSprite, 1000);
    _noDataSprite->setVisible(false);
}

// PORT: -[EagleViewController buttonPressed]  @ 0x0012af88
void EagleViewController::buttonPressed()
{
    Game* game = dynamic_cast<Game*>(getParent());
    if (game && game->interfaceTutorial())
        return;
    if (game && game->popupManagerActive())
        return;
    if (at(GameData::sharedData()->switches(), "HaveMLinker").asString() != "YES")
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (!_canOpen)
        return;
    if (!_fastOpen)
        Audio::shared().playEffect("UI Select.wav");

    const bool fast = _fastOpen;
    const bool ipad = GameData::sharedData()->ipad();
    _arrow->stopAllActions();
    _arrow->setPosition(_originalArrowPosition);

    // d: the base duration of the animation (0.15, or 0.001 when re-opening instantly)
    const float d = pick(fast, 0.15f, 0.001f);
    _button->runAction(ScaleTo::create(d, 2.0f));
    _button->runAction(
        Sequence::create(FadeTo::create(d, 0), CallFunc::create([this] { buttonFinishedExpanding(); }), nullptr));

    // The arrow slides left, waits, slides right and fades out.
    _arrow->runAction(Sequence::create(MoveBy::create(d, Vec2(ipad ? -145.0f : -70.0f, 0)), DelayTime::create(d),
                                       MoveBy::create(pick(fast, 0.25f, 0.001f), Vec2(ipad ? 210.0f : 100.0f, 0)),
                                       DelayTime::create(pick(fast, 0.2f, 0.001f)),
                                       FadeTo::create(pick(fast, 0.1f, 0.001f), 0), nullptr));

    // The pixel is positioned next to the arrow, then stretched into the minimap frame.
    _pixel->setPosition(Vec2(winSize().width - 26.0f - 68.0f, _arrow->getPositionY() - 9.0f));
    if (ipad)
        _pixel->setPosition(Vec2(_pixel->getPositionX() - 105.0f, _pixel->getPositionY() - 29.0f));
    const float d2 = d + d;
    _pixel->runAction(Sequence::create(
        DelayTime::create(d2), FadeTo::create(1e-05f, 255), ScaleTo::create(pick(fast, 0.25f, 0.001f), 110.0f, 1.0f),
        DelayTime::create(0.1f), ScaleTo::create(d, 110.0f, 80.0f), DelayTime::create(pick(fast, 0.2f, 0.001f)),
        FadeTo::create(pick(fast, 0.6f, 0.001f), 0), nullptr));

    const double a = fast ? 0.001 : 0.1;
    const double b = fast ? 0.001 : 0.25;
    schedule([this](float) { displayBorder(); }, static_cast<float>(a + d + a + d2 + b), "displayBorder");
    const double c = fast ? 0.001 : 0.3;
    schedule([this](float) { displayMap(); }, static_cast<float>(c + a + d + a + d2 + b), "displayMap");
    _canOpen = false;
    GameData::sharedData()->setMinimapOpen(true);
}

// PORT: -[EagleViewController removeButtonPressed]  @ 0x0012b738
void EagleViewController::removeButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    _removeButton->setVisible(false);
    hideMap();
    hideBorder();
    const bool fast = _fastOpen;
    const bool ipad = GameData::sharedData()->ipad();

    const float d = pick(fast, 0.15f, 0.001f);
    _pixel->runAction(Sequence::create(CallFunc::create([this] { setPixelWhite(); }),
                                       FadeTo::create(pick(fast, 0.6f, 0.001f), 220), ScaleTo::create(d, 110.0f, 1.0f),
                                       DelayTime::create(pick(fast, 0.3f, 0.001f)), ScaleTo::create(0.25f, 1.0f, 1.0f),
                                       FadeTo::create(pick(fast, 0.1f, 0.001f), 0), nullptr));

    const double dd    = d;
    const double small = fast ? 0.001 : 0.1;
    _arrow->runAction(Sequence::create(DelayTime::create(static_cast<float>(small + dd + (fast ? 0.001 : 0.6))),
                                       FadeTo::create(pick(fast, 0.1f, 0.001f), 255),
                                       DelayTime::create(pick(fast, 0.1f, 0.001f)),
                                       MoveBy::create(pick(fast, 0.25f, 0.001f), Vec2(ipad ? -210.0f : -100.0f, 0)),
                                       DelayTime::create(d), MoveBy::create(d, Vec2(ipad ? 145.0f : 70.0f, 0)),
                                       CallFunc::create([this] { recoverExpandedButton(); }), nullptr));

    _button->runAction(Sequence::create(
        DelayTime::create(
            static_cast<float>(dd + dd + (fast ? 0.001 : 0.25) + (fast ? 0.001 : 0.3) + dd + (fast ? 0.001 : 0.6))),
        FadeTo::create(d, 255), CallFunc::create([this] { allowOpen(); }), nullptr));
    _button->runAction(Sequence::create(
        DelayTime::create(
            static_cast<float>(dd + dd + (fast ? 0.001 : 0.25) + (fast ? 0.001 : 0.3) + dd + (fast ? 0.001 : 0.6))),
        ScaleTo::create(d, 1.0f), nullptr));
}

// PORT: -[EagleViewController buttonFinishedExpanding]
// PORT-AUTO
void EagleViewController::buttonFinishedExpanding()
{
    (_button)->setVisible(0);
    return;
}

// PORT: -[EagleViewController recoverExpandedButton]
// PORT-AUTO
void EagleViewController::recoverExpandedButton()
{
    (_button)->setVisible(1);
    return;
}

// PORT: -[EagleViewController allowOpen]  @ 0x0012bd48
void EagleViewController::allowOpen()
{
    _canOpen = true;
    _arrow->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.5f, Vec2(0, 5)), MoveBy::create(0.5f, Vec2(0, -5)), nullptr)));
    GameData::sharedData()->setMinimapOpen(false);
}

// PORT: -[EagleViewController displayBorder]  @ 0x0012be50
void EagleViewController::displayBorder()
{
    unschedule("displayBorder");
    _border       = Sprite::create("MinimapBorder.png");
    const Size cs = _border->getContentSize();
    _border->setPosition(Vec2(winSize().width - cs.width * 0.5f + 0.0f,
                              320.0f - cs.height * 0.5f + (GameData::sharedData()->ipad() ? 45.0f : 0.0f)));
    addChild(_border, 100);
    _border->setOpacity(0);
    _border->runAction(FadeTo::create(_fastOpen ? 0.001f : 0.2f, 255));
}

// PORT: -[EagleViewController displayMap]  @ 0x0012c078
void EagleViewController::displayMap()
{
    unschedule("displayMap");
    _map->setVisible(true);
    _removeButton->setVisible(true);
    _noDataSprite->setVisible(!_map->hasMap());
}

// PORT: -[EagleViewController hideMap]
// PORT-AUTO
void EagleViewController::hideMap()
{
    (_map)->setVisible(0);
    (_noDataSprite)->setVisible(0);
    return;
}

// PORT: -[EagleViewController hideBorder]  @ 0x0012c158
void EagleViewController::hideBorder()
{
    // Fades the border out, then removes it. (The original passes self as the CallFuncN target and the border is
    // the node argument, so the border removes itself.)
    if (!_border)
        return;
    _border->runAction(Sequence::create(FadeTo::create(0.2f, 0),
                                        CallFuncN::create([this](ax::Node* n) { removeNodeFromParent(n); }), nullptr));
}

// PORT: -[EagleViewController removeNodeFromParent:]  @ 0x0012c210
void EagleViewController::removeNodeFromParent(ax::Node* node0)
{
    if (node0 == _border)
        _border = nullptr;  // the original leaves a dangling ivar; the next displayBorder replaces it anyway
    node0->removeFromParentAndCleanup(true);
}

// PORT: -[EagleViewController setPixelBlack]  @ 0x0012c224
void EagleViewController::setPixelBlack()
{
    _pixel->setColor(Color3B(0, 0, 0));
}

// PORT: -[EagleViewController setPixelWhite]  @ 0x0012c244
void EagleViewController::setPixelWhite()
{
    _pixel->setColor(Color3B(255, 255, 255));
}

}  // namespace mm
