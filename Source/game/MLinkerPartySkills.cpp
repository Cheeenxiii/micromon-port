#include "stubs/MLinkerPartySkills.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[MLinkerPartySkills initWithData:]
bool MLinkerPartySkills::initWithData(const ax::ValueMap& data0)
{
    return {};
}

// STUB (online feature): -[MLinkerPartySkills onEnter]
void MLinkerPartySkills::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// STUB (online feature): -[MLinkerPartySkills loadLeftPanel]
void MLinkerPartySkills::loadLeftPanel() {}

// STUB (online feature): -[MLinkerPartySkills setPaddingForLabel:to:]
void MLinkerPartySkills::setPaddingForLabelTo(const std::string& label0, float to1) {}

// STUB (online feature): -[MLinkerPartySkills loadDialog]
void MLinkerPartySkills::loadDialog() {}

// STUB (online feature): -[MLinkerPartySkills loadSystemLabels]
void MLinkerPartySkills::loadSystemLabels() {}

// STUB (online feature): -[MLinkerPartySkills loadDescriptionWithText:]
void MLinkerPartySkills::loadDescriptionWithText(const std::string& text0) {}

// STUB (online feature): -[MLinkerPartySkills loadActiveSkillsMenu]
void MLinkerPartySkills::loadActiveSkillsMenu() {}

// STUB (online feature): -[MLinkerPartySkills loadPassiveSkillsMenu]
void MLinkerPartySkills::loadPassiveSkillsMenu() {}

// STUB (online feature): -[MLinkerPartySkills label:withSize:andColor:at:]
std::string MLinkerPartySkills::labelWithSizeAndColorAt(const std::string& label0,
                                                        float size1,
                                                        const ax::Color3B& color2,
                                                        const ax::Vec2& at3)
{
    return {};
}

// STUB (online feature): -[MLinkerPartySkills populateSkillSlot:withSkill:andLevelRequirement:andActive:]
void MLinkerPartySkills::populateSkillSlotWithSkillAndLevelRequirementAndActive(const ax::ValueVector& slot0,
                                                                                const ax::ValueVector& skill1,
                                                                                int requirement2,
                                                                                bool active3)
{}

// STUB (online feature): -[MLinkerPartySkills activeSkillSlotPressed:]
void MLinkerPartySkills::activeSkillSlotPressed(ax::Object* pressed0) {}

// STUB (online feature): -[MLinkerPartySkills passiveSkillSlotPressed:]
void MLinkerPartySkills::passiveSkillSlotPressed(ax::Object* pressed0) {}

// STUB (online feature): -[MLinkerPartySkills activateSkillAtSlotIndex:]
void MLinkerPartySkills::activateSkillAtSlotIndex(int index0) {}

// STUB (online feature): -[MLinkerPartySkills activatePassiveSkillAtSlotIndex:]
void MLinkerPartySkills::activatePassiveSkillAtSlotIndex(int index0) {}

// STUB (online feature): -[MLinkerPartySkills deactivateSkillAtSlotIndex:]
void MLinkerPartySkills::deactivateSkillAtSlotIndex(int index0) {}

// STUB (online feature): -[MLinkerPartySkills deactivatePassiveSkillAtSlotIndex:]
void MLinkerPartySkills::deactivatePassiveSkillAtSlotIndex(int index0) {}

}  // namespace mm
