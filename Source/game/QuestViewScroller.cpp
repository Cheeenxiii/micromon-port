#include "game/QuestViewScroller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[QuestViewScroller initWithNumberQuests:andIndex:]
bool QuestViewScroller::initWithNumberQuestsAndIndex(int quests0, int index1)
{
    if (!ax::Layer::init())
        return false;
    _quests        = quests0;
    _selectedIndex = index1;
    _usingIPad     = GameData::sharedData()->ipad();
    calculateStep();
    loadBackground();
    loadCursor();
    loadMenu();
    repositionCursor();
    return true;
}

// PORT: -[QuestViewScroller setIndex:]
void QuestViewScroller::setIndex(int index0)
{
    _selectedIndex = index0;
    repositionCursor();
}

// PORT: -[QuestViewScroller loadBackground]  @ 0x00139e70
void QuestViewScroller::loadBackground()
{
    _background = Sprite::create("QuestViewScrollerBG.png");
    _background->setPosition(Vec2(27.0f, GameData::sharedData()->ipad() ? 275.0f : 136.0f));
    addChild(_background, 0);
}

// PORT: -[QuestViewScroller loadCursor]  @ 0x00139f28
void QuestViewScroller::loadCursor()
{
    _cursor = Sprite::create("QuestViewScrollerCursor.png");
    _cursor->setPosition(Vec2(27.0f, 227.0f - _movementStep * static_cast<float>(_selectedIndex)));
    addChild(_cursor, 0);
}

// PORT: -[QuestViewScroller loadMenu]  @ 0x00139fd0
void QuestViewScroller::loadMenu()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 0);

    bool ipad = GameData::sharedData()->ipad();
    auto* up  = MenuItemImage::create("QuestViewScrollerUp1.png", "QuestViewScrollerUp2.png",
                                      [this](ax::Object*) { upButton(); });
    up->setPosition(Vec2(27.0f, ipad ? 510.0f : 255.0f));
    _menu->addChild(up, 0);

    auto* down = MenuItemImage::create("QuestViewScrollerUp1.png", "QuestViewScrollerUp2.png",
                                       [this](ax::Object*) { downButton(); });
    down->setPosition(Vec2(27.0f, ipad ? 45.0f : 28.0f));
    down->setRotation(180.0f);
    _menu->addChild(down, 0);
}

// PORT: -[QuestViewScroller calculateStep]  @ 0x0013a190
// The cursor travels 178 points (356 on iPad) over the list. With a single quest the division is by zero, as in the
// original.
void QuestViewScroller::calculateStep()
{
    double span   = _usingIPad ? 356.0 : 178.0;
    _movementStep = static_cast<float>(span / static_cast<double>(_quests - 1));
}

// PORT: -[QuestViewScroller repositionCursor]  @ 0x0013a1f0
void QuestViewScroller::repositionCursor()
{
    float top = GameData::sharedData()->ipad() ? 452.0f : 227.0f;
    _cursor->setPosition(Vec2(_cursor->getPositionX(), top - _movementStep * static_cast<float>(_selectedIndex)));
}

// PORT: -[QuestViewScroller upButton]  @ 0x0013a2f0
void QuestViewScroller::upButton()
{
    auto* questView = dynamic_cast<QuestView*>(getParent());
    if (!questView)
    {
        // The original also forwards the press to the parent here; only the quest log ever holds this scroller.
        if (_selectedIndex < 1)
            return;
        _selectedIndex -= 1;
        repositionCursor();
        return;
    }
    if (questView->canScroll() && _selectedIndex > 0)
    {
        _selectedIndex -= 1;
        repositionCursor();
        questView->upButton();
    }
}

// PORT: -[QuestViewScroller downButton]  @ 0x0013a3dc
void QuestViewScroller::downButton()
{
    auto* questView = dynamic_cast<QuestView*>(getParent());
    if (!questView)
    {
        // The original steps up here and forwards "upButton" to the parent; only the quest log holds this scroller.
        if (_selectedIndex < 1)
            return;
        _selectedIndex -= 1;
        repositionCursor();
        return;
    }
    if (questView->canScroll() && _selectedIndex + 1 < _quests)
    {
        _selectedIndex += 1;
        repositionCursor();
        questView->downButton();
    }
}

// PORT: -[QuestViewScroller getQuestView]
QuestView* QuestViewScroller::getQuestView()
{
    return dynamic_cast<QuestView*>(getParent());
}

// PORT: -[QuestViewScroller getHatcheryList]  @ 0x0013a4fc
ax::Node* QuestViewScroller::getHatcheryList()
{
    return getParent();
}

// PORT: -[QuestViewScroller getMenu]
ax::Menu* QuestViewScroller::getMenu()
{
    return _menu;
}

}  // namespace mm
