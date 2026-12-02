#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleScene setPassiveLabelTextTo:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::setPassiveLabelTextTo(const std::string& to0)
{
  return;
}

// PORT: -[PROBattleScene init]  @ 0x000f0744
bool PROBattleScene::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[PROBattleScene showGoSprite]  @ 0x000f159c
void PROBattleScene::showGoSprite()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene goSound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::goSound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("PROBattleIntroSound.wav"));
  return;
}

// PORT: -[PROBattleScene noBattleReadyMessageFromEnemy]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::noBattleReadyMessageFromEnemy()
{
  this->unschedule("noBattleReadyMessageFromEnemy");
  if (_multiplayerBattle == '\0') {
    return;
  }
  this->getChildByTag(0x852ae);
  return;
}

// PORT: -[PROBattleScene zoom:]  @ 0x000f1a40
void PROBattleScene::zoom(int zoom0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene reportReadyForBattle]  @ 0x000f1f0c
void PROBattleScene::reportReadyForBattle()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene postIntro]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::postIntro()
{
  this->unschedule("postIntro");
  this->executeTurn();
  return;
}

// PORT: -[PROBattleScene onEnter]  @ 0x000f2018
void PROBattleScene::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[PROBattleScene loadBattleTester]  @ 0x000f21c4
void PROBattleScene::loadBattleTester()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene toggleBattleTester]  @ 0x000f2628
void PROBattleScene::toggleBattleTester()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBattleInformation]  @ 0x000f2734
void PROBattleScene::loadBattleInformation()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBackground]  @ 0x000f288c
void PROBattleScene::loadBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBGM]  @ 0x000f29d4
void PROBattleScene::loadBGM()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBase]  @ 0x000f2a88
void PROBattleScene::loadBase()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadIslands]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::loadIslands()
{
  return;
}

// PORT: -[PROBattleScene loadEnemyAI]  @ 0x000f2bd4
void PROBattleScene::loadEnemyAI()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadFrontPartyIndicator]  @ 0x000f2cc8
void PROBattleScene::loadFrontPartyIndicator()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBattleMenu]  @ 0x000f2fb8
void PROBattleScene::loadBattleMenu()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadTurnManager]  @ 0x000f308c
void PROBattleScene::loadTurnManager()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadStatus]  @ 0x000f32d0
void PROBattleScene::loadStatus()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadDebugWindow]  @ 0x000f3b8c
void PROBattleScene::loadDebugWindow()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadStatScreen]  @ 0x000f3c34
void PROBattleScene::loadStatScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadScoreScreen]  @ 0x000f3d00
void PROBattleScene::loadScoreScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadLootScreen]  @ 0x000f3dac
void PROBattleScene::loadLootScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadStaminaBar]  @ 0x000f3ec0
void PROBattleScene::loadStaminaBar()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadBuffers]  @ 0x000f4210
void PROBattleScene::loadBuffers()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadCommentaryWithText:]  @ 0x000f4308
void PROBattleScene::loadCommentaryWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadPostScreenWithMode:]  @ 0x000f4458
void PROBattleScene::loadPostScreenWithMode(const std::string& mode0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadTutorial]  @ 0x000f48b0
void PROBattleScene::loadTutorial()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadCaptureButton]  @ 0x000f4944
void PROBattleScene::loadCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene loadSpawnEffect]  @ 0x000f4cb0
void PROBattleScene::loadSpawnEffect()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene spawnEffectForDirection:withDelay:]  @ 0x000f4d78
void PROBattleScene::spawnEffectForDirectionWithDelay(const std::string& direction0, float delay1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureButtonPressed]  @ 0x000f4f30
void PROBattleScene::captureButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene cancelChipsSelector]  @ 0x000f5240
void PROBattleScene::cancelChipsSelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateDebugWindow]  @ 0x000f535c
void PROBattleScene::updateDebugWindow()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene killTimer:]  @ 0x000f53b8
void PROBattleScene::killTimer(ax::Object* timer0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene showOnlineTimerForSubject:]  @ 0x000f53f8
void PROBattleScene::showOnlineTimerForSubject(int subject0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene lastTimerFullyAnimated]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::lastTimerFullyAnimated()
{
  this->unschedule("lastTimerFullyAnimated");
  _lastTimerFullyAnimated = 1;
  return;
}

