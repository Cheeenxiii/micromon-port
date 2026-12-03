#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleExperienceBar : public ax::Node
{
public:
    PROBattleExperienceBar()           = default;
    ~PROBattleExperienceBar() override = default;

    bool init() override;  // -[PROBattleExperienceBar init]
    void loadSprites();    // -[PROBattleExperienceBar loadSprites]
    void loadBar();        // -[PROBattleExperienceBar loadBar]
    void refreshBarWithCurrentAndMax(float current0,
                                     float max1);  // -[PROBattleExperienceBar refreshBarWithCurrent:andMax:]

protected:
    ax::Sprite* _backgroundSprite{nullptr};  // 0xe8
    ax::Sprite* _topSprite{nullptr};         // 0xec
    PROBar* _bar{nullptr};                   // 0xf0
};
}  // namespace mm
