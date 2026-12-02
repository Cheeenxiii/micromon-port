#include "game/Game.h"

#include "core/Input.h"
#include "game/Event.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"
#include "ui/VirtualJoystick.h"

#include <cmath>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk                      = 1.9f;  // DAT_0008db6c, per axis
[[maybe_unused]] constexpr float kStepVehicle  = 3.5f;  // DAT_0008db70
constexpr float kWalkFactor                    = 51.0f;
constexpr float kRunFactor                     = 80.0f;
[[maybe_unused]] constexpr float kCrackFactor  = 8.0f;
[[maybe_unused]] constexpr float kOverburdened = 9.0f;
// PROVISIONAL feet box until -[Game playerCollidesWithCollision] is translated.
constexpr float kFeetWidth  = 20.0f;
constexpr float kFeetHeight = 12.0f;
}  // namespace

using namespace ax;

// Game methods: Grass (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game loadSpawnPoints]  @ 0x0006ae44
void Game::loadSpawnPoints()
{
    TODO_PORT();
}

// PORT: -[Game getParticleOnGrassThatIsVibrating:]  @ 0x0006bbe0
bool Game::getParticleOnGrassThatIsVibrating(bool vibrating0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game loadLeaves]  @ 0x0006c9c0
void Game::loadLeaves()
{
    TODO_PORT();
}

// PORT: -[Game loadFlorcitas]  @ 0x0006cafc
void Game::loadFlorcitas()
{
    TODO_PORT();
}

// PORT: -[Game loadHypnos]  @ 0x0006cf4c
void Game::loadHypnos()
{
    TODO_PORT();
}

// PORT: -[Game updateHypnos]  @ 0x0006d510
void Game::updateHypnos()
{
    TODO_PORT();
}

// PORT: -[Game randomMobIDFromString:]  @ 0x0006e368
int Game::randomMobIDFromString(const std::string& string0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game monsterInfoFromString:]  @ 0x0006e370
std::string Game::monsterInfoFromString(const std::string& string0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game loadRegions]  @ 0x00073074
void Game::loadRegions()
{
    TODO_PORT();
}

// PORT: -[Game loadEncounterLeaves]  @ 0x00073a0c
void Game::loadEncounterLeaves()
{
    TODO_PORT();
}

// PORT: -[Game loadGrassBlocks]  @ 0x00073d80
void Game::loadGrassBlocks()
{
    TODO_PORT();
}

// PORT: -[Game loadGrassPatches]  @ 0x0007406c
void Game::loadGrassPatches()
{
    TODO_PORT();
}

// PORT: -[Game loadGrassEncounters]  @ 0x00074270
void Game::loadGrassEncounters()
{
    TODO_PORT();
}

// PORT: -[Game assignMonstersToGrasses]  @ 0x0007490c
void Game::assignMonstersToGrasses()
{
    TODO_PORT();
}

// PORT: -[Game assignMonsterToGrass:]  @ 0x000750fc
void Game::assignMonsterToGrass(ax::Object* grass0)
{
    TODO_PORT();
}

// PORT: -[Game loadGrasses]  @ 0x0007570c
void Game::loadGrasses()
{
    TODO_PORT();
}

// PORT: -[Game loadEncounters]  @ 0x000759f4
void Game::loadEncounters()
{
    TODO_PORT();
}

// PORT: -[Game getRegionID]  @ 0x00076d80
int Game::getRegionID()
{
    TODO_PORT(); return {};
}

// PORT: -[Game getCurrentRegionData]  @ 0x00076f08
ax::ValueMap Game::getCurrentRegionData()
{
    TODO_PORT(); return {};
}

// PORT: -[Game getCurrentRegionForGrass:]  @ 0x00077064
ax::Object* Game::getCurrentRegionForGrass(ax::Object* grass0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game chanceForItemsInRegion]  @ 0x000771b8
int Game::chanceForItemsInRegion()
{
    TODO_PORT(); return {};
}

// PORT: -[Game chanceForNothingInRegion]  @ 0x00077204
int Game::chanceForNothingInRegion()
{
    TODO_PORT(); return {};
}

// PORT: -[Game allowGrassBattles]  @ 0x0008ff80
void Game::allowGrassBattles()
{
    TODO_PORT();
}

// PORT: -[Game updateGrassZ]  @ 0x00091868
void Game::updateGrassZ()
{
    TODO_PORT();
}

// PORT: -[Game isPlayerWithinGrassBlock]  @ 0x00091bf8
int Game::isPlayerWithinGrassBlock()
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkPlayerCollisionWithGrass]  @ 0x0009986c
void Game::checkPlayerCollisionWithGrass()
{
    TODO_PORT();
}

// PORT: -[Game triggerGrassBattle]  @ 0x0009be28
void Game::triggerGrassBattle()
{
    TODO_PORT();
}

