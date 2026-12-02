#include "game/Game.h"

#include "core/Input.h"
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

namespace mm
{
// PORT: -[Game thereWasNoConfirmationBox]  @ 0x000671c8
void Game::thereWasNoConfirmationBox()
{
    TODO_PORT();
}

// PORT: -[Game updateTrainerTimers]  @ 0x00067200
void Game::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[Game generateDebugInfo]  @ 0x00067298
void Game::generateDebugInfo()
{
    TODO_PORT();
}

// PORT: -[Game init]  @ 0x0006729c
bool Game::init()
{
    // TODO_PORT: only map, player, collisions, joystick and camera are ported.
    if (!Layer::init())
        return false;
    auto* gd = GameData::sharedData();
    const auto& props = asMap(at(gd->mapPropertyData(), gd->mapName()));
    std::string file  = at(props, "File").asString();
    if (file.empty())
        file = gd->mapName() + ".tmx";
    _map = mm::create<OMap>([&](OMap* m) { return m->initWithMapFile(file); });
    if (!_map)
        return false;
    _mapName = gd->mapName();
    addChild(_map, 0);
    createCollisions();
    loadRectCollisions();

    // Player: iPhone branch of -[Game init]: tile positions are 1-based with Y
    // from the bottom; position = (X*32 - 16, Y*32 - 16 + 5), then the extra offset.
    _player = mm::create<Player>();
    if (_player && _player->sprite())
        _player->sprite()->changeDirection(gd->playerDirection());
    _map->map()->addChild(_player, _map->playerZ());
    const Size ts = OMap::tileSizeInPoints(_map->map());
    const Vec2 tp = gd->playerPosition();
    _player->setPosition(Vec2(tp.x * ts.width - ts.width * 0.5f, tp.y * ts.height - ts.height * 0.5f + 5.0f) +
                         gd->extraPostion());

    // Joystick (replaces SneakyJoystick; see -[Game createJoystick]).
    const Size vis = Director::getInstance()->getVisibleSize();
    auto* stick    = VirtualJoystick::create();
    stick->setActiveArea(Rect(0, 0, vis.width * 0.6f, vis.height));
    addChild(stick, 10);
    Input::shared().attachKeyboard(this);
    auto* keys         = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_F3)
            toggleDebugOverlay();
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);
    if (const char* d = std::getenv("MICROMON_DEBUG"); d && *d == '1')
        toggleDebugOverlay();

    _movementAllowed = true;
    // The original schedules checkJoystick: every 0.01 s; once per frame is equivalent.
    schedule([this](float dt) { checkJoystick(dt); updateCamera(); }, "checkJoystick");
    updateCamera();
    return true;
}

// PORT: -[Game showNowSavingForAutoSave]  @ 0x0006a774
void Game::showNowSavingForAutoSave()
{
    TODO_PORT();
}

// PORT: -[Game checkForQueuedSupportData]  @ 0x0006a7c8
void Game::checkForQueuedSupportData()
{
    TODO_PORT();
}

// PORT: -[Game loadSpawnPoints]  @ 0x0006ae44
void Game::loadSpawnPoints()
{
    TODO_PORT();
}

// PORT: -[Game startCheckingForPlayerStuck]  @ 0x0006b088
void Game::startCheckingForPlayerStuck()
{
    TODO_PORT();
}

// PORT: -[Game checkForPlayerStuck]  @ 0x0006b0dc
void Game::checkForPlayerStuck()
{
    TODO_PORT();
}

// PORT: -[Game isPlayerStuck]  @ 0x0006b36c
bool Game::isPlayerStuck()
{
    TODO_PORT(); return {};
}

// PORT: -[Game isPointWalkable:]  @ 0x0006b5a0
bool Game::isPointWalkable(const ax::Vec2& walkable0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game gah]  @ 0x0006b758
void Game::gah()
{
    TODO_PORT();
}

// PORT: -[Game loadCanisterSystem]  @ 0x0006b774
void Game::loadCanisterSystem()
{
    TODO_PORT();
}

// PORT: -[Game spawnSmokeAt:]  @ 0x0006b7f8
void Game::spawnSmokeAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game popupWithText:]  @ 0x0006b998
void Game::popupWithText(const std::string& text0)
{
    TODO_PORT();
}

// PORT: -[Game noMorePopups]  @ 0x0006b9d8
void Game::noMorePopups()
{
    TODO_PORT();
}

// PORT: -[Game disableButtonTouches]  @ 0x0006b9e8
void Game::disableButtonTouches()
{
    TODO_PORT();
}

// PORT: -[Game enableButtonTouches]  @ 0x0006bad4
void Game::enableButtonTouches()
{
    TODO_PORT();
}

// PORT: -[Game popupManagerActive]  @ 0x0006bbc0
bool Game::popupManagerActive()
{
    TODO_PORT(); return {};
}

// PORT: -[Game getParticleOnGrassThatIsVibrating:]  @ 0x0006bbe0
bool Game::getParticleOnGrassThatIsVibrating(bool vibrating0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game loadPopupManager]  @ 0x0006c2d0
void Game::loadPopupManager()
{
    TODO_PORT();
}

// PORT: -[Game spawnGreenParticlesAt:]  @ 0x0006c368
void Game::spawnGreenParticlesAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game spawnTopGreenParticlesAt:]  @ 0x0006c698
void Game::spawnTopGreenParticlesAt(const ax::Vec2& at0)
{
    TODO_PORT();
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

// PORT: -[Game enableActionButton]  @ 0x0006d6fc
void Game::enableActionButton()
{
    TODO_PORT();
}

// PORT: -[Game disableActionButton]  @ 0x0006d744
void Game::disableActionButton()
{
    TODO_PORT();
}

// PORT: -[Game checkSafariTimerFinished]  @ 0x0006d78c
void Game::checkSafariTimerFinished()
{
    TODO_PORT();
}

// PORT: -[Game loadVehicleMenu]  @ 0x0006d948
void Game::loadVehicleMenu()
{
    TODO_PORT();
}

// PORT: -[Game vehicleButtonPressed]  @ 0x0006db4c
void Game::vehicleButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Game report_memory]  @ 0x0006e164
void Game::report_memory()
{
    TODO_PORT();
}

