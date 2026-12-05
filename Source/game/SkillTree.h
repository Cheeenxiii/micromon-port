#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SkillTree : public ax::Layer
{
public:
    SkillTree()           = default;
    ~SkillTree() override = default;

    bool init() override;  // -[SkillTree init]
    // The monster is the party entry of the save data itself (shared by reference): choosing skills
    // changes its "Skills" and "PassiveSkill" in place.
    bool initWithMicromonData(ax::ValueMap& data0);          // -[SkillTree initWithMicromonData:]
    void loadBackground();                                   // -[SkillTree loadBackground]
    void loadMonsterSprite();                                // -[SkillTree loadMonsterSprite]
    void loadSystemLabels();                                 // -[SkillTree loadSystemLabels]
    void loadDescriptionWithText(const std::string& text0);  // -[SkillTree loadDescriptionWithText:]
    void loadActiveSkillsMenu();                             // -[SkillTree loadActiveSkillsMenu]
    void loadPassiveSkillsMenu();                            // -[SkillTree loadPassiveSkillsMenu]
    ax::Label* labelWithSizeAndColorAt(const std::string& label0,
                                       float size1,
                                       const ax::Color3B& color2,
                                       const ax::Vec2& at3);  // -[SkillTree label:withSize:andColor:at:]
    void populateSkillSlotWithSkillAndLevelRequirementAndActive(
        ax::Node* slot0,
        const std::string& skill1,
        int requirement2,
        bool active3);  // -[SkillTree populateSkillSlot:withSkill:andLevelRequirement:andActive:]
    void activeSkillSlotPressed(ax::Object* pressed0);   // -[SkillTree activeSkillSlotPressed:]
    void passiveSkillSlotPressed(ax::Object* pressed0);  // -[SkillTree passiveSkillSlotPressed:]
    void activateSkillAtSlotIndex(int index0);           // -[SkillTree activateSkillAtSlotIndex:]
    void activatePassiveSkillAtSlotIndex(int index0);    // -[SkillTree activatePassiveSkillAtSlotIndex:]
    void deactivateSkillAtSlotIndex(int index0);         // -[SkillTree deactivateSkillAtSlotIndex:]
    void deactivatePassiveSkillAtSlotIndex(int index0);  // -[SkillTree deactivatePassiveSkillAtSlotIndex:]
    static ax::Scene* scene();                           // +[SkillTree scene]

protected:
    ax::ValueMap* _data{nullptr};                 // 0xec
    ax::Vector<ax::Label*> _descriptionLabels{};  // 0xf0
    ax::Sprite* _background{nullptr};             // 0xf4
    PROBattleMonster* _monsterSprite{nullptr};    // 0xf8
    ax::Menu* _activeSkillsMenu{nullptr};         // 0xfc
    ax::Menu* _passiveSkillsMenu{nullptr};        // 0x100
    ax::ValueVector _loadedActiveSkills{};        // 0x104
    ax::ValueVector _loadedPassiveSkills{};       // 0x108
    ax::ValueVector _activeSkillPermissions{};    // 0x10c
    ax::ValueVector _passiveSkillPermissions{};   // 0x110
};
}  // namespace mm
