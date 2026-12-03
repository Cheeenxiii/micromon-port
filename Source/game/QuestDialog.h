#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class QuestDialog : public ax::Layer
{
public:
    QuestDialog()           = default;
    ~QuestDialog() override = default;

    bool initWithQuest(const ax::ValueVector& quest0);  // -[QuestDialog initWithQuest:]
    void loadDialog();                                  // -[QuestDialog loadDialog]
    void loadTitle();                                   // -[QuestDialog loadTitle]
    void loadDescription();                             // -[QuestDialog loadDescription]
    void loadStars();                                   // -[QuestDialog loadStars]
    void loadRewards();                                 // -[QuestDialog loadRewards]
    void loadStatus();                                  // -[QuestDialog loadStatus]
    void loadQuestGiverName();                          // -[QuestDialog loadQuestGiverName]
    void loadQuestGiverSprite();                        // -[QuestDialog loadQuestGiverSprite]

protected:
    ax::ValueMap _questData{};     // 0xec
    ax::Sprite* _dialog{nullptr};  // 0xf0
    bool _usingIPad{};             // 0xf4
};
}  // namespace mm