// PORT: -[Game checkOrientation]  @ 0x0006e1d0
void Game::checkOrientation()
{
    TODO_PORT();
}

// PORT: -[Game loadNotifications]  @ 0x0006e25c
void Game::loadNotifications()
{
    TODO_PORT();
}

// PORT: -[Game updateHatchingEggs]  @ 0x0006e2f4
void Game::updateHatchingEggs()
{
    TODO_PORT();
}

// PORT: -[Game closeQuestView]  @ 0x0006e328
void Game::closeQuestView()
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

// PORT: -[Game loadStairs]  @ 0x0006e4dc
void Game::loadStairs()
{
    TODO_PORT();
}

// PORT: -[Game showShoppingArrowAt:]  @ 0x0006e804
void Game::showShoppingArrowAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game killShoppingArrow]  @ 0x0006e9c0
void Game::killShoppingArrow()
{
    TODO_PORT();
}

// PORT: -[Game currentStair]  @ 0x0006e9d8
ax::Object* Game::currentStair()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game e]  @ 0x0006eb30
void Game::e()
{
    TODO_PORT();
}

// PORT: -[Game checkForInventoryCapacity]  @ 0x0006edf0
void Game::checkForInventoryCapacity()
{
    TODO_PORT();
}

// PORT: -[Game requestReview]  @ 0x0006edf4
void Game::requestReview()
{
    TODO_PORT();
}

// PORT: -[Game onEnter]  @ 0x0006ef2c
void Game::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[Game interpretAutomaticEvents]  @ 0x000710ec
void Game::interpretAutomaticEvents()
{
    TODO_PORT();
}

// PORT: -[Game loadWaterGlows]  @ 0x00071230
void Game::loadWaterGlows()
{
    TODO_PORT();
}

// PORT: -[Game onExit]  @ 0x00071624
void Game::onExit()
{
    TODO_PORT();
    ax::Layer::onExit();
}

// PORT: -[Game playRunningSound]  @ 0x000716fc
void Game::playRunningSound()
{
    TODO_PORT();
}

// PORT: -[Game loadDexAndBackpackButtons]  @ 0x00071bc4
void Game::loadDexAndBackpackButtons()
{
    TODO_PORT();
}

// PORT: -[Game enterMicroDex]  @ 0x00071ec8
void Game::enterMicroDex()
{
    TODO_PORT();
}

// PORT: -[Game openInventory]  @ 0x000721f0
void Game::openInventory()
{
    TODO_PORT();
}

// PORT: -[Game enterBackpack]  @ 0x00072368
void Game::enterBackpack()
{
    TODO_PORT();
}

// PORT: -[Game checkAutoBGM]  @ 0x00072550
void Game::checkAutoBGM()
{
    TODO_PORT();
}

// PORT: -[Game checkForCPAd]  @ 0x000727fc
void Game::checkForCPAd()
{
    TODO_PORT();
}

// PORT: -[Game loadRectCollisions]
void Game::loadRectCollisions()
{
    // RECTCOLLISIONS are loaded together with the rest in Collisions::build().
}

// PORT: -[Game loadRegions]  @ 0x00073074
void Game::loadRegions()
{
    TODO_PORT();
}

// PORT: -[Game reportMemoryUsage]  @ 0x00073584
void Game::reportMemoryUsage()
{
    TODO_PORT();
}

// PORT: -[Game loadEntradas]  @ 0x000735a0
void Game::loadEntradas()
{
    TODO_PORT();
}

// PORT: -[Game loadBackpackBar]  @ 0x00073a08
void Game::loadBackpackBar()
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

// PORT: -[Game toBattle]  @ 0x00077250
void Game::toBattle()
{
    TODO_PORT();
}

// PORT: -[Game hideMeta]  @ 0x00077254
void Game::hideMeta()
{
    TODO_PORT();
}

// PORT: -[Game createCollisions]  @ 0x000772dc
void Game::createCollisions()
{
    // Tile collisions, box tracks and transfers (see world/Collisions.cpp for the table).
    _collisions.build(_map->map());
}

// PORT: -[Game dayTransition:]  @ 0x00077f28
void Game::dayTransition(ax::Object* transition0)
{
    TODO_PORT();
}

// PORT: -[Game recoverFromDayTransition]  @ 0x000780e4
void Game::recoverFromDayTransition()
{
    TODO_PORT();
}

// PORT: -[Game executeDayChange]  @ 0x000780f8
void Game::executeDayChange()
{
    TODO_PORT();
}

// PORT: -[Game createActionButton]  @ 0x000780fc
void Game::createActionButton()
{
    TODO_PORT();
}

// PORT: -[Game buttonPressed:]  @ 0x000782c8
void Game::buttonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[Game actionButtonPressed]  @ 0x00078d88
void Game::actionButtonPressed()
{
    TODO_PORT();
}

// PORT: -[Game interpretCondition:]  @ 0x000793bc
bool Game::interpretCondition(const std::string& condition0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game executeQuestSignalChange:]  @ 0x00079c1c
void Game::executeQuestSignalChange(ax::Object* change0)
{
    TODO_PORT();
}

// PORT: -[Game interpretEvent:]  @ 0x00079ddc
void Game::interpretEvent(const ax::ValueVector& event0)
{
    TODO_PORT();
}

// PORT: -[Game activatePuzzleMode]  @ 0x00089860
void Game::activatePuzzleMode()
{
    TODO_PORT();
}