// PORT: -[PROBattleScene enemyTakingTooLong]  @ 0x000f57ec
void PROBattleScene::enemyTakingTooLong()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene onlineTimeOut]  @ 0x000f58b4
void PROBattleScene::onlineTimeOut()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene removeOnlineTimer]  @ 0x000f5964
void PROBattleScene::removeOnlineTimer()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene onlineTimerIsOverForSubject:]  @ 0x000f59a8
void PROBattleScene::onlineTimerIsOverForSubject(int subject0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene performDelayedMonsterSummon]  @ 0x000f5c40
void PROBattleScene::performDelayedMonsterSummon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene summonMonsterWithData:andDirection:]  @ 0x000f5cc8
void PROBattleScene::summonMonsterWithDataAndDirection(const ax::ValueMap& data0, const std::string& direction1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene applyTerrainElementOnMonster:]  @ 0x000f682c
void PROBattleScene::applyTerrainElementOnMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeSkillNamed:from:]  @ 0x000f6a28
void PROBattleScene::executeSkillNamedFrom(ax::Object* named0, ax::Object* from1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeSkillNamed:from:withPrecalculatedData:]  @ 0x000f6c60
void PROBattleScene::executeSkillNamedFromWithPrecalculatedData(ax::Object* named0, ax::Object* from1, const ax::ValueMap& data2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeItemNamed:from:]  @ 0x000f8b80
void PROBattleScene::executeItemNamedFrom(ax::Object* named0, ax::Object* from1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene replaceFrontMonsterWithFrontPartyIndex:]  @ 0x000f8c8c
void PROBattleScene::replaceFrontMonsterWithFrontPartyIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene replaceMonsterAtDirection:withData:]  @ 0x000f8ce8
void PROBattleScene::replaceMonsterAtDirectionWithData(const std::string& direction0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene reviveMonsterWithData:]  @ 0x000f9468
void PROBattleScene::reviveMonsterWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene resumeAfterRevivingMonster]  @ 0x000f9720
void PROBattleScene::resumeAfterRevivingMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkill]  @ 0x000f98f8
void PROBattleScene::interpretSkill()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:]  @ 0x000f9994
void PROBattleScene::interpretSkillFromToCalled(ax::Object* from0, ax::Object* to1, ax::Object* called2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:withPrecalculatedData:]  @ 0x000f99b8
void PROBattleScene::interpretSkillFromToCalledWithPrecalculatedData(ax::Object* from0, ax::Object* to1, ax::Object* called2, const ax::ValueMap& data3)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretItemOnMonsterData:called:]  @ 0x000fe710
void PROBattleScene::interpretItemOnMonsterDataCalled(const ax::ValueMap& data0, ax::Object* called1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToUseItemFrom:called:]  @ 0x000fed70
void PROBattleScene::attemptToUseItemFromCalled(ax::Object* from0, ax::Object* called1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToUseItem]  @ 0x000fede8
void PROBattleScene::attemptToUseItem()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene monsterChosenForItem:]  @ 0x000ff280
void PROBattleScene::monsterChosenForItem(const ax::ValueVector& item0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene confirmedPartyWideItemUse:]  @ 0x000ff5a8
void PROBattleScene::confirmedPartyWideItemUse(ax::Object* use0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:]  @ 0x000ff7f8
void PROBattleScene::interpretStatusEffectsForMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:withPrecalculatedData:]  @ 0x000ff810
void PROBattleScene::interpretStatusEffectsForMonsterWithPrecalculatedData(const ax::ValueVector& monster0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToCaptureMicromonWithChances:andChipNamed:]  @ 0x0010177c
void PROBattleScene::attemptToCaptureMicromonWithChancesAndChipNamed(float chances0, ax::Object* named1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureMonster]  @ 0x00101ae8
void PROBattleScene::captureMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene failToCaptureMonster]  @ 0x00101fc0
void PROBattleScene::failToCaptureMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene sendDamageTo:withValue:]  @ 0x00102250
void PROBattleScene::sendDamageToWithValue(ax::Object* to0, int value1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene shakeInterface]  @ 0x001026e8
void PROBattleScene::shakeInterface()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene spawnTextAt:withString:withColor:andSize:]  @ 0x001028a0
void PROBattleScene::spawnTextAtWithStringWithColorAndSize(const ax::Vec2& at0, const std::string& string1, const ax::Color3B& color2, float size3)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene storeRevivalItemTempDataWithItem:]  @ 0x00102ab8
void PROBattleScene::storeRevivalItemTempDataWithItem(const ax::ValueVector& item0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene grantExperienceFromDeadEnemyMicromonID:andData:]  @ 0x00102c50
void PROBattleScene::grantExperienceFromDeadEnemyMicromonIDAndData(int id0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene animateFrontIsland]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::animateFrontIsland()
{
  this->unschedule("animateFrontIsland");
  return;
}

