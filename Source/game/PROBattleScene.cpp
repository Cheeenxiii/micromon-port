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

// PORT: -[PROBattleScene updateDebugWindow]  @ 0x000f535c
void PROBattleScene::updateDebugWindow()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene killTimer:]  @ 0x000f53b8
void PROBattleScene::killTimer(ax::Node* timer0)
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

// PORT: -[PROBattleScene animateFrontIsland]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::animateFrontIsland()
{
  this->unschedule("animateFrontIsland");
  return;
}

// PORT: -[PROBattleScene beginCaughtMonsterSequence]  @ 0x001055b0
void PROBattleScene::beginCaughtMonsterSequence()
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

// PORT: -[PROBattleScene getBattleLoot]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueVector PROBattleScene::getBattleLoot()
{
  auto IVar1 = (_enemyAI)->getBattleLoot();
  return IVar1;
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

// PORT: -[PROBattleScene ccTouchesEnded:withEvent:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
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
ax::ValueMap& PROBattleScene::getCapturedMonsterData()
{
  return _capturedMonsterData;
}

// PORT: -[PROBattleScene getTimesUsedGreed]
// PORT-AUTO: tools/codegen/transpile.py (review)
int PROBattleScene::getTimesUsedGreed()
{
  return _timesUsedGreed;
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
PROBattleMenu* PROBattleScene::getBattleMenu()
{
  return _battleMenu;
}

// PORT: -[PROBattleScene getBattleBuffers]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleBuffers* PROBattleScene::getBattleBuffers()
{
  return _buffers;
}

// PORT: -[PROBattleScene respondToBattleTesterButtonTag:]  @ 0x0010a510
void PROBattleScene::respondToBattleTesterButtonTag(int tag0)
{
    TODO_PORT();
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

// PORT: -[PROBattleScene updateChanceToReboot:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void PROBattleScene::updateChanceToReboot(int reboot0)
{
  _currentChanceForReboot = reboot0;
  return;
}

// PORT: -[PROBattleScene getTurnManager]
// PORT-AUTO: tools/codegen/transpile.py (review)
PROBattleTurnManager* PROBattleScene::getTurnManager()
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

// PORT: +[PROBattleScene scene]  @ 0x000f06f0
ax::Scene* PROBattleScene::scene()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
