#include "game/KeyItems.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[KeyItems init]  @ 0x000e3728
bool KeyItems::init()
{
    if (!ax::Node::init())
        return false;
    _open = false;
    loadBackground();
    loadMenu();
    schedule([this](float) { updateMovement(); }, 0.0005f, "updateMovement");
    _testSoundIndex = 0;
    _sound1 = 0;
    _sound2 = 0;
    _sound3 = 0;
    _sound4 = 0;
    _sound5 = 0;
    for (const char* effect : {"Collect Item.wav"})
        Audio::shared().preloadEffect(effect);
    return true;
}

// PORT: -[KeyItems loadBackground]  @ 0x000e393c
void KeyItems::loadBackground()
{
    _backgroundTexture = ax::Sprite::create("KeyItemBackground.png")->getTexture();
    AX_SAFE_RETAIN(_backgroundTexture);
    _background = ax::Sprite::create("KeyItemBackground.png");
    _background->setTextureRect(ax::Rect(0, 0, 0, 0));
    _background->setPosition(Vec2::ZERO);
    _background->setAnchorPoint(Vec2(0.0f, 0.0f));
    addChild(_background);
    _background->setVisible(false);
}

// PORT: -[KeyItems loadMenu]  @ 0x000e3a30
void KeyItems::loadMenu()
{
    auto toggleItem = ax::MenuItemImage::create("41.png", "42.png", [this](ax::Object*) { toggle(); });
    _lamp    = ax::MenuItemImage::create("KeyItemLamp1.png", "KeyItemLamp2.png", [this](ax::Object*) { useLamp(); });
    _axe     = ax::MenuItemImage::create("KeyItemAxe1.png", "KeyItemAxe2.png", [this](ax::Object*) { useAxe(); });
    _pickaxe = ax::MenuItemImage::create("KeyItemPickaxe1.png", "KeyItemPickaxe2.png", [this](ax::Object*) { usePickaxe(); });
    _shovel  = ax::MenuItemImage::create("KeyItemShovel1.png", "KeyItemShovel2.png", [this](ax::Object*) { useShovel(); });
    _rod     = ax::MenuItemImage::create("KeyItemRod1.png", "KeyItemRod2.png", [this](ax::Object*) { useRod(); });
    _bomb    = ax::MenuItemImage::create("KeyItemBomb1.png", "KeyItemBomb2.png", [this](ax::Object*) { useBomb(); });

    // Only the x lane of the toggle position is negated in the original (a sign-bit XOR on the low lane).
    const Size ts = toggleItem->getContentSize();
    toggleItem->setPosition(Vec2(-(ts.width * 0.5f), ts.height * 0.5f));
    // The six tool buttons sit in a row spaced by (lamp width + 10).
    const Size ls = _lamp->getContentSize();
    const float step = ls.width + 10.0f;
    const float cy   = ls.height * 0.5f;
    const float half = ls.width * 0.5f;
    _lamp->setPosition(Vec2(half + 6.0f, cy));
    _axe->setPosition(Vec2(half + step + 4.0f, cy));
    _pickaxe->setPosition(Vec2(half + step * 2.0f + 5.0f, cy));
    _shovel->setPosition(Vec2(half + step * 3.0f + 0.0f, cy));
    _rod->setPosition(Vec2(half + step * 4.0f, cy));
    _bomb->setPosition(Vec2(half + step * 5.0f - 5.0f, cy));
    _bomb->setVisible(false);
    _rod->setVisible(false);
    _shovel->setVisible(false);
    _pickaxe->setVisible(false);
    _axe->setVisible(false);
    _lamp->setVisible(false);
    _menu = ax::Menu::create(toggleItem, _lamp, _axe, _pickaxe, _shovel, _rod, _bomb, nullptr);
    _menu->setPosition(Vec2::ZERO);
    _background->addChild(_menu, 0);
    _menu->setVisible(false);
}

// PORT: -[KeyItems toggle]  @ 0x000e41b4
void KeyItems::toggle()
{
    Audio::shared().playEffect(_open ? "closemenu.wav" : "openmenu.wav");
    bool wasOpen = _open;
    _open        = !_open;
    if (wasOpen)
    {
        _bomb->setVisible(false);
        _rod->setVisible(false);
        _shovel->setVisible(false);
        _pickaxe->setVisible(false);
        _axe->setVisible(false);
        _lamp->setVisible(false);
    }
}

// PORT: -[KeyItems useLamp]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::useLamp()
{
  return;
}

// PORT: -[KeyItems useAxe]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::useAxe()
{
  return;
}

// PORT: -[KeyItems usePickaxe]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::usePickaxe()
{
  return;
}

// PORT: -[KeyItems useShovel]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::useShovel()
{
  return;
}

// PORT: -[KeyItems useRod]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::useRod()
{
  return;
}

// PORT: -[KeyItems useBomb]
// PORT-AUTO: tools/codegen/transpile.py (review)
void KeyItems::useBomb()
{
  return;
}

// PORT: -[KeyItems updateMovement]  @ 0x000e42e8
void KeyItems::updateMovement()
{
    const Size ts = _backgroundTexture->getContentSize();
    if (!_open)
    {
        if (!_background)
            return;
        Vec2 p = _background->getPosition();
        if (0.0f <= p.x)
            return;
        _background->setPosition(Vec2(p.x + 14.0f, p.y));
        _background->setTextureRect(ax::Rect(0, 0, std::fabs(_background->getPositionX()), ts.height));
        if (_background->getPositionX() <= 0.0f)
            return;
        _background->setPosition(Vec2(0.0f, _background->getPositionY()));
        // The lifted final call is garbled (a setTextureRect with unrecovered arguments);
        // the panel is fully closed here, so an empty rect is used.
        _background->setTextureRect(ax::Rect(0, 0, 0, ts.height));
        return;
    }
    Vec2 p = _background->getPosition();
    if (p.x <= -ts.width)
        return;
    _background->setPosition(Vec2(p.x - 14.0f, p.y));
    _background->setTextureRect(ax::Rect(0, 0, std::fabs(_background->getPositionX()), ts.height));
    if (-ts.width < _background->getPositionX())
        return;
    _bomb->setVisible(true);
    _rod->setVisible(true);
    _shovel->setVisible(true);
    _pickaxe->setVisible(true);
    _axe->setVisible(true);
    _lamp->setVisible(true);
    _background->setPosition(Vec2(-ts.width, _background->getPositionY()));
}

}  // namespace mm