// PORT: -[PROBattleScene beginBattle]  @ 0x0010360c
void PROBattleScene::beginBattle()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeTurn]  @ 0x00103924
void PROBattleScene::executeTurn()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateBuffers]  @ 0x0010410c
void PROBattleScene::updateBuffers()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkSpeedBuffers]  @ 0x00104250
void PROBattleScene::checkSpeedBuffers()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene forceMicromonChange]  @ 0x00104500
void PROBattleScene::forceMicromonChange()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForBattleEnd]  @ 0x0010460c
void PROBattleScene::checkForBattleEnd()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForEnemyStatusEffects]  @ 0x00105204
void PROBattleScene::checkForEnemyStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkForPlayerStatusEffects]  @ 0x001052f4
void PROBattleScene::checkForPlayerStatusEffects()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene enemyTurn]  @ 0x00105358
void PROBattleScene::enemyTurn()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateStatusBars]  @ 0x00105460
void PROBattleScene::updateStatusBars()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene beginCaughtMonsterSequence]  @ 0x001055b0
void PROBattleScene::beginCaughtMonsterSequence()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene beginEvolutionMonsterSequence]  @ 0x0010569c
void PROBattleScene::beginEvolutionMonsterSequence()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeEvolutionLogic]  @ 0x00105770
void PROBattleScene::executeEvolutionLogic()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene evolutionMonsterDataForMonster:]  @ 0x0010580c
ax::ValueVector PROBattleScene::evolutionMonsterDataForMonster(const ax::ValueVector& monster0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene performEvolutionAnimationFromMonster:toTarget:]  @ 0x001058f0
void PROBattleScene::performEvolutionAnimationFromMonsterToTarget(const ax::ValueVector& monster0, const std::string& target1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene removeFrontMicromon]  @ 0x00105d88
void PROBattleScene::removeFrontMicromon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene allowTouchOnEvolutionScreen]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::allowTouchOnEvolutionScreen()
{
  this->unschedule("allowTouchOnEvolutionScreen");
  _canExitFromEvolutionScreen = 1;
  return;
}

// PORT: -[PROBattleScene getMonsterInstanceDataForDirection:]  @ 0x00105e18
std::string PROBattleScene::getMonsterInstanceDataForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getDamageModifierForSourceElement:againstTargetElement:]  @ 0x00105e8c
float PROBattleScene::getDamageModifierForSourceElementAgainstTargetElement(const std::string& element0, const std::string& element1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getDamageTakenWithAttackerData:skillData:andDefenderData:]  @ 0x00105f50
int PROBattleScene::getDamageTakenWithAttackerDataSkillDataAndDefenderData(const ax::ValueMap& data0, const ax::ValueMap& data1, const ax::ValueMap& data2)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getBasePositionForDirection:]  @ 0x00106f28
ax::Vec2 PROBattleScene::getBasePositionForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene bothMonstersStillAlive]  @ 0x00107208
bool PROBattleScene::bothMonstersStillAlive()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene deadMonster]  @ 0x001072c4
ax::ValueVector PROBattleScene::deadMonster()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene playerHasAliveMicromon]  @ 0x00107384
bool PROBattleScene::playerHasAliveMicromon()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getCaptureChancesUsingChipNamed:andElement:]  @ 0x0010748c
float PROBattleScene::getCaptureChancesUsingChipNamedAndElement(ax::Object* named0, const std::string& element1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene reviveCancelled]  @ 0x001074b8
void PROBattleScene::reviveCancelled()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene itemCancelled]  @ 0x0010756c
void PROBattleScene::itemCancelled()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene isRevivalItem:]  @ 0x00107620
bool PROBattleScene::isRevivalItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene isCaptureItem:]  @ 0x00107750
bool PROBattleScene::isCaptureItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene chipElementForItem:]  @ 0x00107880
ax::ValueVector PROBattleScene::chipElementForItem(const ax::ValueVector& item0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene scoreScreenDone]  @ 0x001079d4
void PROBattleScene::scoreScreenDone()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene statDistributionScreenDone]  @ 0x00107a50
void PROBattleScene::statDistributionScreenDone()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene showInterface]  @ 0x00107abc
void PROBattleScene::showInterface()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene hideInterface]  @ 0x00107c38
void PROBattleScene::hideInterface()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene hideInterfaceForCapture]  @ 0x00107da0
void PROBattleScene::hideInterfaceForCapture()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene allowExitFromCaughtMicromonScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::allowExitFromCaughtMicromonScene()
{
  this->unschedule("allowExitFromCaughtMicromonScene");
  _canExitFromCaughtMicromonScene = 1;
  return;
}

