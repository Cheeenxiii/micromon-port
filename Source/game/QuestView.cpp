#include "game/QuestView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[QuestView initWithQuests:]  @ 0x001378e0
bool QuestView::initWithQuests(const ax::ValueVector& quests0)
{
    TODO_PORT(); return {};
}

// PORT: -[QuestView sortQuests:]  @ 0x00137a24
void QuestView::sortQuests(const ax::ValueVector& quests0)
{
    TODO_PORT();
}

// PORT: -[QuestView loadQuestMenu]  @ 0x00137d48
void QuestView::loadQuestMenu()
{
    TODO_PORT();
}

// PORT: -[QuestView loadQuestSelector]  @ 0x00138348
void QuestView::loadQuestSelector()
{
    TODO_PORT();
}

// PORT: -[QuestView loadScroller]  @ 0x00138448
void QuestView::loadScroller()
{
    TODO_PORT();
}

// PORT: -[QuestView loadQuestDialogForQuest:]  @ 0x00138638
void QuestView::loadQuestDialogForQuest(const ax::ValueVector& quest0)
{
    TODO_PORT();
}

// PORT: -[QuestView loadBackButton]  @ 0x00138814
void QuestView::loadBackButton()
{
    TODO_PORT();
}

// PORT: -[QuestView loadNoQuestsMessage]  @ 0x00138a9c
void QuestView::loadNoQuestsMessage()
{
    TODO_PORT();
}

// PORT: -[QuestView loadMoreArrows]  @ 0x00138c44
void QuestView::loadMoreArrows()
{
    TODO_PORT();
}

// PORT: -[QuestView updateMoreArrows]  @ 0x00138e50
void QuestView::updateMoreArrows()
{
    TODO_PORT();
}

// PORT: -[QuestView upButton]  @ 0x00138e94
void QuestView::upButton()
{
    TODO_PORT();
}

// PORT: -[QuestView downButton]  @ 0x00138fbc
void QuestView::downButton()
{
    TODO_PORT();
}

// PORT: -[QuestView moveMenuUp]  @ 0x001390e4
void QuestView::moveMenuUp()
{
    TODO_PORT();
}

// PORT: -[QuestView moveMenuDown]  @ 0x00139368
void QuestView::moveMenuDown()
{
    TODO_PORT();
}

// PORT: -[QuestView moveCursorUp]  @ 0x001395ec
void QuestView::moveCursorUp()
{
    TODO_PORT();
}

// PORT: -[QuestView moveCursorDown]  @ 0x00139700
void QuestView::moveCursorDown()
{
    TODO_PORT();
}

// PORT: -[QuestView slotPressed:]  @ 0x00139818
void QuestView::slotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[QuestView setButtonsTo:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void QuestView::setButtonsTo(bool to0)
{
  auto IVar1 = GameData::sharedData();
  auto IVar2 = (_scroller)->getMenu();
  (IVar1)->setMenuToEnabledValue(IVar2, to0);
  IVar1 = GameData::sharedData();
  (IVar1)->setMenuToEnabledValue(_menu, to0);
  return;
}

// PORT: -[QuestView allowScroll]
// PORT-AUTO: tools/codegen/transpile.py (review)
void QuestView::allowScroll()
{
  this->unschedule("allowScroll");
  _canScroll = 1;
  return;
}

// PORT: -[QuestView goBack]  @ 0x00139a10
void QuestView::goBack()
{
    TODO_PORT();
}

// PORT: -[QuestView firstVisibleQuestButton]  @ 0x00139af0
ax::Object* QuestView::firstVisibleQuestButton()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[QuestView lastInvisibleQuestButton]  @ 0x00139bd8
ax::Object* QuestView::lastInvisibleQuestButton()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[QuestView makeVisible:]  @ 0x00139cc4
void QuestView::makeVisible(ax::Object* visible0)
{
    TODO_PORT();
}

// PORT: -[QuestView makeInvisible:]  @ 0x00139cd8
void QuestView::makeInvisible(ax::Object* invisible0)
{
    TODO_PORT();
}

}  // namespace mm
