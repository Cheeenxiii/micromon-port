#include "game/SkillTree.h"

using namespace ax;

namespace mm
{
// PORT: -[SkillTree init]  @ 0x0014dd9c
bool SkillTree::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[SkillTree initWithMicromonData:]  @ 0x0014df74
bool SkillTree::initWithMicromonData(const ax::ValueMap& data0)
{
    TODO_PORT();
    return {};
}

// PORT: -[SkillTree loadBackground]  @ 0x0014dfdc
void SkillTree::loadBackground()
{
    TODO_PORT();
}

// PORT: -[SkillTree loadMonsterSprite]  @ 0x0014e0b8
void SkillTree::loadMonsterSprite()
{
    TODO_PORT();
}

// PORT: -[SkillTree loadSystemLabels]  @ 0x0014e1d8
void SkillTree::loadSystemLabels()
{
    TODO_PORT();
}

// PORT: -[SkillTree loadDescriptionWithText:]  @ 0x0014e53c
void SkillTree::loadDescriptionWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[SkillTree loadActiveSkillsMenu]  @ 0x0014e83c
void SkillTree::loadActiveSkillsMenu()
{
    TODO_PORT();
}

// PORT: -[SkillTree loadPassiveSkillsMenu]  @ 0x0014eca0
void SkillTree::loadPassiveSkillsMenu()
{
    TODO_PORT();
}

// PORT: -[SkillTree label:withSize:andColor:at:]  @ 0x0014f0c8
std::string SkillTree::labelWithSizeAndColorAt(const std::string& label0,
                                               float size1,
                                               const ax::Color3B& color2,
                                               const ax::Vec2& at3)
{
    TODO_PORT();
    return {};
}

// PORT: -[SkillTree populateSkillSlot:withSkill:andLevelRequirement:andActive:]  @ 0x0014f144
void SkillTree::populateSkillSlotWithSkillAndLevelRequirementAndActive(const ax::ValueVector& slot0,
                                                                       const ax::ValueVector& skill1,
                                                                       int requirement2,
                                                                       bool active3)
{
    TODO_PORT();
}

// PORT: -[SkillTree activeSkillSlotPressed:]  @ 0x0014f560
void SkillTree::activeSkillSlotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[SkillTree passiveSkillSlotPressed:]  @ 0x0014f708
void SkillTree::passiveSkillSlotPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[SkillTree activateSkillAtSlotIndex:]  @ 0x0014f8c8
void SkillTree::activateSkillAtSlotIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[SkillTree activatePassiveSkillAtSlotIndex:]  @ 0x0014f9dc
void SkillTree::activatePassiveSkillAtSlotIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[SkillTree deactivateSkillAtSlotIndex:]  @ 0x0014fabc
void SkillTree::deactivateSkillAtSlotIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[SkillTree deactivatePassiveSkillAtSlotIndex:]  @ 0x0014fbd0
void SkillTree::deactivatePassiveSkillAtSlotIndex(int index0)
{
    TODO_PORT();
}

// PORT: +[SkillTree scene]  @ 0x0014dd4c
ax::Scene* SkillTree::scene()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
