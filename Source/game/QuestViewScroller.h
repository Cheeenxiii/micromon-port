#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class QuestViewScroller : public ax::Layer
{
public:
    QuestViewScroller()           = default;
    ~QuestViewScroller() override = default;

    bool initWithNumberQuestsAndIndex(int quests0, int index1);  // -[QuestViewScroller initWithNumberQuests:andIndex:]
    void setIndex(int index0);                                   // -[QuestViewScroller setIndex:]
    void loadBackground();                                       // -[QuestViewScroller loadBackground]
    void loadCursor();                                           // -[QuestViewScroller loadCursor]
    void loadMenu();                                             // -[QuestViewScroller loadMenu]
    void calculateStep();                                        // -[QuestViewScroller calculateStep]
    void repositionCursor();                                     // -[QuestViewScroller repositionCursor]
    void upButton();                                             // -[QuestViewScroller upButton]
    void downButton();                                           // -[QuestViewScroller downButton]
    ax::Object* getQuestView();                                  // -[QuestViewScroller getQuestView]
    ax::ValueVector getHatcheryList();                           // -[QuestViewScroller getHatcheryList]
    ax::Menu* getMenu();                                         // -[QuestViewScroller getMenu]

protected:
    ax::Sprite* _background{nullptr};  // 0xec
    ax::Sprite* _cursor{nullptr};      // 0xf0
    ax::Menu* _menu{nullptr};          // 0xf4
    float _movementStep{};             // 0xf8
    int _quests{};                     // 0xfc
    int _selectedIndex{};              // 0x100
    bool _usingIPad{};                 // 0x104
};
}  // namespace mm
