#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleTurnManager : public ax::Node
{
public:
    PROBattleTurnManager()           = default;
    ~PROBattleTurnManager() override = default;

    bool initWithSleepingOrBumped(bool sleeping0, bool bumped1);  // -[PROBattleTurnManager initWithSleeping:orBumped:]
    bool initWithSleepingOrBumpedAndBackFirst(
        bool sleeping0,
        bool bumped1,
        bool first2);  // -[PROBattleTurnManager initWithSleeping:orBumped:andBackFirst:]
    void loadWithBackMonsterDataAndFrontMonsterDataAndModifier(
        const ax::ValueMap& data0,
        const ax::ValueMap& data1,
        const ax::Vec2& modifier2);  // -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:]
    void loadWithBackMonsterDataAndFrontMonsterDataAndModifierAndExtras(
        const ax::ValueMap& data0,
        const ax::ValueMap& data1,
        const ax::Vec2& modifier2,
        const ax::Vec2&
            extras3);  // -[PROBattleTurnManager loadWithBackMonsterData:andFrontMonsterData:andModifier:andExtras:]
    void loadBackground();                                        // -[PROBattleTurnManager loadBackground]
    void loadArrow();                                             // -[PROBattleTurnManager loadArrow]
    void loadInitialSlots();                                      // -[PROBattleTurnManager loadInitialSlots]
    void executeLogic();                                          // -[PROBattleTurnManager executeLogic]
    void spendTurn();                                             // -[PROBattleTurnManager spendTurn]
    void stunMonsterForDirection(const std::string& direction0);  // -[PROBattleTurnManager stunMonsterForDirection:]
    void addSlotAndIndex(const std::string& slot0, int index1);   // -[PROBattleTurnManager addSlot:andIndex:]
    void removeAllSlots();                                        // -[PROBattleTurnManager removeAllSlots]
    void removeSlot(ax::Node* slot0);                             // -[PROBattleTurnManager removeSlot:]
    void animateFirstSlot();                                      // -[PROBattleTurnManager animateFirstSlot]
    void animateSlotAtIndex(int index0);                          // -[PROBattleTurnManager animateSlotAtIndex:]
    std::string currentTurn();                                    // -[PROBattleTurnManager currentTurn]
    void normalizeSpeeds();                                       // -[PROBattleTurnManager normalizeSpeeds]
    void normalizeSpeed(float* speed0);                           // -[PROBattleTurnManager normalizeSpeed:]
    float backExtra() const { return _backExtra; }                // PORT: -[PROBattleTurnManager backExtra] (generated)
    void setBackExtra(float v) { _backExtra = v; }    // PORT: -[PROBattleTurnManager setBackExtra:] (generated)
    float frontExtra() const { return _frontExtra; }  // PORT: -[PROBattleTurnManager frontExtra] (generated)
    void setFrontExtra(float v) { _frontExtra = v; }  // PORT: -[PROBattleTurnManager setFrontExtra:] (generated)
    float backSpeed() const { return _backSpeed; }    // PORT: -[PROBattleTurnManager backSpeed] (generated)
    void setBackSpeed(float v) { _backSpeed = v; }    // PORT: -[PROBattleTurnManager setBackSpeed:] (generated)
    float frontSpeed() const { return _frontSpeed; }  // PORT: -[PROBattleTurnManager frontSpeed] (generated)
    void setFrontSpeed(float v) { _frontSpeed = v; }  // PORT: -[PROBattleTurnManager setFrontSpeed:] (generated)
    bool gotFirstTurnFromMultiplayer() const
    {
        return _gotFirstTurnFromMultiplayer;
    }  // PORT: -[PROBattleTurnManager gotFirstTurnFromMultiplayer] (generated)
    void setGotFirstTurnFromMultiplayer(bool v)
    {
        _gotFirstTurnFromMultiplayer = v;
    }  // PORT: -[PROBattleTurnManager setGotFirstTurnFromMultiplayer:] (generated)
    bool giveFirstTurnToEnemy() const
    {
        return _giveFirstTurnToEnemy;
    }  // PORT: -[PROBattleTurnManager giveFirstTurnToEnemy] (generated)
    void setGiveFirstTurnToEnemy(bool v)
    {
        _giveFirstTurnToEnemy = v;
    }  // PORT: -[PROBattleTurnManager setGiveFirstTurnToEnemy:] (generated)

protected:
    ax::Vector<ax::Sprite*> _slots;         // 0xe8
    ax::Sprite* _background{nullptr};       // 0xec
    ax::Sprite* _arrow{nullptr};            // 0xf0
    ax::Texture2D* _backTexture{nullptr};   // 0xf4
    ax::Texture2D* _frontTexture{nullptr};  // 0xf8
    float _backSpeed{};                     // 0xfc
    float _frontSpeed{};                    // 0x100
    float _backCounter{};                   // 0x104
    float _frontCounter{};                  // 0x108
    bool _sleeping{};                       // 0x10c
    bool _bumped{};                         // 0x10d
    std::string _backFileName{};            // 0x110
    std::string _frontFileName{};           // 0x114
    std::string _backElement{};             // 0x118
    std::string _frontElement{};            // 0x11c
    float _backExtra{};                     // 0x120
    float _frontExtra{};                    // 0x124
    bool _lastWasBack{};                    // 0x128
    bool _backFirst{};                      // 0x129
    bool _gotFirstTurnFromMultiplayer{};    // 0x12a
    bool _usingIPad{};                      // 0x12b
    bool _giveFirstTurnToEnemy{};           // 0x12c
};
}  // namespace mm