// PORT: -[Game cancelPuzzleMode]  @ 0x00089b98
void Game::cancelPuzzleMode()
{
    TODO_PORT();
}

// PORT: -[Game completePuzzle]  @ 0x00089d60
void Game::completePuzzle()
{
    TODO_PORT();
}

// PORT: -[Game questProgressNotificationFrom:to:andQuest:]  @ 0x00089f18
void Game::questProgressNotificationFromToAndQuest(int from0, int to1, int quest2)
{
    TODO_PORT();
}

// PORT: -[Game questsMenuGone]  @ 0x0008a20c
void Game::questsMenuGone()
{
    TODO_PORT();
}

// PORT: -[Game goToMenu]  @ 0x0008a220
void Game::goToMenu()
{
    TODO_PORT();
}

// PORT: -[Game removeFromParent:]  @ 0x0008a294
void Game::removeFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[Game goToQuests]  @ 0x0008a2a8
void Game::goToQuests()
{
    TODO_PORT();
}

// PORT: -[Game saveMapData]  @ 0x0008a4b4
void Game::saveMapData()
{
    TODO_PORT();
}

// PORT: -[Game createMenuButton]  @ 0x0008a5ac
void Game::createMenuButton()
{
    TODO_PORT();
}

// PORT: -[Game createQuestButton]  @ 0x0008a6cc
void Game::createQuestButton()
{
    TODO_PORT();
}

// PORT: -[Game createParticles]  @ 0x0008a808
void Game::createParticles()
{
    TODO_PORT();
}

// PORT: -[Game updateParticles]  @ 0x0008b118
void Game::updateParticles()
{
    TODO_PORT();
}

// PORT: -[Game registerWithTouchDispatcher]  @ 0x0008b490
void Game::registerWithTouchDispatcher()
{
    TODO_PORT();
}

// PORT: -[Game setViewpointCenter:]  @ 0x0008b4cc
void Game::setViewpointCenter(const ax::Vec2& center0)
{
    TODO_PORT();
}

// PORT: -[Game perfectCamera]  @ 0x0008b4dc
void Game::perfectCamera()
{
    TODO_PORT();
}

// PORT: -[Game allowMovement]  @ 0x0008be5c
void Game::allowMovement()
{
    TODO_PORT();
}

// PORT: -[Game badgeExplosionSound]  @ 0x0008be94
void Game::badgeExplosionSound()
{
    TODO_PORT();
}

// PORT: -[Game perfectCameraForIpad]  @ 0x0008c0ac
void Game::perfectCameraForIpad()
{
    TODO_PORT();
}

// PORT: -[Game checkJoystick:]  @ 0x0008c948
void Game::checkJoystick(float joystick0)
{
    // TODO_PORT: movement only. Events, grass encounters, stamina, vehicles,
    // floor cracks and the corner "push" logic are not ported yet.
    const float dt = joystick0;
    auto& in       = Input::shared();
    if (!_movementAllowed || !_player || !_player->sprite())
        return;
    if (!in.joystickActive())
    {
        _player->sprite()->playAnimationAndForced("Idle", false);
        _usingJoystick = false;
        return;
    }
    _usingJoystick = true;
    // Degrees -> facing and per-axis step, as the original's table.
    const float step = kStepWalk;
    float sx = 0, sy = 0;
    std::string facing;
    switch (in.joystickDegrees())
    {
    case 0: facing = "Right"; sx = step; break;
    case 90: facing = "Up"; sy = step; break;
    case 180: facing = "Left"; sx = -step; break;
    case 270: facing = "Down"; sy = -step; break;
    case 45: facing = "Right"; sx = step; sy = step; break;
    case 135: facing = "Left"; sx = -step; sy = step; break;
    case 225: facing = "Left"; sx = -step; sy = -step; break;
    case 315: facing = "Right"; sx = step; sy = -step; break;
    default: return;
    }
    _player->changeDirection(facing);
    const bool running = in.runHeld();  // TODO_PORT: requires the HaveRunningShoes switch
    const float factor = running ? kRunFactor : kWalkFactor;
    _player->sprite()->playAnimationAndForced(running ? "Run" : "Walk", false);

    // PROVISIONAL collision response: each axis separately (slide along walls).
    Vec2 pos = _player->getPosition();
    Vec2 tryX(pos.x + sx * factor * dt, pos.y);
    if (sx != 0 && !_collisions.blocks(playerCollisionRect(tryX)))
        pos = tryX;
    Vec2 tryY(pos.x, pos.y + sy * factor * dt);
    if (sy != 0 && !_collisions.blocks(playerCollisionRect(tryY)))
        pos = tryY;
    _player->setPosition(pos);
    if (_debugOverlay)
        drawDebugOverlay();
}

ax::Rect Game::playerCollisionRect(const Vec2& pos) const
{
    // Visible character ~53x60 pt drawn ~2.5 pt below the node centre: feet ~32 pt below.
    return Rect(pos.x - kFeetWidth * 0.5f, pos.y - 32.0f, kFeetWidth, kFeetHeight);
}

void Game::toggleDebugOverlay()
{
    if (_debugOverlay)
    {
        _debugOverlay->removeFromParent();
        _debugOverlay = nullptr;
        return;
    }
    _debugOverlay = DrawNode::create();
    _map->map()->addChild(_debugOverlay, 1000);
    drawDebugOverlay();
}

void Game::drawDebugOverlay()
{
    _debugOverlay->clear();
    auto box = [&](const Rect& r, const Color4F& c) {
        _debugOverlay->drawRect(r.origin, Vec2(r.getMaxX(), r.getMaxY()), c);
    };
    for (const auto& r : _collisions.tileRects())
        box(r, Color4F::RED);
    for (const auto& r : _collisions.rectCollisions())
        box(r, Color4F::ORANGE);
    for (const auto& r : _collisions.boxTrackRects())
        box(r, Color4F::MAGENTA);
    for (const auto& t : _collisions.transfers())
        box(t.rect, Color4F::BLUE);
    if (_player)
        box(playerCollisionRect(_player->getPosition()), Color4F::GREEN);
}

