#include "game/PopupManager.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PopupManager init]  @ 0x001b697c
bool PopupManager::init()
{
    if (!ax::Layer::init())
        return false;
    _queue.clear();
    setActive(false);
    // [self setIsTouchEnabled:YES]
    auto* touches           = ax::EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    return true;
}

// PORT: -[PopupManager addWithText:]  @ 0x001b6a08
void PopupManager::addWithText(const std::string& text0)
{
    _queue.push_back(ax::Value(text0));
    if (_queue.size() == 1)
        showNextPopup();
}

// PORT: -[PopupManager showNextPopup]  @ 0x001b6a5c
void PopupManager::showNextPopup()
{
    if (_popup)
    {
        _popup->removeFromParentAndCleanup(true);
        _popup = nullptr;
    }
    if (_queue.empty())
    {
        setActive(false);
        if (auto game = dynamic_cast<Game*>(getParent()))
            game->noMorePopups();
        return;
    }
    auto gd = GameData::sharedData();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    _popup = ax::Sprite::create("General_Dialog.png");
    _popup->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_popup, 0);
    auto label = ax::Label::createWithBMFont("KarnivoreBlack22.fnt", _queue[0].asString());
    label->setScale(0.72f);
    label->setPosition(Vec2(_popup->getContentSize().width * 0.5f, _popup->getContentSize().height * 0.5f + 12.0f));
    _popup->addChild(label, 0);
    _queue.erase(_queue.begin());
    setActive(true);
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// PORT: -[PopupManager ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PopupManager::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!active())
        return;
    showNextPopup();
}

}  // namespace mm
