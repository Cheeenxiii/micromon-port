#include "game/PROBattleMonster.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleMonster initWithData:andDirection:]  @ 0x000ea6a8
bool PROBattleMonster::initWithDataAndDirection(const ax::ValueMap& data0, const std::string& direction1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster initWithDataForInitialMicromonSelectionScreen:andDirection:]  @ 0x000ea7c8
bool PROBattleMonster::initWithDataForInitialMicromonSelectionScreenAndDirection(const ax::ValueMap& screen0, const std::string& direction1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster loadDataWithInstanceData:]  @ 0x000ea8e8
void PROBattleMonster::loadDataWithInstanceData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster loadCache]  @ 0x000ea9f0
void PROBattleMonster::loadCache()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster unloadCache]  @ 0x000eab80
void PROBattleMonster::unloadCache()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster loadSprite]  @ 0x000eadd4
void PROBattleMonster::loadSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster playAnimationWithName:]  @ 0x000eb124
void PROBattleMonster::playAnimationWithName(const std::string& name0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster playIdleAnimation]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::playIdleAnimation()
{
  this->unschedule("playIdleAnimation");
  this->playAnimationWithName(std::string("Idle"));
  return;
}

// PORT: -[PROBattleMonster playAttackAnimation]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::playAttackAnimation()
{
  this->unschedule("playAttackAnimation");
  this->playAnimationWithName(std::string("Attack"));
  return;
}

// PORT: -[PROBattleMonster playDeathAnimation]  @ 0x000eb8b0
void PROBattleMonster::playDeathAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster spawnShadow]  @ 0x000eb9b0
void PROBattleMonster::spawnShadow()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster stopSpawningShadows]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::stopSpawningShadows()
{
  this->unschedule("spawnShadow");
  return;
}

// PORT: -[PROBattleMonster playReviveAnimation]  @ 0x000ebb98
void PROBattleMonster::playReviveAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster animationForName:]  @ 0x000ebc58
ax::Animate* PROBattleMonster::animationForName(const std::string& name0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster animationFramesForName:]  @ 0x000ebd8c
ax::Vector<ax::SpriteFrame*> PROBattleMonster::animationFramesForName(const std::string& name0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster prepareForReplacement]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::prepareForReplacement()
{
  this->unloadCache();
  return;
}

// PORT: -[PROBattleMonster battlePosition]  @ 0x000ebff8
ax::Vec2 PROBattleMonster::battlePosition()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster spawnAnimationWithDelay:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::spawnAnimationWithDelay(float delay0)
{
  this->spawnAnimationWithDelayAndWholeDelay(delay0, 0.0f);
  return;
}

// PORT: -[PROBattleMonster spawnAnimationWithDelay:andWholeDelay:]  @ 0x000ec1f0
void PROBattleMonster::spawnAnimationWithDelayAndWholeDelay(float delay0, float delay1)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doSpawnAnimation]  @ 0x000ec3e0
void PROBattleMonster::doSpawnAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doRedSpawnAnimation]  @ 0x000ec628
void PROBattleMonster::doRedSpawnAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doSlamHitAnimation]  @ 0x000ec8c8
void PROBattleMonster::doSlamHitAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster recallAnimationWithDelay:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::recallAnimationWithDelay(float delay0)
{
  this->schedule([this](float dt) { (void)dt; doRecallAnimation(); }, delay0, "doRecallAnimation");
  return;
}

// PORT: -[PROBattleMonster doRecallAnimation]  @ 0x000eca90
void PROBattleMonster::doRecallAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doRecallAnimationForEvolution]  @ 0x000ecf54
void PROBattleMonster::doRecallAnimationForEvolution()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doHitEffectAnimation]  @ 0x000ed268
void PROBattleMonster::doHitEffectAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doHealEffectAnimation]  @ 0x000ed570
void PROBattleMonster::doHealEffectAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster doBlueRecallAnimation]  @ 0x000ed86c
void PROBattleMonster::doBlueRecallAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster getInstanceData]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueMap& PROBattleMonster::getInstanceData()
{
  return _instance_Data;
}

