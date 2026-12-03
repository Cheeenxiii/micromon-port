#include "game/PROBattleTutorial.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleTutorial init]  @ 0x001a53d8
bool PROBattleTutorial::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[PROBattleTutorial nextStep]  @ 0x001a549c
void PROBattleTutorial::nextStep()
{
    TODO_PORT();
}

// PORT: -[PROBattleTutorial createSpriteWithFile:at:withMovement:andTag:]  @ 0x001a80ac
void PROBattleTutorial::createSpriteWithFileAtWithMovementAndTag(const std::string& file0,
                                                                 const ax::Vec2& at1,
                                                                 int movement2,
                                                                 int tag3)
{
    TODO_PORT();
}

// PORT: -[PROBattleTutorial flipHorizontallyLastSprite]  @ 0x001a8394
void PROBattleTutorial::flipHorizontallyLastSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleTutorial flipVerticallyLastSprite]  @ 0x001a83e8
void PROBattleTutorial::flipVerticallyLastSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleTutorial attachInstructionToLastSprite]
// PORT-AUTO
void PROBattleTutorial::attachInstructionToLastSprite()
{
    return;
}

// PORT: -[PROBattleTutorial killLastSprite]  @ 0x001a8440
void PROBattleTutorial::killLastSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleTutorial battleScene]
// PORT-AUTO
PROBattleScene* PROBattleTutorial::battleScene()
{
    auto IVar1 = this->getParent();
    return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleTutorial ccTouchesEnded:withEvent:]  @ 0x001a852c
void PROBattleTutorial::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    TODO_PORT();
}

}  // namespace mm
