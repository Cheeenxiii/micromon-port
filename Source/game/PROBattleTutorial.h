#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleTutorial : public ax::Layer
{
public:
    PROBattleTutorial()           = default;
    ~PROBattleTutorial() override = default;

    bool init() override;  // -[PROBattleTutorial init]
    void nextStep();       // -[PROBattleTutorial nextStep]
    void createSpriteWithFileAtWithMovementAndTag(
        const std::string& file0,
        const ax::Vec2& at1,
        int movement2,
        int tag3);                         // -[PROBattleTutorial createSpriteWithFile:at:withMovement:andTag:]
    void flipHorizontallyLastSprite();     // -[PROBattleTutorial flipHorizontallyLastSprite]
    void flipVerticallyLastSprite();       // -[PROBattleTutorial flipVerticallyLastSprite]
    void attachInstructionToLastSprite();  // -[PROBattleTutorial attachInstructionToLastSprite]
    void killLastSprite();                 // -[PROBattleTutorial killLastSprite]
    PROBattleScene* battleScene();         // -[PROBattleTutorial battleScene]
    // [tutorial schedule:@selector(nextStep) interval:t], as the battle menu and item selector do.
    // nextStep unschedules itself under the same key.
    void scheduleNextStep(float interval);
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PROBattleTutorial ccTouchesEnded:withEvent:]
    int step() const { return _step; }                // PORT: -[PROBattleTutorial step] (generated)
    void setStep(int v) { _step = v; }                // PORT: -[PROBattleTutorial setStep:] (generated)

protected:
    int _step{};                       // 0xec
    ax::Vector<ax::Sprite*> _sprites;  // 0xf0
    bool _usingIPad{};                 // 0xf4
};
}  // namespace mm