// PORT: -[Game triggerBattleForGrass:]  @ 0x0009be78
void Game::triggerBattleForGrass(const std::string& grass0)
{
    TODO_PORT();
}

// PORT: -[Game getRandomIncomingMob]  @ 0x0009cfdc
int Game::getRandomIncomingMob()
{
    TODO_PORT(); return {};
}

// PORT: -[Game reportGrassStatus]  @ 0x0009d028
void Game::reportGrassStatus()
{
    TODO_PORT();
}

// PORT: -[Game addTimerForGrass:]  @ 0x0009d2dc
void Game::addTimerForGrass(int grass0)
{
    TODO_PORT();
}

// PORT: -[Game updateTimerForGrasses]  @ 0x0009d42c
void Game::updateTimerForGrasses()
{
    TODO_PORT();
}

// PORT: -[Game recoverOneGrassFromOld:]  @ 0x0009d834
void Game::recoverOneGrassFromOld(int old0)
{
    TODO_PORT();
}

// PORT: -[Game checkForGrassView]  @ 0x000a2150
void Game::checkForGrassView()
{
    TODO_PORT();
}

// PORT: -[Game executeGrassViewChangeWhereVisibleAre:andInvisiblesAre:]  @ 0x000a2538
void Game::executeGrassViewChangeWhereVisibleAreAndInvisiblesAre(ax::Object* are0, ax::Object* are1)
{
    TODO_PORT();
}

// PORT: -[Game killEncounterLeaves:]  @ 0x000a27b4
void Game::killEncounterLeaves(ax::Object* leaves0)
{
    TODO_PORT();
}

// PORT: -[Game spawnEncounterLeaves]  @ 0x000a27f4
void Game::spawnEncounterLeaves()
{
    TODO_PORT();
}

// PORT: -[Game allowSpawnEncounterLeaves]  @ 0x000a291c
void Game::allowSpawnEncounterLeaves()
{
    TODO_PORT();
}

// PORT: -[Game demoBlockMessage]  @ 0x000a57b4
void Game::demoBlockMessage()
{
    TODO_PORT();
}

// PORT: -[Game allowDemoBlockMessage]  @ 0x000a593c
void Game::allowDemoBlockMessage()
{
    TODO_PORT();
}

// PORT: -[Game currentGrassBlock]  @ 0x000a7a60
ax::Object* Game::currentGrassBlock()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game monsterYellBubble]  @ 0x000a874c
void Game::monsterYellBubble()
{
    TODO_PORT();
}

// PORT: -[Game updateMonsterYellBubble]  @ 0x000a898c
void Game::updateMonsterYellBubble()
{
    TODO_PORT();
}

// PORT: -[Game grassHadNothing]  @ 0x000a8ba0
void Game::grassHadNothing()
{
    TODO_PORT();
}

// PORT: -[Game updateGrassRecovery]  @ 0x000a8be8
void Game::updateGrassRecovery()
{
    TODO_PORT();
}

// PORT: -[Game recoverGrassForGrassGroup:]  @ 0x000a8e84
void Game::recoverGrassForGrassGroup(ax::Object* group0)
{
    TODO_PORT();
}

// PORT: -[Game moveAllGrasses]  @ 0x000a90e0
void Game::moveAllGrasses()
{
    TODO_PORT();
}

// PORT: -[Game executeGrassRecoveryQueue]  @ 0x000a94f0
void Game::executeGrassRecoveryQueue()
{
    TODO_PORT();
}

// PORT: -[Game moveGlowingGrass]  @ 0x000a9624
void Game::moveGlowingGrass()
{
    TODO_PORT();
}

// PORT: -[Game vibratingGrassesFromArray:]  @ 0x000a989c
int Game::vibratingGrassesFromArray(const ax::ValueVector& array0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game updateGlowingGrassTimer]  @ 0x000a997c
void Game::updateGlowingGrassTimer()
{
    TODO_PORT();
}

// PORT: -[Game spawnGlowingGrass]  @ 0x000a9a74
void Game::spawnGlowingGrass()
{
    TODO_PORT();
}

// PORT: -[Game grassesMovedLongAgo]  @ 0x000a9cb8
void Game::grassesMovedLongAgo()
{
    TODO_PORT();
}

// PORT: -[Game spawnGrassEffectAt:]  @ 0x000ae194
void Game::spawnGrassEffectAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game validateMapGrasses]  @ 0x000ae388
void Game::validateMapGrasses()
{
    TODO_PORT();
}

// PORT: -[Game validateMapRegions]  @ 0x000ae888
void Game::validateMapRegions()
{
    TODO_PORT();
}

// PORT: -[Game wildMobDataFromGrassRegionData:]  @ 0x000af328
ax::ValueMap Game::wildMobDataFromGrassRegionData(const ax::ValueMap& data0)
{
    TODO_PORT(); return {};
}

}  // namespace mm
