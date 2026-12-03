#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleMonster : public ax::Node
{
public:
    PROBattleMonster() = default;
    ~PROBattleMonster() override;

    bool initWithDataAndDirection(ax::ValueMap& data0,
                                  const std::string& direction1);  // -[PROBattleMonster initWithData:andDirection:]
    bool initWithDataForInitialMicromonSelectionScreenAndDirection(
        const ax::ValueMap& screen0,
        const std::string&
            direction1);  // -[PROBattleMonster initWithDataForInitialMicromonSelectionScreen:andDirection:]
    void loadDataWithInstanceData(ax::ValueMap& data0);       // -[PROBattleMonster loadDataWithInstanceData:]
    void loadCache();                                         // -[PROBattleMonster loadCache]
    void unloadCache();                                       // -[PROBattleMonster unloadCache]
    void loadSprite();                                        // -[PROBattleMonster loadSprite]
    void playAnimationWithName(const std::string& name0);     // -[PROBattleMonster playAnimationWithName:]
    void playIdleAnimation();                                 // -[PROBattleMonster playIdleAnimation]
    void playAttackAnimation();                               // -[PROBattleMonster playAttackAnimation]
    void playDeathAnimation();                                // -[PROBattleMonster playDeathAnimation]
    void spawnShadow();                                       // -[PROBattleMonster spawnShadow]
    void stopSpawningShadows();                               // -[PROBattleMonster stopSpawningShadows]
    void playReviveAnimation();                               // -[PROBattleMonster playReviveAnimation]
    ax::Animate* animationForName(const std::string& name0);  // -[PROBattleMonster animationForName:]
    ax::Vector<ax::SpriteFrame*> animationFramesForName(
        const std::string& name0);               // -[PROBattleMonster animationFramesForName:]
    void prepareForReplacement();                // -[PROBattleMonster prepareForReplacement]
    ax::Vec2 battlePosition();                   // -[PROBattleMonster battlePosition]
    void spawnAnimationWithDelay(float delay0);  // -[PROBattleMonster spawnAnimationWithDelay:]
    void spawnAnimationWithDelayAndWholeDelay(
        float delay0,
        float delay1);                            // -[PROBattleMonster spawnAnimationWithDelay:andWholeDelay:]
    void doSpawnAnimation();                      // -[PROBattleMonster doSpawnAnimation]
    void doRedSpawnAnimation();                   // -[PROBattleMonster doRedSpawnAnimation]
    void doSlamHitAnimation();                    // -[PROBattleMonster doSlamHitAnimation]
    void recallAnimationWithDelay(float delay0);  // -[PROBattleMonster recallAnimationWithDelay:]
    void doRecallAnimation();                     // -[PROBattleMonster doRecallAnimation]
    void doRecallAnimationForEvolution();         // -[PROBattleMonster doRecallAnimationForEvolution]
    void doHitEffectAnimation();                  // -[PROBattleMonster doHitEffectAnimation]
    void doHealEffectAnimation();                 // -[PROBattleMonster doHealEffectAnimation]
    void doBlueRecallAnimation();                 // -[PROBattleMonster doBlueRecallAnimation]
    ax::ValueMap& getInstanceData();              // -[PROBattleMonster getInstanceData]
    void overwriteInstanceData(const ax::ValueMap& data0);    // -[PROBattleMonster overwriteInstanceData:]
    ax::ValueMap& getCoreData();                              // -[PROBattleMonster getCoreData]
    ax::ValueVector getActiveSkills();                        // -[PROBattleMonster getActiveSkills]
    std::string getPassiveSkill();                            // -[PROBattleMonster getPassiveSkill]
    void healHPBy(int by0);                                   // -[PROBattleMonster healHPBy:]
    void healStaminaBy(int by0);                              // -[PROBattleMonster healStaminaBy:]
    void reduceHPBy(int by0);                                 // -[PROBattleMonster reduceHPBy:]
    void reduceStaminaBy(int by0);                            // -[PROBattleMonster reduceStaminaBy:]
    void removeStatusEffectNamed(const std::string& named0);  // -[PROBattleMonster removeStatusEffectNamed:]
    void receiveStatusEffectWithDuration(const std::string& effect0,
                                         int duration1);  // -[PROBattleMonster receiveStatusEffect:withDuration:]
    void receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(
        const std::string& effect0,
        int duration1,
        bool multiplayer2);  // -[PROBattleMonster receiveStatusEffect:withDuration:andIgnoreIfMultiplayer:]
    bool hasStatusEffect(const std::string& effect0);  // -[PROBattleMonster hasStatusEffect:]
    bool hasStatusEffectWithMoreDurationThan(const std::string& effect0,
                                             int than1);  // -[PROBattleMonster hasStatusEffect:withMoreDurationThan:]
    bool hasStatusEffectWithLessDurationThan(const std::string& effect0,
                                             int than1);  // -[PROBattleMonster hasStatusEffect:withLessDurationThan:]
    void reduceStatusEffects();                           // -[PROBattleMonster reduceStatusEffects]
    void clearStatusEffects();                            // -[PROBattleMonster clearStatusEffects]
    void participatedAgainstEnemyMicromonWithID(
        int id0);                                   // -[PROBattleMonster participatedAgainstEnemyMicromonWithID:]
    void killSprite(ax::Node* sprite0);             // -[PROBattleMonster killSprite:]
    void mirageAnimation();                         // -[PROBattleMonster mirageAnimation]
    void multiMirageAnimation();                    // -[PROBattleMonster multiMirageAnimation]
    void earthquakeAnimation();                     // -[PROBattleMonster earthquakeAnimation]
    void burnAnimation();                           // -[PROBattleMonster burnAnimation]
    std::string systemName();                       // -[PROBattleMonster systemName]
    void toggleTurnRing(bool ring0);                // -[PROBattleMonster toggleTurnRing:]
    void spawnTurnRing();                           // -[PROBattleMonster spawnTurnRing]
    bool isBack();                                  // -[PROBattleMonster isBack]
    bool isFront();                                 // -[PROBattleMonster isFront]
    void reposition();                              // -[PROBattleMonster reposition]
    std::string getDirection();                     // -[PROBattleMonster getDirection]
    ax::Sprite* sprite() const { return _sprite; }  // PORT: -[PROBattleMonster sprite] (generated)
    std::string& currentAnimation()
    {
        return _currentAnimation;
    }  // PORT: -[PROBattleMonster currentAnimation] (generated)
    const std::string& currentAnimation() const { return _currentAnimation; }
    void setCurrentAnimation(const std::string& v)
    {
        _currentAnimation = v;
    }  // PORT: -[PROBattleMonster setCurrentAnimation:] (generated)
    bool reversibleAnimation() const
    {
        return _reversibleAnimation;
    }  // PORT: -[PROBattleMonster reversibleAnimation] (generated)
    void setReversibleAnimation(bool v)
    {
        _reversibleAnimation = v;
    }  // PORT: -[PROBattleMonster setReversibleAnimation:] (generated)
    bool initialMicromonSelectionScreen() const
    {
        return _initialMicromonSelectionScreen;
    }  // PORT: -[PROBattleMonster initialMicromonSelectionScreen] (generated)
    void setInitialMicromonSelectionScreen(bool v)
    {
        _initialMicromonSelectionScreen = v;
    }  // PORT: -[PROBattleMonster setInitialMicromonSelectionScreen:] (generated)

protected:
    ax::Sprite* spawnGhostSprite();
    ax::Vec2 ringPositionModifier();

    ax::Sprite* _sprite{nullptr};            // 0xe8
    std::string _coreName{};                 // 0xec
    std::string _direction{};                // 0xf0
    ax::ValueMap* _instance_Data = nullptr;  // 0xf4, the party entry this monster stands for (shared)
    ax::ValueMap _core_Data{};               // 0xf8
    std::string _currentAnimation{};         // 0xfc
    bool _reversibleAnimation{};             // 0x100
    bool _initialMicromonSelectionScreen{};  // 0x101
    float _idleInterval{};                   // 0x104
    float _attackInterval{};                 // 0x108
    bool _usingIPad{};                       // 0x10c
    ax::Node* _spriteBase{nullptr};          // 0x110
    bool _diedOnce{};                        // 0x114
    // Backs _instance_Data when the monster is built from a temporary (starter selection screen).
    ax::ValueMap _ownedData{};
};
}  // namespace mm
