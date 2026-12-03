#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleScore : public ax::Layer
{
public:
    PROBattleScore()           = default;
    ~PROBattleScore() override = default;

    bool init() override;                           // -[PROBattleScore init]
    void loadBlackScreen();                         // -[PROBattleScore loadBlackScreen]
    void loadSlots();                               // -[PROBattleScore loadSlots]
    void setCurrentExperiences();                   // -[PROBattleScore setCurrentExperiences]
    void displayStarSlots();                        // -[PROBattleScore displayStarSlots]
    void displayStars();                            // -[PROBattleScore displayStars]
    void setStarAnimationForStar(ax::Node* star0);  // -[PROBattleScore setStarAnimationForStar:]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PROBattleScore ccTouchesEnded:withEvent:]

protected:
    ax::Sprite* _blackScreen{nullptr};  // 0xec
};
}  // namespace mm
