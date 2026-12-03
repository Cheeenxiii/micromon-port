#include "game/CanisterTracker.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CanisterTracker init]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool CanisterTracker::init()
{
  if (!ax::Layer::init())
    return false;
  {
    _canisterValue = 0;
    this->loadCanisterBars();
    this->loadCanisterLoading();
    this->loadOverlay();
    this->refresh();
  }
  return true;
}

// PORT: -[CanisterTracker loadBackground]  @ 0x0003ee5c
void CanisterTracker::loadBackground()
{
    _background = ax::Sprite::create("CanisterTrackerBackground.png");
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[CanisterTracker loadCanisterBars]  @ 0x0003eec8
void CanisterTracker::loadCanisterBars()
{
    _canisterBars = ax::Sprite::create("CanisterTrackerBar1.png");
    _canisterBars->setPosition(Vec2::ZERO);
    addChild(_canisterBars, 1);
    _canisterBars->setVisible(false);
}

// PORT: -[CanisterTracker loadCanisterBasicBar]  @ 0x0003ef48
void CanisterTracker::loadCanisterBasicBar()
{
    _canisterBasicBar = ax::Sprite::create("CanisterTrackerBasicBar.png");
    _canisterBasicBar->setAnchorPoint(Vec2(0.5f, 0.5f));
    _canisterBasicBar->setPosition(Vec2(20.0f, -14.0f));
    _canisterBasicBar->setOpacity(0);
    _canisterBasicBar->setScaleY(0.01f);
    addChild(_canisterBasicBar, 1);
}

// PORT: -[CanisterTracker loadCanisterLoading]  @ 0x0003f000
void CanisterTracker::loadCanisterLoading()
{
    _loading = ax::Sprite::create("CanisterTrackerLoading.png");
    _loading->setVisible(false);
    _loading->setPosition(Vec2(-3.0f, -3.0f));
    addChild(_loading, 2);
}

// PORT: -[CanisterTracker loadOverlay]  @ 0x0003f084
void CanisterTracker::loadOverlay()
{
    _overlay = ax::Sprite::create("CanisterTrackerOverlay.png");
    _overlay->setPosition(Vec2::ZERO);
    addChild(_overlay, 2);
}

// PORT: -[CanisterTracker fillBasicBar]  @ 0x0003f0f0
void CanisterTracker::fillBasicBar()
{
    _loading->stopAllActions();
    _loading->setVisible(true);
    _loading->setRotation(0.0f);
    _loading->runAction(ax::RepeatForever::create(ax::RotateBy::create(0.4f, 360.0f)));
}

// PORT: -[CanisterTracker emptyBasicBar]  @ 0x0003f1a0
void CanisterTracker::emptyBasicBar()
{
    _loading->stopAllActions();
    _loading->setVisible(false);
    _loading->setRotation(0.0f);
}

// PORT: -[CanisterTracker refresh]  @ 0x0003f1f0
void CanisterTracker::refresh()
{
    int value = at(GameData::sharedData()->playerData(), "CanisterValue").asInt();
    if (_canisterValue == value)
        return;
    _canisterValue = value;
    int n = value < 1 ? 1 : value;
    auto tmp = ax::Sprite::create(nsformat("CanisterTrackerBar%d.png", n));
    _canisterBars->setTexture(tmp->getTexture());
    _canisterBars->setVisible(_canisterValue > 0);
}

// PORT: -[CanisterTracker doEcho]
// PORT-AUTO: tools/codegen/transpile.py (review)
void CanisterTracker::doEcho()
{
  this->unschedule("doEcho");
  this->echoFromSprite(_background);
  this->echoFromSprite(_canisterBars);
  this->echoFromSprite(_overlay);
  return;
}

// PORT: -[CanisterTracker echoFromSprite:]  @ 0x0003f38c
void CanisterTracker::echoFromSprite(ax::Sprite* sprite)
{
    auto echo = ax::Sprite::createWithTexture(sprite->getTexture());
    echo->setPosition(sprite ? sprite->getPosition() : Vec2::ZERO);
    sprite->getParent()->addChild(echo, sprite->getLocalZOrder());
    echo->runAction(ax::Sequence::create(ax::FadeOut::create(0.35f),
                                         ax::CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
    echo->runAction(ax::ScaleTo::create(0.35f, 2.5f));
}

// PORT: -[CanisterTracker killNode:]  @ 0x0003f504
void CanisterTracker::killNode(ax::Node* node)
{
    node->removeFromParentAndCleanup(true);
}

}  // namespace mm