// PORT: -[Game killNode:]  @ 0x0008fb98
void Game::killNode(ax::Object* node0)
{
    TODO_PORT();
}

// PORT: -[Game movePet:andDirection:andTime:]  @ 0x0008fbb4
void Game::movePetAndDirectionAndTime(ax::Object* pet0, const ax::Vec2& direction1, float time2)
{
    TODO_PORT();
}

// PORT: -[Game allowGrassBattles]  @ 0x0008ff80
void Game::allowGrassBattles()
{
    TODO_PORT();
}

// PORT: -[Game createEventIcon:at:]  @ 0x0008ffb8
void Game::createEventIconAt(ax::Object* icon0, const ax::Vec2& at1)
{
    TODO_PORT();
}

// PORT: -[Game playerCollidesWithCollision]  @ 0x00090010
bool Game::playerCollidesWithCollision()
{
    TODO_PORT(); return {};
}

// PORT: -[Game interpretPushWithDirection:matrixPoint:]  @ 0x00090560
void Game::interpretPushWithDirectionMatrixPoint(const std::string& direction0, int point1)
{
    TODO_PORT();
}

// PORT: -[Game getBodyRectForDirection:]  @ 0x00091594
ax::Rect Game::getBodyRectForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game rectCollidesWithCollision:]  @ 0x00091864
bool Game::rectCollidesWithCollision(const ax::Rect& collision0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game updateGrassZ]  @ 0x00091868
void Game::updateGrassZ()
{
    TODO_PORT();
}

// PORT: -[Game playerViewRect]  @ 0x00091a68
ax::Rect Game::playerViewRect()
{
    TODO_PORT(); return {};
}

// PORT: -[Game isPlayerWithinGrassBlock]  @ 0x00091bf8
int Game::isPlayerWithinGrassBlock()
{
    TODO_PORT(); return {};
}

// PORT: -[Game updateAgujaZ]  @ 0x00091db0
void Game::updateAgujaZ()
{
    TODO_PORT();
}

// PORT: -[Game transferToMap:withPosition:andDirection:]  @ 0x00091f78
void Game::transferToMapWithPositionAndDirection(const std::string& map0, const ax::Vec2& position1, const std::string& direction2)
{
    TODO_PORT();
}

// PORT: -[Game sendPlayerBack:]  @ 0x00092534
void Game::sendPlayerBack(const ax::Vec2& back0)
{
    TODO_PORT();
}

// PORT: -[Game eventCollidesWith:]  @ 0x00092688
ax::Object* Game::eventCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game signCollidesWith:]  @ 0x000927f4
ax::Object* Game::signCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game eventOverlapsWith:]  @ 0x00092928
ax::Object* Game::eventOverlapsWith(const ax::Rect& with0)
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game getFrontOfPlayer]  @ 0x00092a94
ax::Rect Game::getFrontOfPlayer()
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkOutsideBounds:]  @ 0x00092ac4
bool Game::checkOutsideBounds(const ax::Vec2& bounds0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game createEvents]  @ 0x00092c9c
void Game::createEvents()
{
    TODO_PORT();
}

// PORT: -[Game canCreateEventWithData:]  @ 0x00093080
bool Game::canCreateEventWithData(const ax::ValueMap& data0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game createMapSprites]  @ 0x00093448
void Game::createMapSprites()
{
    TODO_PORT();
}

// PORT: -[Game createIcons]  @ 0x00096cc8
void Game::createIcons()
{
    TODO_PORT();
}

// PORT: -[Game checkForCostas]  @ 0x00097118
void Game::checkForCostas()
{
    TODO_PORT();
}

// PORT: -[Game fixOla:]  @ 0x00097120
void Game::fixOla(ax::Object* ola0)
{
    TODO_PORT();
}

// PORT: -[Game interpretEvents]  @ 0x000972d0
void Game::interpretEvents()
{
    TODO_PORT();
}

// PORT: -[Game interpretAction:fromEvent:]  @ 0x000975dc
void Game::interpretActionFromEvent(ax::Object* action0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game interpretDirection:]  @ 0x00097768
int Game::interpretDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game updateCamera]  @ 0x000977ec
void Game::updateCamera()
{
    // TODO_PORT: provisional camera (centre on the player, clamped to the map).
    if (!_player || !_map)
        return;
    const Size vis   = Director::getInstance()->getVisibleSize();
    const Vec2 org   = Director::getInstance()->getVisibleOrigin();
    const Size mapSz = _map->sizeInPoints();
    Vec2 p           = _player->getPosition();
    float x          = vis.width * 0.5f - p.x;
    float y          = vis.height * 0.5f - p.y;
    x = mapSz.width <= vis.width ? (vis.width - mapSz.width) * 0.5f : std::clamp(x, vis.width - mapSz.width, 0.0f);
    y = mapSz.height <= vis.height ? (vis.height - mapSz.height) * 0.5f
                                    : std::clamp(y, vis.height - mapSz.height, 0.0f);
    _map->setPosition(org + Vec2(std::round(x), std::round(y)));
}

// PORT: -[Game tileCoordForPosition:]  @ 0x00097944
ax::Vec2 Game::tileCoordForPosition(const ax::Vec2& position0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game killSprite:]  @ 0x00097aac
void Game::killSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[Game spawnJoystickSplash:]  @ 0x00097ac0
void Game::spawnJoystickSplash(const ax::Vec2& splash0)
{
    TODO_PORT();
}