// PORT: -[PROBattleScene allowExitFromLootScene]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::allowExitFromLootScene()
{
  this->unschedule("allowExitFromLootScene");
  _canExitFromLootScreen = 1;
  return;
}

// PORT: -[PROBattleScene attemptToRun]  @ 0x00107f24
void PROBattleScene::attemptToRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene successRun]  @ 0x00108110
void PROBattleScene::successRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene failRun]  @ 0x001084a4
void PROBattleScene::failRun()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene createRunDialogWithText:]  @ 0x0010861c
void PROBattleScene::createRunDialogWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene killSprite:]  @ 0x0010898c
void PROBattleScene::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getBattleLoot]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleScene::getBattleLoot()
{
  auto IVar1 = (_enemyAI)->getBattleLoot();
  return IVar1;
}

// PORT: -[PROBattleScene monsterForDirection:]  @ 0x001089c0
std::string PROBattleScene::monsterForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getLocalPlayerPartyData]  @ 0x00108a24
ax::ValueMap PROBattleScene::getLocalPlayerPartyData()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getPartyMonsterIndex]
// PORT-AUTO: tools/codegen/transpile.py (review)
int PROBattleScene::getPartyMonsterIndex()
{
  return _partyMonsterIndex;
}

// PORT: -[PROBattleScene setPartyMonsterIndex:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::setPartyMonsterIndex(int index0)
{
  _partyMonsterIndex = index0;
  return;
}

// PORT: -[PROBattleScene removeSender:]  @ 0x00108a54
void PROBattleScene::removeSender(ax::Object* sender0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene goToMap]  @ 0x00108a68
void PROBattleScene::goToMap()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene saveBattleData]  @ 0x00108be0
void PROBattleScene::saveBattleData()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getBattleInformation]  @ 0x00108df4
ax::Object* PROBattleScene::getBattleInformation()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[PROBattleScene firstAliveMicromonInPlayerParty]  @ 0x00108e04
ax::ValueVector PROBattleScene::firstAliveMicromonInPlayerParty()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene indexOfFirstAliveMicromonInPlayerParty]  @ 0x00108ee4
int PROBattleScene::indexOfFirstAliveMicromonInPlayerParty()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
  return;
}

// PORT: -[PROBattleScene updateHatchingEggs]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::updateHatchingEggs()
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->updateEggHatchingCounters();
  return;
}

// PORT: -[PROBattleScene getCapturedMonsterData]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueMap PROBattleScene::getCapturedMonsterData()
{
  return _capturedMonsterData;
}

// PORT: -[PROBattleScene backMaxStamina]  @ 0x00109010
int PROBattleScene::backMaxStamina()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene backStamina]  @ 0x00109074
int PROBattleScene::backStamina()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene backHasRetributionBuffer]  @ 0x001090d8
bool PROBattleScene::backHasRetributionBuffer()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getTimesUsedGreed]
// PORT-AUTO: tools/codegen/transpile.py (review)
int PROBattleScene::getTimesUsedGreed()
{
  return _timesUsedGreed;
}

