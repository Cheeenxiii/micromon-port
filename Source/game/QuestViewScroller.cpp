#include "game/QuestViewScroller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[QuestViewScroller initWithNumberQuests:andIndex:]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool QuestViewScroller::initWithNumberQuestsAndIndex(int quests0, int index1)
{
  if (!ax::Layer::init())
    return false;
  {
    _quests = quests0;
    _selectedIndex = index1;
    auto IVar2 = GameData::sharedData();
    auto cVar1 = (IVar2)->ipad();
    _usingIPad = cVar1;
    this->calculateStep();
    this->loadBackground();
    this->loadCursor();
    this->loadMenu();
    this->repositionCursor();
  }
  return true;
}

// PORT: -[QuestViewScroller setIndex:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void QuestViewScroller::setIndex(int index0)
{
  _selectedIndex = index0;
  this->repositionCursor();
  return;
}

// PORT: -[QuestViewScroller loadBackground]  @ 0x00139e70
void QuestViewScroller::loadBackground()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller loadCursor]  @ 0x00139f28
void QuestViewScroller::loadCursor()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller loadMenu]  @ 0x00139fd0
void QuestViewScroller::loadMenu()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller calculateStep]  @ 0x0013a190
void QuestViewScroller::calculateStep()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller repositionCursor]  @ 0x0013a1f0
void QuestViewScroller::repositionCursor()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller upButton]  @ 0x0013a2f0
void QuestViewScroller::upButton()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller downButton]  @ 0x0013a3dc
void QuestViewScroller::downButton()
{
    TODO_PORT();
}

// PORT: -[QuestViewScroller getQuestView]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* QuestViewScroller::getQuestView()
{
  auto IVar1 = this->getParent();
  return IVar1;
}

// PORT: -[QuestViewScroller getHatcheryList]  @ 0x0013a4fc
ax::ValueVector QuestViewScroller::getHatcheryList()
{
    TODO_PORT(); return {};
}

// PORT: -[QuestViewScroller getMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* QuestViewScroller::getMenu()
{
  return _menu;
}

}  // namespace mm
