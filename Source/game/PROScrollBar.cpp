#include "game/PROScrollBar.h"

using namespace ax;

namespace mm
{
// PORT: -[PROScrollBar initWithBackground:bar:andListHeight:]  @ 0x00120f40
bool PROScrollBar::initWithBackgroundBarAndListHeight(const std::string& background0,
                                                      const std::string& bar1,
                                                      int height2)
{
    if (!Node::init())
        return false;
    _listHeight = height2;
    loadBackgroundWithFile(background0);
    loadSpriteWithFile(bar1);
    return true;
}

// PORT: -[PROScrollBar loadBackgroundWithFile:]  @ 0x00120fb0
void PROScrollBar::loadBackgroundWithFile(const std::string& file0)
{
    _background = Sprite::create(file0);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[PROScrollBar loadSpriteWithFile:]  @ 0x00121020
void PROScrollBar::loadSpriteWithFile(const std::string& file0)
{
    _bar = Sprite::create(file0);
    _bar->setAnchorPoint(Vec2(0.5f, 1.0f));
    // The bar is scaled by backgroundHeight / (listHeight / backgroundHeight), not by the plain ratio.
    const float backgroundHeight = _background->getContentSize().height;
    _bar->setScaleY(backgroundHeight / (static_cast<float>(_listHeight) / backgroundHeight));
    // Starts at the top edge of the background; the bar is a child of the background.
    _bar->setPosition(Vec2(_background->getContentSize().width * 0.5f, _background->getContentSize().height));
    _background->addChild(_bar);
}

// PORT: -[PROScrollBar refreshWithListY:]  @ 0x001211c0
void PROScrollBar::refreshWithListY(int y0)
{
    const float backgroundHeight = _background->getContentSize().height;
    const float offset           = static_cast<float>(y0) * (backgroundHeight / static_cast<float>(_listHeight));
    _bar->setPosition(Vec2(_bar->getPositionX(), backgroundHeight - offset));
}

}  // namespace mm