// PORT: -[PROBattleScene rebootDeadMicromon]  @ 0x00109140
void PROBattleScene::rebootDeadMicromon()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene numberOfAliveMicromonInParty]  @ 0x00109448
int PROBattleScene::numberOfAliveMicromonInParty()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene cannotRunFromTrainerBattle]  @ 0x00109544
void PROBattleScene::cannotRunFromTrainerBattle()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene disableAllInteractions]  @ 0x00109e74
void PROBattleScene::disableAllInteractions()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene enableAllInteractions]  @ 0x00109fb8
void PROBattleScene::enableAllInteractions()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getBattleMenu]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleScene::getBattleMenu()
{
  return _battleMenu;
}

// PORT: -[PROBattleScene getBattleBuffers]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleScene::getBattleBuffers()
{
  return _buffers;
}

// PORT: -[PROBattleScene getBasicCaptureChance]  @ 0x0010a154
float PROBattleScene::getBasicCaptureChance()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene disableCaptureButton]  @ 0x0010a224
void PROBattleScene::disableCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene enableCaptureButton]  @ 0x0010a264
void PROBattleScene::enableCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene lootLayerNextButtonPressed]  @ 0x0010a310
void PROBattleScene::lootLayerNextButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene respondToBattleTesterButtonTag:]  @ 0x0010a510
void PROBattleScene::respondToBattleTesterButtonTag(int tag0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene healBackMicromonHPFor:]  @ 0x0010b620
void PROBattleScene::healBackMicromonHPFor(int for0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene healBackMicromonStaminaFor:]  @ 0x0010b67c
void PROBattleScene::healBackMicromonStaminaFor(int for0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureChancesUsingChipOfLevel:]  @ 0x0010b6b8
float PROBattleScene::captureChancesUsingChipOfLevel(int level0)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene memoryUsage]  @ 0x0010b944
unsigned int PROBattleScene::memoryUsage()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene changeStaminaZOrderTo:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::changeStaminaZOrderTo(int to0)
{
  this->reorderChild(_staminaBarBackground, to0 - 1);
  this->reorderChild(_staminaBar, to0);
  this->reorderChild(_staminaLabel, to0);
  return;
}

// PORT: -[PROBattleScene changeStaminaOpacityTo:]  @ 0x0010b9f8
void PROBattleScene::changeStaminaOpacityTo(int to0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene hideStamina]  @ 0x0010ba5c
void PROBattleScene::hideStamina()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene showStamina]  @ 0x0010bab8
void PROBattleScene::showStamina()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene setBuffer:forMonster:withValue:]  @ 0x0010bb14
void PROBattleScene::setBufferForMonsterWithValue(ax::Object* buffer0, const ax::ValueVector& monster1, int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene setBufferFromMultiplayerHost:forMonster:withValue:]  @ 0x0010bd34
void PROBattleScene::setBufferFromMultiplayerHostForMonsterWithValue(ax::Object* host0, const ax::ValueVector& monster1, int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateChanceToReboot:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::updateChanceToReboot(int reboot0)
{
  _currentChanceForReboot = reboot0;
  return;
}

// PORT: -[PROBattleScene getTurnManager]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::Object* PROBattleScene::getTurnManager()
{
  return _turnManager;
}

// PORT: -[PROBattleScene multiplayerLocalPlayerDisconnected]  @ 0x0010be30
void PROBattleScene::multiplayerLocalPlayerDisconnected()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene multiplayerEnemyPlayerDisconnected]  @ 0x0010bee0
void PROBattleScene::multiplayerEnemyPlayerDisconnected()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene zoomToEnemy]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::zoomToEnemy()
{
  this->zoom(2);
  return;
}

// PORT: -[PROBattleScene zoomToLocal]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::zoomToLocal()
{
  this->zoom(1);
  return;
}

// PORT: -[PROBattleScene playTurnSound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::playTurnSound()
{
  this->unschedule("playTurnSound");
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("AchievementSound.wav"));
  return;
}

// PORT: -[PROBattleScene playMissAnimationOnMonster:]  @ 0x0010c028
void PROBattleScene::playMissAnimationOnMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

// PORT: +[PROBattleScene scene]  @ 0x000f06f0
ax::Scene* PROBattleScene::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