// PORT: -[PROBattleMonster overwriteInstanceData:]  @ 0x000edcdc
void PROBattleMonster::overwriteInstanceData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster getCoreData]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueMap& PROBattleMonster::getCoreData()
{
  return _core_Data;
}

// PORT: -[PROBattleMonster getActiveSkills]  @ 0x000edd0c
ax::ValueVector PROBattleMonster::getActiveSkills()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster getPassiveSkill]  @ 0x000edd34
std::string PROBattleMonster::getPassiveSkill()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster healHPBy:]  @ 0x000edd5c
void PROBattleMonster::healHPBy(int by0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster healStaminaBy:]  @ 0x000ede44
void PROBattleMonster::healStaminaBy(int by0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster reduceHPBy:]  @ 0x000edf2c
void PROBattleMonster::reduceHPBy(int by0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster reduceStaminaBy:]  @ 0x000edfdc
void PROBattleMonster::reduceStaminaBy(int by0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster removeStatusEffectNamed:]  @ 0x000ee094
void PROBattleMonster::removeStatusEffectNamed(const std::string& named0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster receiveStatusEffect:withDuration:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleMonster::receiveStatusEffectWithDuration(const std::string& effect0, int duration1)
{
  this->receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(effect0, duration1, 1);
  return;
}

// PORT: -[PROBattleMonster receiveStatusEffect:withDuration:andIgnoreIfMultiplayer:]  @ 0x000ee2c8
void PROBattleMonster::receiveStatusEffectWithDurationAndIgnoreIfMultiplayer(const std::string& effect0, int duration1, bool multiplayer2)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster hasStatusEffect:]  @ 0x000ee834
bool PROBattleMonster::hasStatusEffect(const std::string& effect0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster hasStatusEffect:withMoreDurationThan:]  @ 0x000ee93c
bool PROBattleMonster::hasStatusEffectWithMoreDurationThan(const std::string& effect0, int than1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster hasStatusEffect:withLessDurationThan:]  @ 0x000eea70
bool PROBattleMonster::hasStatusEffectWithLessDurationThan(const std::string& effect0, int than1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster reduceStatusEffects]  @ 0x000eeba4
void PROBattleMonster::reduceStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster clearStatusEffects]  @ 0x000eee9c
void PROBattleMonster::clearStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster participatedAgainstEnemyMicromonWithID:]  @ 0x000eeedc
void PROBattleMonster::participatedAgainstEnemyMicromonWithID(int id0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster killSprite:]  @ 0x000eef8c
void PROBattleMonster::killSprite(ax::Node* sprite0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster mirageAnimation]  @ 0x000eefa0
void PROBattleMonster::mirageAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster multiMirageAnimation]  @ 0x000ef3f4
void PROBattleMonster::multiMirageAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster earthquakeAnimation]  @ 0x000efa70
void PROBattleMonster::earthquakeAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster burnAnimation]  @ 0x000efbb4
void PROBattleMonster::burnAnimation()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster systemName]  @ 0x000efcd8
std::string PROBattleMonster::systemName()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster toggleTurnRing:]  @ 0x000efd00
void PROBattleMonster::toggleTurnRing(bool ring0)
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster spawnTurnRing]  @ 0x000f012c
void PROBattleMonster::spawnTurnRing()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster isBack]  @ 0x000f0470
bool PROBattleMonster::isBack()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleMonster isFront]
// PORT-AUTO: tools/codegen/transpile.py (review)
bool PROBattleMonster::isFront()
{
  auto IVar1 = this->isBack();
  return IVar1 ^ 1;
}

// PORT: -[PROBattleMonster reposition]  @ 0x000f04d4
void PROBattleMonster::reposition()
{
    TODO_PORT();
}

// PORT: -[PROBattleMonster getDirection]
// PORT-AUTO: tools/codegen/transpile.py (review)
std::string PROBattleMonster::getDirection()
{
  auto IVar1 = std::string(_direction);
  return IVar1;
}

}  // namespace mm