// PORT: -[Game joystick]  @ 0x00097ac4
void Game::joystick()
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesBegan:withEvent:]  @ 0x00097cb0
void Game::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesMoved:withEvent:]  @ 0x0009819c
void Game::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game ccTouchesEnded:withEvent:]  @ 0x000988c8
void Game::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[Game checkForFloorSwitchesWithEvent:]  @ 0x00098cd0
void Game::checkForFloorSwitchesWithEvent(const ax::ValueVector& event0)
{
    TODO_PORT();
}

// PORT: -[Game checkForBoxPuzzleCompletion]  @ 0x00098f38
void Game::checkForBoxPuzzleCompletion()
{
    TODO_PORT();
}

// PORT: -[Game boxTrackCollidesWith:]  @ 0x000991f4
bool Game::boxTrackCollidesWith(const ax::Rect& with0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game enterMapBlackTransition]  @ 0x00099318
void Game::enterMapBlackTransition()
{
    TODO_PORT();
}

// PORT: -[Game exitMapBlackTransition]  @ 0x00099470
void Game::exitMapBlackTransition()
{
    TODO_PORT();
}

// PORT: -[Game executeMapTransition]  @ 0x000996f8
void Game::executeMapTransition()
{
    TODO_PORT();
}

// PORT: -[Game checkPlayerCollisionWithGrass]  @ 0x0009986c
void Game::checkPlayerCollisionWithGrass()
{
    TODO_PORT();
}

// PORT: -[Game spawnCanisterParticleForIndex:]  @ 0x0009b5f0
void Game::spawnCanisterParticleForIndex(int index0)
{
    TODO_PORT();
}

// PORT: -[Game killParticleSprite]  @ 0x0009ba74
void Game::killParticleSprite()
{
    TODO_PORT();
}

// PORT: -[Game transitionToBattle]  @ 0x0009baa8
void Game::transitionToBattle()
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

// PORT: -[Game triggerRareBattle]  @ 0x0009c604
void Game::triggerRareBattle()
{
    TODO_PORT();
}

// PORT: -[Game battleLoading]  @ 0x0009ce64
void Game::battleLoading()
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

// PORT: -[Game checkForFootprints]  @ 0x0009db0c
void Game::checkForFootprints()
{
    TODO_PORT();
}

// PORT: -[Game spawnFootprintAt:withDirection:]  @ 0x0009df9c
void Game::spawnFootprintAtWithDirection(const ax::Vec2& at0, const std::string& direction1)
{
    TODO_PORT();
}

// PORT: -[Game removeSpriteFromParent:]  @ 0x0009e31c
void Game::removeSpriteFromParent(ax::Object* parent0)
{
    TODO_PORT();
}

// PORT: -[Game insideFootprintAera:]  @ 0x0009e330
bool Game::insideFootprintAera(const ax::Vec2& aera0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkForSkyLighting]  @ 0x0009e46c
void Game::checkForSkyLighting()
{
    TODO_PORT();
}

// PORT: -[Game checkForFoam]  @ 0x0009e678
void Game::checkForFoam()
{
    TODO_PORT();
}

// PORT: -[Game updateFoam]  @ 0x0009ee00
void Game::updateFoam()
{
    TODO_PORT();
}

// PORT: -[Game isPointInsideScreen:]  @ 0x0009ef18
bool Game::isPointInsideScreen(const ax::Vec2& screen0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkForClouds]  @ 0x0009f128
void Game::checkForClouds()
{
    TODO_PORT();
}

// PORT: -[Game updateCloudsFromPlayerPosition]  @ 0x0009f330
void Game::updateCloudsFromPlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game checkForCustoms]  @ 0x0009f39c
void Game::checkForCustoms()
{
    TODO_PORT();
}

// PORT: -[Game updateSkyParticles]  @ 0x0009f3e4
void Game::updateSkyParticles()
{
    TODO_PORT();
}

// PORT: -[Game spawnAeraCloudAt:]  @ 0x0009f48c
void Game::spawnAeraCloudAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game updateAeraClouds]  @ 0x0009f490
void Game::updateAeraClouds()
{
    TODO_PORT();
}

// PORT: -[Game killAeraCloud:]  @ 0x0009f738
void Game::killAeraCloud(ax::Object* cloud0)
{
    TODO_PORT();
}

// PORT: -[Game checkForWind]  @ 0x0009f7c8
void Game::checkForWind()
{
    TODO_PORT();
}

// PORT: -[Game relocateWind:]  @ 0x0009fba0
void Game::relocateWind(ax::Object* wind0)
{
    TODO_PORT();
}

// PORT: -[Game updateTilesFromPlayerPosition]  @ 0x0009fc24
void Game::updateTilesFromPlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game leavingMap]  @ 0x0009fc90
void Game::leavingMap()
{
    TODO_PORT();
}

// PORT: -[Game checkForAgujas]  @ 0x0009fcd8
void Game::checkForAgujas()
{
    TODO_PORT();
}

// PORT: -[Game updateAgujaLowering]  @ 0x000a01d8
void Game::updateAgujaLowering()
{
    TODO_PORT();
}

// PORT: -[Game checkForIcebergs]  @ 0x000a0420
void Game::checkForIcebergs()
{
    TODO_PORT();
}

// PORT: -[Game checkForSeagulls]  @ 0x000a0918
void Game::checkForSeagulls()
{
    TODO_PORT();
}

// PORT: -[Game spawnSeagull]  @ 0x000a0b18
void Game::spawnSeagull()
{
    TODO_PORT();
}

// PORT: -[Game checkForLavaGlow]  @ 0x000a0fa0
void Game::checkForLavaGlow()
{
    TODO_PORT();
}

// PORT: -[Game checkForMagmaSparks]  @ 0x000a151c
void Game::checkForMagmaSparks()
{
    TODO_PORT();
}

// PORT: -[Game spawnMagmaSparkAtRandom:]  @ 0x000a16c0
void Game::spawnMagmaSparkAtRandom(bool random0)
{
    TODO_PORT();
}

