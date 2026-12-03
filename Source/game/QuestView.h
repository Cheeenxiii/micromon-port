#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class QuestView : public ax::Layer
{
public:
    QuestView()           = default;
    ~QuestView() override = default;

    bool initWithQuests(const ax::ValueVector& quests0);          // -[QuestView initWithQuests:]
    void sortQuests(const ax::ValueVector& quests0);              // -[QuestView sortQuests:]
    void loadQuestMenu();                                         // -[QuestView loadQuestMenu]
    void loadQuestSelector();                                     // -[QuestView loadQuestSelector]
    void loadScroller();                                          // -[QuestView loadScroller]
    void loadQuestDialogForQuest(const ax::ValueVector& quest0);  // -[QuestView loadQuestDialogForQuest:]
    void loadBackButton();                                        // -[QuestView loadBackButton]
    void loadNoQuestsMessage();                                   // -[QuestView loadNoQuestsMessage]
    void loadMoreArrows();                                        // -[QuestView loadMoreArrows]
    void updateMoreArrows();                                      // -[QuestView updateMoreArrows]
    void upButton();                                              // -[QuestView upButton]
    void downButton();                                            // -[QuestView downButton]
    void moveMenuUp();                                            // -[QuestView moveMenuUp]
    void moveMenuDown();                                          // -[QuestView moveMenuDown]
    void moveCursorUp();                                          // -[QuestView moveCursorUp]
    void moveCursorDown();                                        // -[QuestView moveCursorDown]
    void slotPressed(ax::Object* pressed0);                       // -[QuestView slotPressed:]
    void setButtonsTo(bool to0);                                  // -[QuestView setButtonsTo:]
    void allowScroll();                                           // -[QuestView allowScroll]
    void goBack();                                                // -[QuestView goBack]
    ax::Object* firstVisibleQuestButton();                        // -[QuestView firstVisibleQuestButton]
    ax::Object* lastInvisibleQuestButton();                       // -[QuestView lastInvisibleQuestButton]
    void makeVisible(ax::Object* visible0);                       // -[QuestView makeVisible:]
    void makeInvisible(ax::Object* invisible0);                   // -[QuestView makeInvisible:]
    bool canScroll() const { return _canScroll; }                 // PORT: -[QuestView canScroll] (generated)
    void setCanScroll(bool v) { _canScroll = v; }                 // PORT: -[QuestView setCanScroll:] (generated)

protected:
    ax::ValueVector _questsToDisplay{};     // 0xec
    ax::Menu* _menu{nullptr};               // 0xf0
    ax::Sprite* _slotSelector{nullptr};     // 0xf4
    int _selectedQuest{};                   // 0xf8
    QuestViewScroller* _scroller{nullptr};  // 0xfc
    QuestDialog* _questDialog{nullptr};     // 0x100
    ax::Menu* _backMenu{nullptr};           // 0x104
    bool _canScroll{};                      // 0x108
    ax::Sprite* _upMoreArrow{nullptr};      // 0x10c
    ax::Sprite* _downMoreArrow{nullptr};    // 0x110
    bool _usingIPad{};                      // 0x114
};
}  // namespace mm
