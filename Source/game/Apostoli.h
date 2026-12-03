#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Apostoli : public ax::Layer
{
public:
    Apostoli()           = default;
    ~Apostoli() override = default;

    bool init() override;       // -[Apostoli init]
    void loadBackground();      // -[Apostoli loadBackground]
    void loadTitle();           // -[Apostoli loadTitle]
    void loadQuestView();       // -[Apostoli loadQuestView]
    static ax::Scene* scene();  // +[Apostoli scene]

protected:
    ax::Sprite* _background{nullptr};       // 0xec
    ax::Sprite* _title{nullptr};            // 0xf0
    QuestView* _currentQuestView{nullptr};  // 0xf4
};
}  // namespace mm