// PORT: -[Game killMagmaSpark:]  @ 0x000a1ad0
void Game::killMagmaSpark(ax::Object* spark0)
{
    TODO_PORT();
}

// PORT: -[Game killSeagull:]  @ 0x000a1b20
void Game::killSeagull(ax::Object* seagull0)
{
    TODO_PORT();
}

// PORT: -[Game checkLavaBubbles]  @ 0x000a1b58
void Game::checkLavaBubbles()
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

// PORT: -[Game checkForPlayerBehindHUD]  @ 0x000a2930
void Game::checkForPlayerBehindHUD()
{
    TODO_PORT();
}

// PORT: -[Game checkForSkyEmitter]  @ 0x000a2e50
void Game::checkForSkyEmitter()
{
    TODO_PORT();
}

// PORT: -[Game loadTeleportButton]  @ 0x000a2f0c
void Game::loadTeleportButton()
{
    TODO_PORT();
}

// PORT: -[Game teleportInterface]  @ 0x000a3030
void Game::teleportInterface()
{
    TODO_PORT();
}

// PORT: -[Game loadStaminaBar]  @ 0x000a3900
void Game::loadStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game followStaminaBar]  @ 0x000a3984
void Game::followStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game displayStaminaBar]  @ 0x000a3ab0
void Game::displayStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game hideStaminaBar]  @ 0x000a3ba0
void Game::hideStaminaBar()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromWeakStamina]  @ 0x000a3bc0
void Game::recoverFromWeakStamina()
{
    TODO_PORT();
}

// PORT: -[Game recoverStamina]  @ 0x000a3c70
void Game::recoverStamina()
{
    TODO_PORT();
}

// PORT: -[Game checkForEventZPosition]  @ 0x000a3e1c
void Game::checkForEventZPosition()
{
    TODO_PORT();
}

// PORT: -[Game changeActionButtonState:]  @ 0x000a40d8
void Game::changeActionButtonState(ax::Object* state0)
{
    TODO_PORT();
}

// PORT: -[Game confirmationBoxReported]  @ 0x000a4498
void Game::confirmationBoxReported()
{
    TODO_PORT();
}

// PORT: -[Game checkForPressedActionButton]  @ 0x000a45d4
void Game::checkForPressedActionButton()
{
    TODO_PORT();
}

// PORT: -[Game loadWalkSmokeEmitter]  @ 0x000a465c
void Game::loadWalkSmokeEmitter()
{
    TODO_PORT();
}

// PORT: -[Game allowWalkSmoke]  @ 0x000a4728
void Game::allowWalkSmoke()
{
    TODO_PORT();
}

// PORT: -[Game spawnWalkSmoke]  @ 0x000a4758
void Game::spawnWalkSmoke()
{
    TODO_PORT();
}

// PORT: -[Game killSmokeSprite:]  @ 0x000a4c38
void Game::killSmokeSprite(ax::Object* sprite0)
{
    TODO_PORT();
}

// PORT: -[Game loadKeyItems]  @ 0x000a4c58
void Game::loadKeyItems()
{
    TODO_PORT();
}

// PORT: -[Game getMapSize]  @ 0x000a4d6c
ax::Size Game::getMapSize()
{
    TODO_PORT(); return {};
}

// PORT: -[Game closeMessageBox]  @ 0x000a4e08
void Game::closeMessageBox()
{
    TODO_PORT();
}

// PORT: -[Game displayBubbleOfType:]  @ 0x000a50c4
void Game::displayBubbleOfType(const std::string& type0)
{
    TODO_PORT();
}

// PORT: -[Game savePlayerPosition]  @ 0x000a541c
void Game::savePlayerPosition()
{
    TODO_PORT();
}

// PORT: -[Game removeBubble]  @ 0x000a5488
void Game::removeBubble()
{
    TODO_PORT();
}

// PORT: -[Game enterBattle]  @ 0x000a5500
void Game::enterBattle()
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

// PORT: -[Game goToShopMessage]  @ 0x000a597c
void Game::goToShopMessage()
{
    TODO_PORT();
}

// PORT: -[Game allowGoToShopMessage]  @ 0x000a5ab8
void Game::allowGoToShopMessage()
{
    TODO_PORT();
}

// PORT: -[Game cleanCache]  @ 0x000a5af8
void Game::cleanCache()
{
    TODO_PORT();
}

// PORT: -[Game createBalanceObjects]  @ 0x000a5afc
void Game::createBalanceObjects()
{
    TODO_PORT();
}

// PORT: -[Game beginBalanceSequence]  @ 0x000a5b00
void Game::beginBalanceSequence()
{
    TODO_PORT();
}

// PORT: -[Game closestBalanceStartPoint]  @ 0x000a5b04
ax::Object* Game::closestBalanceStartPoint()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game closestBalanceEndPoint]  @ 0x000a5b08
ax::Object* Game::closestBalanceEndPoint()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game balanceAxis]  @ 0x000a5b0c
ax::Object* Game::balanceAxis()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game updateBalanceLogic]  @ 0x000a5b10
void Game::updateBalanceLogic()
{
    TODO_PORT();
}

// PORT: -[Game balanceRectForDirection:]  @ 0x000a5b14
ax::Rect Game::balanceRectForDirection(const std::string& direction0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game accelerometer:didAccelerate:]  @ 0x000a5b24
void Game::accelerometerDidAccelerate(ax::Object* accelerometer0, ax::Object* accelerate1)
{
    TODO_PORT();
}

// PORT: -[Game playerBalanceWalk]  @ 0x000a5b28
void Game::playerBalanceWalk()
{
    TODO_PORT();
}

// PORT: -[Game balanceDirectionChosen:]  @ 0x000a5b2c
void Game::balanceDirectionChosen(const std::string& chosen0)
{
    TODO_PORT();
}

