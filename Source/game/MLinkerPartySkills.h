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

    bool initWithData(const ax::ValueMap& data0);                     // -[MLinkerPartySkills initWithData:]
    void onEnter() override;                                          // -[MLinkerPartySkills onEnter]
    void loadLeftPanel();                                             // -[MLinkerPartySkills loadLeftPanel]
    void setPaddingForLabelTo(const std::string& label0, float to1);  // -[MLinkerPartySkills setPaddingForLabel:to:]
    void loadDialog();                                                // -[MLinkerPartySkills loadDialog]
    void loadSystemLabels();                                          // -[MLinkerPartySkills loadSystemLabels]
    void loadDescriptionWithText(const std::string& text0);           // -[MLinkerPartySkills loadDescriptionWithText:]
    void loadActiveSkillsMenu();                                      // -[MLinkerPartySkills loadActiveSkillsMenu]
    void loadPassiveSkillsMenu();                                     // -[MLinkerPartySkills loadPassiveSkillsMenu]
    std::string labelWithSizeAndColorAt(const std::string& label0,
                                        float size1,
                                        const ax::Color3B& color2,
                                        const ax::Vec2& at3);  // -[MLinkerPartySkills label:withSize:andColor:at:]
    void populateSkillSlotWithSkillAndLevelRequirementAndActive(
        const ax::ValueVector& slot0,
        const ax::ValueVector& skill1,
        int requirement2,
        bool active3);  // -[MLinkerPartySkills populateSkillSlot:withSkill:andLevelRequirement:andActive:]
    void activeSkillSlotPressed(ax::Object* pressed0);   // -[MLinkerPartySkills activeSkillSlotPressed:]
    void passiveSkillSlotPressed(ax::Object* pressed0);  // -[MLinkerPartySkills passiveSkillSlotPressed:]
    void activateSkillAtSlotIndex(int index0);           // -[MLinkerPartySkills activateSkillAtSlotIndex:]
    void activatePassiveSkillAtSlotIndex(int index0);    // -[MLinkerPartySkills activatePassiveSkillAtSlotIndex:]
    void deactivateSkillAtSlotIndex(int index0);         // -[MLinkerPartySkills deactivateSkillAtSlotIndex:]
    void deactivatePassiveSkillAtSlotIndex(int index0);  // -[MLinkerPartySkills deactivatePassiveSkillAtSlotIndex:]

protected:
    ax::ValueMap _data{};                        // 0xec
    ax::ValueVector _descriptionLabels{};        // 0xf0
    ax::Sprite* _background{nullptr};            // 0xf4
    PROBattleMonster* _monsterSprite{nullptr};   // 0xf8
    ax::Menu* _activeSkillsMenu{nullptr};        // 0xfc
    ax::Menu* _passiveSkillsMenu{nullptr};       // 0x100
    ax::ValueVector _loadedActiveSkills{};       // 0x104
    ax::ValueVector _loadedPassiveSkills{};      // 0x108
    ax::ValueVector _activeSkillPermissions{};   // 0x10c
    ax::ValueVector _passiveSkillPermissions{};  // 0x110
    ax::Sprite* _panel{nullptr};                 // 0x114
    ax::Sprite* _handCursor{nullptr};            // 0x118
    int _activeIndex{};                          // 0x11c
    int _passiveIndex{};                         // 0x120
    bool _usingIPad{};                           // 0x124
};
}  // namespace mm
