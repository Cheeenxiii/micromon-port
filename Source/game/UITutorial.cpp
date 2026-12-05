#include "game/UITutorial.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[UITutorial initWithMode:]  @ 0x001ab1e8
bool UITutorial::initWithMode(const std::string& mode0)
{
    if (!ax::Layer::init())
        return false;
    // [self setIsTouchEnabled:YES]
    auto* touches           = ax::EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    _dismissing = false;
    _mode       = mode0;
    _usingIPad  = GameData::sharedData()->ipad();
    displayArrow();
    return true;
}

// PORT: -[UITutorial displayArrow]  @ 0x001ab2b0
void UITutorial::displayArrow()
{
    auto arrow = ax::Sprite::create(nsformat("UITutorial_%@.png", _mode));
    arrow->setPosition(arrowPosition());
    addChild(arrow, 0);
    arrow->runAction(repeatAction());
    _tap = ax::Sprite::create("UITutorialTap.png");
    _tap->setPosition(Vec2(winSize().width * 0.5f, 90.0f));
    addChild(_tap, 0);
    _tap->runAction(ax::RepeatForever::create(
        ax::Sequence::create(ax::FadeTo::create(0.5f, 120), ax::FadeTo::create(0.5f, 255), nullptr)));
}

// PORT: -[UITutorial arrowPosition]  @ 0x001ab4c0
ax::Vec2 UITutorial::arrowPosition()
{
    // iPhone layout only (the iPad values are dropped).
    float w = winSize().width;
    if (_mode == "MLinker")
        return Vec2(90.0f, 210.0f);
    if (_mode == "Inventory")
        return Vec2(110.0f, 170.0f);
    if (_mode == "Map")
        return Vec2(w - 90.0f, 210.0f);
    if (_mode == "Quests")
        return Vec2(w - 100.0f, 170.0f);
    if (_mode == "Run")
        return Vec2(w - 45.0f, 110.0f);
    return Vec2::ZERO;
}

// PORT: -[UITutorial repeatAction]  @ 0x001ab7dc
ax::Action* UITutorial::repeatAction()
{
    // The decompiled code loses some lanes of these offsets; the missing ones are assumed
    // (Quests y = 8, Run x = 0).
    Vec2 d;
    if (_mode == "MLinker")
        d = Vec2(-8.0f, 8.0f);
    else if (_mode == "Inventory")
        d = Vec2(-8.0f, -8.0f);
    else if (_mode == "Map")
        d = Vec2(8.0f, 8.0f);
    else if (_mode == "Quests")
        d = Vec2(8.0f, 8.0f);
    else if (_mode == "Run")
        d = Vec2(0.0f, -8.0f);
    else
        d = Vec2(0.0f, 0.0f);
    return ax::RepeatForever::create(
        ax::Sequence::create(ax::MoveBy::create(0.2f, d), ax::MoveBy::create(0.2f, -d), nullptr));
}

// PORT: -[UITutorial ccTouchesEnded:withEvent:]  @ 0x001ab968
void UITutorial::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (_dismissing)
        return;
    Audio::shared().playEffect("UI Cursor.wav");
    _tap->stopAllActions();
    _tap->setOpacity(255);
    _tap->runAction(ax::ScaleTo::create(0.15f, 1.6f));
    _tap->runAction(
        ax::Sequence::create(ax::FadeTo::create(0.15f, 0), ax::CallFunc::create([this] { dismiss(); }), nullptr));
    _dismissing = true;
}

// PORT: -[UITutorial dismiss]  @ 0x001abacc
void UITutorial::dismiss()
{
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->dismissInterfaceTutorial();
}

}  // namespace mm