// PORT: -[Game changeWindDirection]  @ 0x000a5b30
void Game::changeWindDirection()
{
    TODO_PORT();
}

// PORT: -[Game balanceJumpByPointToEnd:]  @ 0x000a5b34
ax::Vec2 Game::balanceJumpByPointToEnd(ax::Object* end0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game balancePlayerFallOfType:]  @ 0x000a5b38
void Game::balancePlayerFallOfType(int type0)
{
    TODO_PORT();
}

// PORT: -[Game hideInterface]  @ 0x000a5b3c
void Game::hideInterface()
{
    TODO_PORT();
}

// PORT: -[Game showInterface]  @ 0x000a5c74
void Game::showInterface()
{
    TODO_PORT();
}

// PORT: -[Game fadeOut]  @ 0x000a5d88
void Game::fadeOut()
{
    TODO_PORT();
}

// PORT: -[Game fadeIn]  @ 0x000a5f18
void Game::fadeIn()
{
    TODO_PORT();
}

// PORT: -[Game repositionPlayerAtBalanceCheckPoint]  @ 0x000a5fec
void Game::repositionPlayerAtBalanceCheckPoint()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromBalanceSequence]  @ 0x000a6178
void Game::recoverFromBalanceSequence()
{
    TODO_PORT();
}

// PORT: -[Game loseBalanceMode]  @ 0x000a6210
void Game::loseBalanceMode()
{
    TODO_PORT();
}

// PORT: -[Game unlockBalanceAcceleration]  @ 0x000a62c0
void Game::unlockBalanceAcceleration()
{
    TODO_PORT();
}

// PORT: -[Game createFloorCracks]  @ 0x000a6330
void Game::createFloorCracks()
{
    TODO_PORT();
}

// PORT: -[Game loadCrackCheckpoints]  @ 0x000a6750
void Game::loadCrackCheckpoints()
{
    TODO_PORT();
}

// PORT: -[Game updateFloorCrackLogic]  @ 0x000a69a8
void Game::updateFloorCrackLogic()
{
    TODO_PORT();
}

// PORT: -[Game playerOnWhatCrack]  @ 0x000a6c38
int Game::playerOnWhatCrack()
{
    TODO_PORT(); return {};
}

// PORT: -[Game breakCurrentFloorCrack]  @ 0x000a6ed0
void Game::breakCurrentFloorCrack()
{
    TODO_PORT();
}

// PORT: -[Game recoverFromFloorCrackFall]  @ 0x000a74b0
void Game::recoverFromFloorCrackFall()
{
    TODO_PORT();
}

// PORT: -[Game resetAllFloorCracks]  @ 0x000a7548
void Game::resetAllFloorCracks()
{
    TODO_PORT();
}

// PORT: -[Game totalItems]  @ 0x000a7680
int Game::totalItems()
{
    TODO_PORT(); return {};
}

// PORT: -[Game amountForCategory:]  @ 0x000a76b4
int Game::amountForCategory(int category0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game playerFloorCrackFall]  @ 0x000a7864
void Game::playerFloorCrackFall()
{
    TODO_PORT();
}

// PORT: -[Game closeInventoryScene]  @ 0x000a7868
void Game::closeInventoryScene()
{
    TODO_PORT();
}

// PORT: -[Game checkForCrackCheckpoints]  @ 0x000a7878
void Game::checkForCrackCheckpoints()
{
    TODO_PORT();
}

// PORT: -[Game currentGrassBlock]  @ 0x000a7a60
ax::Object* Game::currentGrassBlock()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game cocos2DScreenShot]  @ 0x000a7aa0
ax::Object* Game::cocos2DScreenShot()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Game loadPet]  @ 0x000a7abc
void Game::loadPet()
{
    TODO_PORT();
}

// PORT: -[Game loadQueuedPetSteps]  @ 0x000a7ce4
void Game::loadQueuedPetSteps()
{
    TODO_PORT();
}

// PORT: -[Game updatePetZOrder]  @ 0x000a7d58
void Game::updatePetZOrder()
{
    TODO_PORT();
}

// PORT: -[Game reloadAvatarSprite]  @ 0x000a7ed0
void Game::reloadAvatarSprite()
{
    TODO_PORT();
}

// PORT: -[Game reloadPetSprite]  @ 0x000a8144
void Game::reloadPetSprite()
{
    TODO_PORT();
}

// PORT: -[Game loadEagleMap]  @ 0x000a83e4
void Game::loadEagleMap()
{
    TODO_PORT();
}

// PORT: -[Game loadCurrencyView]  @ 0x000a85e0
void Game::loadCurrencyView()
{
    TODO_PORT();
}

// PORT: -[Game loadInfiniteDessertLayer]  @ 0x000a86cc
void Game::loadInfiniteDessertLayer()
{
    TODO_PORT();
}

