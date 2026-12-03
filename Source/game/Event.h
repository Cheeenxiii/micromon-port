#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Event : public ax::Node
{
public:
    Event() = default;
    ~Event() override;

    bool initWithInfo(const ax::ValueMap& info0);                 // -[Event initWithInfo:]
    void loadGraphic();                                           // -[Event loadGraphic]
    void loadNPCSpriteWithFile(const std::string& file0);         // -[Event loadNPCSpriteWithFile:]
    void loadNormalSpriteWithFile(const std::string& file0);      // -[Event loadNormalSpriteWithFile:]
    void loadPosition();                                          // -[Event loadPosition]
    void setNPCDirection(const std::string& direction0);          // -[Event setNPCDirection:]
    ax::Rect getCollisionRect();                                  // -[Event getCollisionRect]
    void refreshQuestSignal();                                    // -[Event refreshQuestSignal]
    void displayEmotion(const std::string& emotion0);             // -[Event displayEmotion:]
    void saveTempPosition();                                      // -[Event saveTempPosition]
    void returnToTempPosition();                                  // -[Event returnToTempPosition]
    void updateZPosition(int position0);                          // -[Event updateZPosition:]
    bool canTriggerWithDirection(const std::string& direction0);  // -[Event canTriggerWithDirection:]
    bool isLetrero();                                             // -[Event isLetrero]
    bool isTalkable();                                            // -[Event isTalkable]
    void loadFlowerGlitter();                                     // -[Event loadFlowerGlitter]
    void spawnRandomFlowerGlitter();                              // -[Event spawnRandomFlowerGlitter]
    void spawnFlowerGlitterAt(const ax::Vec2& at0);               // -[Event spawnFlowerGlitterAt:]
    void killGlitter(ax::Object* glitter0);                       // -[Event killGlitter:]
    SpriteCharacter* npc() const { return _npc; }                 // PORT: -[Event npc] (generated)
    void setNpc(SpriteCharacter* v) { _npc = v; }                 // PORT: -[Event setNpc:] (generated)
    ax::Sprite* sprite() const { return _sprite; }                // PORT: -[Event sprite] (generated)
    void setSprite(ax::Sprite* v) { _sprite = v; }                // PORT: -[Event setSprite:] (generated)
    ax::ValueMap& eventData() { return _eventData; }              // PORT: -[Event eventData] (generated)
    const ax::ValueMap& eventData() const { return _eventData; }
    void setEventData(const ax::ValueMap& v) { _eventData = v; }  // PORT: -[Event setEventData:] (generated)
    int actionIndex() const { return _actionIndex; }              // PORT: -[Event actionIndex] (generated)
    void setActionIndex(int v) { _actionIndex = v; }              // PORT: -[Event setActionIndex:] (generated)
    ax::Sprite* questSignal() const { return _questSignal; }      // PORT: -[Event questSignal] (generated)
    void setQuestSignal(ax::Sprite* v) { _questSignal = v; }      // PORT: -[Event setQuestSignal:] (generated)
    int uniqueID() const { return _uniqueID; }                    // PORT: -[Event uniqueID] (generated)
    void setUniqueID(int v) { _uniqueID = v; }                    // PORT: -[Event setUniqueID:] (generated)
    bool tempGotPuzzleFloorSwitch() const
    {
        return _tempGotPuzzleFloorSwitch;
    }  // PORT: -[Event tempGotPuzzleFloorSwitch] (generated)
    void setTempGotPuzzleFloorSwitch(bool v)
    {
        _tempGotPuzzleFloorSwitch = v;
    }  // PORT: -[Event setTempGotPuzzleFloorSwitch:] (generated)
    ax::ValueVector& possibleTriggerDirections()
    {
        return _possibleTriggerDirections;
    }  // PORT: -[Event possibleTriggerDirections] (generated)
    const ax::ValueVector& possibleTriggerDirections() const { return _possibleTriggerDirections; }
    void setPossibleTriggerDirections(const ax::ValueVector& v)
    {
        _possibleTriggerDirections = v;
    }                                       // PORT: -[Event setPossibleTriggerDirections:] (generated)
    Sunburst* sun() const { return _sun; }  // PORT: -[Event sun] (generated)
    void setSun(Sunburst* v) { _sun = v; }  // PORT: -[Event setSun:] (generated)

protected:
    SpriteCharacter* _npc{nullptr};                   // 0xe8
    ax::Sprite* _sprite{nullptr};                     // 0xec
    ax::Sprite* _questSignal{nullptr};                // 0xf0
    ax::ValueMap _eventData{};                        // 0xf4
    int _actionIndex{};                               // 0xf8
    ax::Vec2 _tempPosition{};                         // 0xfc
    bool _tempGotPuzzleFloorSwitch{};                 // 0x104
    bool _upperLayer{};                               // 0x105
    int _uniqueID{};                                  // 0x108
    ax::ValueVector _possibleTriggerDirections{};     // 0x10c
    bool _talkable{};                                 // 0x110
    int _overridingZ{};                               // 0x114
    ax::SpriteBatchNode* _glitterBatchNode{nullptr};  // 0x118
    bool _usingIPad{};                                // 0x11c
    Sunburst* _sun{nullptr};                          // 0x120
};
}  // namespace mm
