#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerPartySkills : public ax::Layer
{
public:
    MLinkerPartySkills()           = default;
    ~MLinkerPartySkills() override = default;

    // The monster is the party entry of the save data itself (shared by reference): choosing skills
    // changes its "Skills" and "PassiveSkill" in place.
    bool initWithData(ax::ValueMap& data0);                   // -[MLinkerPartySkills initWithData:]
    void onEnter() override;                                  // -[MLinkerPartySkills onEnter]
    void loadLeftPanel();                                     // -[MLinkerPartySkills loadLeftPanel]
    void setPaddingForLabelTo(ax::Label* label0, float to1);  // -[MLinkerPartySkills setPaddingForLabel:to:]
    void loadDialog();                                        // -[MLinkerPartySkills loadDialog]
    void loadSystemLabels();                                  // -[MLinkerPartySkills loadSystemLabels]
    void loadDescriptionWithText(const std::string& text0);   // -[MLinkerPartySkills loadDescriptionWithText:]
    void loadActiveSkillsMenu();                              // -[MLinkerPartySkills loadActiveSkillsMenu]
    void loadPassiveSkillsMenu();                             // -[MLinkerPartySkills loadPassiveSkillsMenu]
    ax::Label* labelWithSizeAndColorAt(const std::string& label0,
                                       float size1,
                                       const ax::Color3B& color2,
                                       const ax::Vec2& at3);  // -[MLinkerPartySkills label:withSize:andColor:at:]
    void populateSkillSlotWithSkillAndLevelRequirementAndActive(
        ax::MenuItem* slot0,
        const std::string& skill1,
        int requirement2,
        bool active3);  // -[MLinkerPartySkills populateSkillSlot:withSkill:andLevelRequirement:andActive:]
    void activeSkillSlotPressed(ax::Object* pressed0);   // -[MLinkerPartySkills activeSkillSlotPressed:]
    void passiveSkillSlotPressed(ax::Object* pressed0);  // -[MLinkerPartySkills passiveSkillSlotPressed:]
    void activateSkillAtSlotIndex(int index0);           // -[MLinkerPartySkills activateSkillAtSlotIndex:]
    void activatePassiveSkillAtSlotIndex(int index0);    // -[MLinkerPartySkills activatePassiveSkillAtSlotIndex:]
    void deactivateSkillAtSlotIndex(int index0);         // -[MLinkerPartySkills deactivateSkillAtSlotIndex:]
    void deactivatePassiveSkillAtSlotIndex(int index0);  // -[MLinkerPartySkills deactivatePassiveSkillAtSlotIndex:]

protected:
    // Puts the hand cursor next to a skill slot, bobbing sideways.
    void moveHandCursorTo(ax::Node* slot);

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
    ax::Sprite* _panel{nullptr};                  // 0x114
    ax::Sprite* _handCursor{nullptr};             // 0x118
    int _activeIndex{};                           // 0x11c
    int _passiveIndex{};                          // 0x120
    bool _usingIPad{};                            // 0x124
};
}  // namespace mm