// PORT: -[Game checkForOverburden]  @ 0x000a8748
void Game::checkForOverburden()
{
    TODO_PORT();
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

// PORT: -[Game removeBubble:]  @ 0x000a8b20
void Game::removeBubble(ax::Object* bubble0)
{
    TODO_PORT();
}

// PORT: -[Game killBlackScreen]  @ 0x000a8b6c
void Game::killBlackScreen()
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

// PORT: -[Game spawnBalanceWind]  @ 0x000a9cf0
void Game::spawnBalanceWind()
{
    TODO_PORT();
}

// PORT: -[Game updateDarknessDisplay]  @ 0x000aa058
void Game::updateDarknessDisplay()
{
    TODO_PORT();
}

// PORT: -[Game goToInitialMicromonSelection]  @ 0x000aa15c
void Game::goToInitialMicromonSelection()
{
    TODO_PORT();
}

// PORT: -[Game resumeWaitingEvent]  @ 0x000aa2b8
void Game::resumeWaitingEvent()
{
    TODO_PORT();
}

// PORT: -[Game dismissInterfaceTutorial]  @ 0x000aa304
void Game::dismissInterfaceTutorial()
{
    TODO_PORT();
}

// PORT: -[Game createBubblexOnTarget:ofType:]  @ 0x000aa370
void Game::createBubblexOnTargetOfType(const std::string& target0, const std::string& type1)
{
    TODO_PORT();
}

// PORT: -[Game updateBubblexes]  @ 0x000aa9d8
void Game::updateBubblexes()
{
    TODO_PORT();
}

// PORT: -[Game shakeScreenWithDuration:andIntensity:]  @ 0x000ab19c
void Game::shakeScreenWithDurationAndIntensity(float duration0, float intensity1)
{
    TODO_PORT();
}

// PORT: -[Game stopShake]  @ 0x000ab300
void Game::stopShake()
{
    TODO_PORT();
}

// PORT: -[Game checkForAutoFootprintsAndSmoke]  @ 0x000ab3a4
void Game::checkForAutoFootprintsAndSmoke()
{
    TODO_PORT();
}

// PORT: -[Game rockExplosionAt:]  @ 0x000ab758
void Game::rockExplosionAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game startFrenzyRun]  @ 0x000abbf8
void Game::startFrenzyRun()
{
    TODO_PORT();
}

// PORT: -[Game stopFrenzyRun]  @ 0x000abea4
void Game::stopFrenzyRun()
{
    TODO_PORT();
}

// PORT: -[Game pFaceUp]  @ 0x000abed4
void Game::pFaceUp()
{
    TODO_PORT();
}

// PORT: -[Game pFaceDown]  @ 0x000abf14
void Game::pFaceDown()
{
    TODO_PORT();
}

// PORT: -[Game pFaceRight]  @ 0x000abf54
void Game::pFaceRight()
{
    TODO_PORT();
}

// PORT: -[Game pFaceLeft]  @ 0x000abf94
void Game::pFaceLeft()
{
    TODO_PORT();
}

// PORT: -[Game startInfiniteShake]  @ 0x000abfd4
void Game::startInfiniteShake()
{
    TODO_PORT();
}

// PORT: -[Game stopInfiniteShake]  @ 0x000ac140
void Game::stopInfiniteShake()
{
    TODO_PORT();
}

// PORT: -[Game reduceSandstorm]  @ 0x000ac1d4
void Game::reduceSandstorm()
{
    TODO_PORT();
}

// PORT: -[Game startEmergencyRedLight]  @ 0x000ac1fc
void Game::startEmergencyRedLight()
{
    TODO_PORT();
}

// PORT: -[Game stopEmergencyRedLight]  @ 0x000ac220
void Game::stopEmergencyRedLight()
{
    TODO_PORT();
}

// PORT: -[Game doRedFlash]  @ 0x000ac23c
void Game::doRedFlash()
{
    TODO_PORT();
}

// PORT: -[Game doFlash:]  @ 0x000ac3f4
void Game::doFlash(const ax::Color3B& flash0)
{
    TODO_PORT();
}

// PORT: -[Game mightNotDash]  @ 0x000ac5a4
void Game::mightNotDash()
{
    TODO_PORT();
}

// PORT: -[Game allowDash]  @ 0x000ac5d4
void Game::allowDash()
{
    TODO_PORT();
}

// PORT: -[Game dash]  @ 0x000ac60c
void Game::dash()
{
    TODO_PORT();
}

// PORT: -[Game dashFinished]  @ 0x000aca24
void Game::dashFinished()
{
    TODO_PORT();
}

// PORT: -[Game spawnPlayerShadow]  @ 0x000acc48
void Game::spawnPlayerShadow()
{
    TODO_PORT();
}

// PORT: -[Game walkablePixelsFromPlayerTowards:andLimit:]  @ 0x000acea4
int Game::walkablePixelsFromPlayerTowardsAndLimit(int towards0, int limit1)
{
    TODO_PORT(); return {};
}

// PORT: -[Game walkablePixelsAheadOfPlayerUpTo:]  @ 0x000ad00c
int Game::walkablePixelsAheadOfPlayerUpTo(int to0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game isRectWalkable:]  @ 0x000ad25c
bool Game::isRectWalkable(const ax::Rect& walkable0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game checkForTransferCollisionWithFrontRect:]  @ 0x000ad394
bool Game::checkForTransferCollisionWithFrontRect(const ax::Rect& rect0)
{
    TODO_PORT(); return {};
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

// PORT: -[Game applicationEnteredForeground]  @ 0x000aef84
void Game::applicationEnteredForeground()
{
    TODO_PORT();
}

// PORT: -[Game shouldShowCanisterTracker]  @ 0x000af090
bool Game::shouldShowCanisterTracker()
{
    TODO_PORT(); return {};
}

// PORT: -[Game wildMobDataFromGrassRegionData:]  @ 0x000af328
ax::ValueMap Game::wildMobDataFromGrassRegionData(const ax::ValueMap& data0)
{
    TODO_PORT(); return {};
}

// PORT: -[Game hitRockSplashAt:]  @ 0x000af32c
void Game::hitRockSplashAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[Game finishHitRock]  @ 0x000af66c
void Game::finishHitRock()
{
    TODO_PORT();
}

// PORT: -[Game destroyHitRockLayer]  @ 0x000af6a0
void Game::destroyHitRockLayer()
{
    TODO_PORT();
}

// PORT: -[Game preDealloc]  @ 0x000af714
void Game::preDealloc()
{
    TODO_PORT();
}

// PORT: +[Game scene]
ax::Scene* Game::scene()
{
    auto* scene = Scene::create();
    if (auto* layer = mm::create<Game>())
        scene->addChild(layer);
    return scene;
}

}  // namespace mm
