#include "game/Game.h"

#include "core/Audio.h"
#include "core/Input.h"
#include "game/Aguja.h"
#include "game/CanisterTracker.h"
#include "game/CircleBar.h"
#include "game/CircleBarSprite.h"
#include "game/CurrencyView.h"
#include "game/DialogManager.h"
#include "game/EagleView.h"
#include "game/EagleViewController.h"
#include "game/Event.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"
#include "ui/VirtualJoystick.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace
{
// -[Game checkJoystick:] constants (read from the binary).
constexpr float kStepWalk    = 1.9f;  // DAT_0008db6c, per axis
constexpr float kStepVehicle = 3.5f;  // DAT_0008db70
// Stamina drained per checkJoystick: tick (doubles in the binary).
constexpr double kRunDrain       = 0.14;  // DAT_0008db78
constexpr double kRunDrainIPad   = 0.28;  // DAT_0008db80
constexpr double kAgujaDrain     = 0.35;  // DAT_0008db88
constexpr double kAgujaDrainIPad = 0.7;   // DAT_0008db90

// CGRectIntersectsRect: rectangles that only share an edge do not intersect
// (Axmol's Rect::intersectsRect counts touching edges, so it is not used here).
bool cgIntersects(const ax::Rect& a, const ax::Rect& b)
{
    return a.getMinX() < b.getMaxX() && b.getMinX() < a.getMaxX() && a.getMinY() < b.getMaxY() &&
           b.getMinY() < a.getMaxY();
}

// CGRectContainsPoint: half-open on the max edges.
bool cgContains(const ax::Rect& r, const ax::Vec2& p)
{
    return p.x >= r.getMinX() && p.x < r.getMaxX() && p.y >= r.getMinY() && p.y < r.getMaxY();
}

// NSValue CGRect / CGPoint stored in a ValueVector. Accepted encodings: a map
// {x, y, width, height}, a list [x, y, w, h], or NSStringFromCGRect text
// "{{x, y}, {w, h}}" (points: {x, y}, [x, y] or "{x, y}").
ax::Rect rectFromValue(const ax::Value& v)
{
    using T = ax::Value::Type;
    if (v.getType() == T::MAP)
    {
        const auto& m = v.asValueMap();
        auto f        = [&](const char* k) { return mm::at(m, k).asFloat(); };
        return ax::Rect(f("x"), f("y"), f("width"), f("height"));
    }
    if (v.getType() == T::VECTOR)
    {
        const auto& l = v.asValueVector();
        auto f        = [&](size_t i) { return mm::at(l, i).asFloat(); };
        return ax::Rect(f(0), f(1), f(2), f(3));
    }
    if (v.getType() == T::STRING)
    {
        float x = 0, y = 0, w = 0, h = 0;
        std::sscanf(v.asString().c_str(), " { { %f , %f } , { %f , %f } }", &x, &y, &w, &h);
        return ax::Rect(x, y, w, h);
    }
    return ax::Rect::ZERO;
}

ax::Vec2 pointFromValue(const ax::Value& v)
{
    using T = ax::Value::Type;
    if (v.getType() == T::MAP)
    {
        const auto& m = v.asValueMap();
        return ax::Vec2(mm::at(m, "x").asFloat(), mm::at(m, "y").asFloat());
    }
    if (v.getType() == T::VECTOR)
    {
        const auto& l = v.asValueVector();
        return ax::Vec2(mm::at(l, 0).asFloat(), mm::at(l, 1).asFloat());
    }
    if (v.getType() == T::STRING)
    {
        float x = 0, y = 0;
        std::sscanf(v.asString().c_str(), " { %f , %f }", &x, &y);
        return ax::Vec2(x, y);
    }
    return ax::Vec2::ZERO;
}

ax::Value valueFromRect(const ax::Rect& r)
{
    ax::ValueMap m;
    m["x"]      = r.origin.x;
    m["y"]      = r.origin.y;
    m["width"]  = r.size.width;
    m["height"] = r.size.height;
    return ax::Value(std::move(m));
}

// -[NSString capitalizedString]
std::string capitalized(const std::string& s)
{
    std::string out = s;
    bool start      = true;
    for (char& c : out)
    {
        const unsigned char u = static_cast<unsigned char>(c);
        if (std::isalpha(u))
        {
            c     = static_cast<char>(start ? std::toupper(u) : std::tolower(u));
            start = false;
        }
        else
        {
            start = std::isspace(u) != 0;
        }
    }
    return out;
}

// The red blink run on the player's sprite when stamina runs out.
ax::Action* weakStaminaBlink()
{
    auto* seq = ax::Sequence::create(ax::TintTo::create(0.11f, 255, 70, 70), ax::TintTo::create(0.11f, 255, 255, 255),
                                     ax::DelayTime::create(0.07f), nullptr);
    auto* rep = ax::RepeatForever::create(seq);
    rep->setTag(0x32);
    return rep;
}
}  // namespace

using namespace ax;

// Game methods: Movement (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[Game startCheckingForPlayerStuck]  @ 0x0006b088
void Game::startCheckingForPlayerStuck()
{
    unschedule("startCheckingForPlayerStuck");
    checkForPlayerStuck();
    schedule([this](float) { checkForPlayerStuck(); }, 2.0f, "checkForPlayerStuck");
}

// PORT: -[Game checkForPlayerStuck]  @ 0x0006b0dc
void Game::checkForPlayerStuck()
{
    if (_movieMode || _spawnCorrectionsDone >= 5)
        return;
    auto* gd = GameData::sharedData();
    if (gd->ToOnlineArena() || gd->transitioningMaps() || _interfaceTutorial)
        return;
    if (_dialogManager && _dialogManager->isActive())
        return;
    if (_fallingFromFloorCrack || !isPlayerStuck() || _spawnPoints.empty())
        return;
    const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    Vec2 best     = pointFromValue(at(_spawnPoints, 0));
    for (const auto& v : _spawnPoints)
    {
        const Vec2 p = pointFromValue(v);
        if (pp.distance(p) < pp.distance(best))
            best = p;
    }
    _player->setPosition(best);
    _spawnCorrectionsDone++;
}

// PORT: -[Game isPlayerStuck]  @ 0x0006b36c
bool Game::isPlayerStuck()
{
    // Walks up to 50 steps up, down, right, then left from just below the
    // player's centre; the player is stuck only if all four are blocked early.
    // (The lifted code's loop counters for the last three directions are
    // garbled; each direction is taken to count from 0.)
    const Vec2 pp    = _player ? _player->getPosition() : Vec2::ZERO;
    const float x0   = pp.x;
    const float y0   = pp.y - (_usingIPad ? 30.0f : 15.0f);  // DAT_0006b594 / DAT_0006b590
    const float step = _usingIPad ? 2.0f : 1.0f;             // DAT_0006b59c / DAT_0006b598
    auto freeLine    = [&](float dx, float dy) {
        float x = x0, y = y0;
        for (int i = 0; i < 50; ++i)
        {
            if (!isPointWalkable(Vec2(x, y)))
                return false;
            x += dx;
            y += dy;
        }
        return true;
    };
    if (freeLine(0, step))
        return false;
    if (freeLine(0, -step))
        return false;
    if (freeLine(step, 0))
        return false;
    if (freeLine(-step, 0))
        return false;
    return true;
}

// PORT: -[Game isPointWalkable:]  @ 0x0006b5a0
bool Game::isPointWalkable(const ax::Vec2& walkable0)
{
    const Vec2 mp = _map ? _map->getPosition() : Vec2::ZERO;
    if (checkOutsideBounds(mp + walkable0))
        return false;
    for (const Rect& r : _collisions.rectCollisions())
        if (cgContains(r, walkable0))
            return false;
    return true;
}

// PORT: -[Game disableButtonTouches]  @ 0x0006b9e8
void Game::disableButtonTouches()
{
    auto set = [](MenuItem* item) {
        if (item)
            item->setEnabled(false);
    };
    set(_actionButton);
    set(_newQuestButton);
    set(_microDexButton);
    set(_backpackButton);
    set(_eagleMap ? _eagleMap->button() : nullptr);
    if (_currencyView)
        _currencyView->disable();
    if (_vehicleMenu && !_vehicleMenu->getChildren().empty())
        set(dynamic_cast<MenuItem*>(_vehicleMenu->getChildren().at(0)));
}

// PORT: -[Game enableButtonTouches]  @ 0x0006bad4
void Game::enableButtonTouches()
{
    auto set = [](MenuItem* item) {
        if (item)
            item->setEnabled(true);
    };
    set(_actionButton);
    set(_newQuestButton);
    set(_microDexButton);
    set(_backpackButton);
    set(_eagleMap ? _eagleMap->button() : nullptr);
    if (_currencyView)
        _currencyView->enable();
    if (_vehicleMenu && !_vehicleMenu->getChildren().empty())
        set(dynamic_cast<MenuItem*>(_vehicleMenu->getChildren().at(0)));
}

// PORT: -[Game playRunningSound]  @ 0x000716fc
void Game::playRunningSound()
{
    // "Grass%d.wav" when the player's front rect is in an encounter-leaves block, else "Run%d.wav".
    auto playStep = [this]() {
        const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
        const char* fmt  = "Run%d.wav";
        for (const auto& v : _encounterLeavesBlocks)
        {
            if (cgIntersects(front, rectFromValue(v)))
            {
                fmt = "Grass%d.wav";
                break;
            }
        }
        Audio::shared().playEffect(nsformat(fmt, _runningSoundIndex));
        _runningSoundIndex = _runningSoundIndex > 3 ? 1 : _runningSoundIndex + 1;
    };

    if (!GameData::sharedData()->usingVehicle())
    {
        if (_playerRunning)
            playStep();
    }
    else if (Input::shared().joystickActive())
    {
        Audio::shared().playEffect("VehicleSound.wav");
    }
    // Frenzy run (action tag 1000) also makes footstep sounds and smoke.
    if (_player && _player->sprite() && lowercase(_player->sprite()->getAnimationName()) == "run" &&
        _player->getActionByTag(1000))
    {
        playStep();
        spawnWalkSmoke();
    }
}

// PORT: -[Game setViewpointCenter:]  @ 0x0008b4cc
void Game::setViewpointCenter(const ax::Vec2& center0)
{
    (void)center0;  // unused in the original
    perfectCamera();
}

// PORT: -[Game allowMovement]  @ 0x0008be5c
void Game::allowMovement()
{
    unschedule("allowMovement");
    _movementAllowed = true;
}

// PORT: -[Game checkJoystick:]  @ 0x0008c948
void Game::checkJoystick(float joystick0)
{
    // Called once per frame (the original schedules it every 0.01 s, which
    // cocos2d 1.x also runs at most once per frame). Per-tick amounts
    // (stamina drain, random-battle steps, footprint steps) are per frame,
    // as on the original device.
    const double dt = joystick0;
    auto* gd        = GameData::sharedData();
    auto& in        = Input::shared();
    if (_debugOverlay)
        drawDebugOverlay();  // port helper (F3 overlay)

    if (gd->ToOnlineArena() || !_movementAllowed)
        return;
    if (gd->transitioningMaps())
        return;
    _playerRunning = false;

    if (_dashing && !_movingToMap)
    {
        const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
        if (checkForTransferCollisionWithFrontRect(front))
        {
            _player->stopAllActions();
        }
        else if (Event* ev = eventOverlapsWith(front))
        {
            if (at(ev->eventData(), "_trigger").asString() == "OVERLAP" && (!_waitingEvent || _waitingEvent != ev))
                interpretEvent(ev);
        }
        return;
    }
    if (_fallingFromFloorCrack || _balanceMode || _enteringBattle || _puzzleModeActive || _dayTransitionActive ||
        _questSceneActive)
        return;
    if ((_dialogManager && _dialogManager->isActive()) || _shopSceneActive || _movingToMap || _usingConfirmationBox ||
        _movieMode)
        return;
    if (popupManagerActive())
        return;

    // port: the action button is also held by Space (Game::init) or by the
    // Input run key/touch (Shift on desktop).
    auto actionHeld = [&]() { return (_actionButton && _actionButton->isSelected()) || in.runHeld(); };
    auto actionTag  = [&]() { return _actionButton ? _actionButton->getTag() : 0; };
    auto setTag     = [&](int t) {
        if (_actionButton)
            _actionButton->setTag(t);
    };

    if (!actionHeld())
        _madeRunningShoesErrorSound = false;
    else if (at(gd->switches(), "HaveRunningShoes").asString() == "NO" && !_madeRunningShoesErrorSound)
        _madeRunningShoesErrorSound = true;  // (no sound is played here in the original)

    if (!in.joystickActive())
    {
        if (!_movieMode)
        {
            if (_player && _player->sprite())
                _player->sprite()->playAnimationAndForced("Idle", false);
            if (pet() && pet()->sprite())
                pet()->sprite()->playAnimationAndForced("Idle", false);
        }
        _usingJoystick = false;
        _lastJoystickDirection.clear();
        _lastPushDirection.clear();
        if (!actionHeld())
            _canInteract = true;
        return;
    }

    const bool vehicle = gd->usingVehicle();
    _usingJoystick     = true;
    const float step   = vehicle ? kStepVehicle : kStepWalk;
    // Raw per-axis step (local_368 = x, local_36c = y).
    float stepX = 0.0f, stepY = 0.0f;
    std::string direction;
    switch (in.joystickDegrees())
    {
    case 0:
    case 360:
        gd->setFriendlyLastDirection(6);
        direction                   = "Right";
        _lastKnownJoystickDirection = 6;
        stepX                       = step;
        break;
    case 90:
        gd->setFriendlyLastDirection(8);
        direction                   = "Up";
        _lastKnownJoystickDirection = 8;
        stepY                       = step;
        break;
    case 180:
        gd->setFriendlyLastDirection(4);
        direction                   = "Left";
        _lastKnownJoystickDirection = 4;
        stepX                       = -step;
        break;
    case 270:
        gd->setFriendlyLastDirection(2);
        direction                   = "Down";
        _lastKnownJoystickDirection = 2;
        stepY                       = -step;
        break;
    // Diagonals face sideways and don't update the last known direction.
    case 45: direction = "Right"; stepX = step; stepY = step; break;
    case 135: direction = "Left"; stepX = -step; stepY = step; break;
    case 225: direction = "Left"; stepX = -step; stepY = -step; break;
    case 315: direction = "Right"; stepX = step; stepY = -step; break;
    default: return;
    }
    if (_usingIPad)
    {
        stepX += stepX;
        stepY += stepY;
    }

    if (lowercase(direction) != _lastJoystickDirection)
    {
        _lastJoystickDirection = lowercase(direction);
        _lastPushDirection.clear();
    }
    if (_weakStamina)
    {
        _player->sprite()->playAnimationAndForced("Idle", false);
        return;
    }
    _player->changeDirection(direction);
    const Rect front = _player->getFrontRect();
    setTag(1);
    changeActionButtonState("Run");

    auto canTrigger = [&](Event* ev) { return ev->canTriggerWithDirection(_player->sprite()->direction()); };

    // An event in front of the player blocks movement and sets the action button.
    if (Event* ev = eventCollidesWith(front))
    {
        const auto& data = ev->eventData();
        auto has         = [&](const char* k) { return data.find(k) != data.end(); };
        if (has("_bubble") && canTrigger(ev))
            displayBubbleOfType(at(data, "_bubble").asString());
        if (has("_boxID"))
        {
            if (at(data, "_boxID").asInt() > 0)
            {
                changeActionButtonState("Puzzle");
                setTag(2);
            }
            return;
        }
        std::string state;
        if (has("_npc") && canTrigger(ev))
        {
            state = "Talk";
        }
        else
        {
            if (has("_npc") && !canTrigger(ev))
                return;
            const std::string actions = at(data, "_actions").asString();
            if (actions == "WorldVendorAction" || actions == "Shopkeeper" || actions == "Hatcherykeeper")
            {
                if (!canTrigger(ev))
                    return;
                state = "Talk";
            }
            else
            {
                if (actions == "GoToMagmaExtra4" && !canTrigger(ev))
                    return;
                if (ev->isLetrero() && !canTrigger(ev))
                    return;
                if (actions == "DistancedNPC" || ev->isTalkable())
                    state = "Talk";
                else if (has("_bubble") && canTrigger(ev) && lowercase(at(data, "_bubble").asString()) == "door")
                    state = "Door";
                else
                    state = "Check";
            }
        }
        changeActionButtonState(state);
        return;
    }

    // Original: signCollidesWith: returns an Event (letrero); see that method.
    Event* sign = dynamic_cast<Event*>(signCollidesWith(front));
    if (sign && sign->isLetrero() && canTrigger(sign))
    {
        changeActionButtonState("Check");
        displayBubbleOfType("Question");
    }
    else
    {
        removeBubble();
    }

    if (Event* ev = eventOverlapsWith(front))
    {
        if (at(ev->eventData(), "_trigger").asString() == "OVERLAP" && (!_waitingEvent || _waitingEvent != ev))
            interpretEvent(ev);
    }

    // Agujas (needles): each entry is [rect, number].
    for (const auto& entryValue : _agujaCollisions)
    {
        const auto& entry = asList(entryValue);
        const int number  = at(entry, 1).asInt();
        for (auto* aguja : _agujas)
        {
            if (aguja->lifted() || aguja->number() != number)
                continue;
            if (!cgIntersects(front, rectFromValue(at(entry, 0))))
                continue;
            const std::string& dir = _player->sprite()->direction();
            if (dir == "Down" || dir == "Up")
            {
                _tempAguja = number;
                changeActionButtonState("Aguja");
                setTag(3);
            }
            if (!actionHeld())
                return;
            displayStaminaBar();
            _playerRunning = true;
            _canInteract   = true;
            _player->setStamina(static_cast<float>(_player->stamina() - (_usingIPad ? kAgujaDrainIPad : kAgujaDrain)));
            if (_player->stamina() > 0.0f)
                return;
            _player->setStamina(0.0f);
            if (_weakStamina)
            {
                _weakStamina = true;
                return;
            }
            _player->sprite()->sprite()->runAction(weakStaminaBlink());
            _weakStamina = true;
            schedule([this](float) { recoverFromWeakStamina(); }, 2.0f, "recoverFromWeakStamina");
            return;
        }
    }

    if (vehicle)
        spawnWalkSmoke();
    // TODO(other class): playerOnWhatCrack returns the crack object in the original; non-zero = on a crack.
    const bool onCrack = playerOnWhatCrack() != 0;
    _playerRunning     = false;
    const bool overburdened = _overburdenIcon || _overburdenSmallIcon;
    float speedX = 0.0f, speedY = 0.0f;  // local_34c, fVar19
    const bool runRequested = actionHeld() && actionTag() != 3;
    if (!runRequested || at(gd->switches(), "HaveRunningShoes").asString() != "YES")
    {
        const float f = overburdened ? 9.0f : (onCrack ? 8.0f : 51.0f);
        speedX        = stepX * f;
        speedY        = stepY * f;
        if (!(_dialogManager && _dialogManager->isActive()) && !_movieMode)
            _player->sprite()->playAnimationAndForced("Walk", false);
    }
    else
    {
        _canTalkToEvent = false;
        spawnWalkSmoke();
        if (!(_dialogManager && _dialogManager->isActive()) && !_movieMode)
            _player->sprite()->playAnimationAndForced("Run", false);
        if (!vehicle)
        {
            displayStaminaBar();
            _player->setStamina(static_cast<float>(_player->stamina() - (_usingIPad ? kRunDrainIPad : kRunDrain)));
        }
        if (_player->stamina() <= 0.0f)
        {
            _player->setStamina(0.0f);
            if (!_weakStamina)
            {
                Audio::shared().playEffect("NoDialog.wav");
                _player->sprite()->sprite()->runAction(weakStaminaBlink());
                _weakStamina = true;
                schedule([this](float) { recoverFromWeakStamina(); }, 2.0f, "recoverFromWeakStamina");
            }
            return;
        }
        _playerRunning = true;
        const float f  = overburdened ? 14.0f : (onCrack ? 25.0f : 80.0f);
        speedX         = stepX * f;
        speedY         = stepY * f;
    }

    const Vec2 mapPos = _map ? _map->getPosition() : Vec2::ZERO;
    if (checkOutsideBounds(mapPos + _player->getPosition() + Vec2(stepX, stepY)))
        return;
    if (playerCollidesWithCollision())
        return;
    // (The original then tests Rect(player.x - 7, player.y, 14, 8) against every
    // encounter-leaves block and ignores the result, and reads
    // GameData.needTransferRefresh without using it: no effect, omitted.)
    if (checkForTransferCollisionWithFrontRect(front))
    {
        if (_dashing)
        {
            _player->stopAllActions();
            _player->sprite()->playAnimationAndForced("Idle", true);
        }
        return;
    }
    _canInteract = false;

    // -[Game currentStair]: the stair dictionary whose RECT contains the player.
    // TODO(other class): Game::currentStair() returns ax::Object*; the same lookup is done here
    // until it returns the dictionary.
    const ValueMap* stair = nullptr;
    for (const auto& v : _stairs)
    {
        if (v.getType() != Value::Type::MAP)
            continue;
        if (cgContains(rectFromValue(at(v.asValueMap(), "RECT")), _player->getPosition()))
        {
            stair = &v.asValueMap();
            break;
        }
    }
    if (!stair)
    {
        // TODO(other class): the original passes the direction string (movePet:andDirection:andTime:);
        // the generated signature takes ax::Object*.
        movePetAndDirectionAndTime(nullptr, Vec2(speedX, speedY), static_cast<float>(dt));
    }
    _canSpawnGrassEffect = true;

    if (_randomBattlesActive && !_movieMode)
    {
        const int steps = ++_randomBattleSteps;
        const int limit = lowercase(_mapName) == "pixarahi" ? 300 : 200;
        if (limit <= steps && randomUniform(100) < 20)
        {
            _randomBattleSteps = 0;
            auto& info         = gd->tempBattleInformation();
            info["BattleType"] = 0;
            info["Shiny"]      = "NO";
            info["Sleeping"]   = "NO";
            info["Bumped"]     = "NO";
            const auto& props  = asMap(at(gd->mapPropertyData(), _mapName));
            const Value& terrain = at(props, "TerrainElement");
            info["TerrainElement"] = terrain.isNull() ? std::string("Normal") : capitalized(lowercase(terrain.asString()));
            saveMapData();
            _enteringBattle = true;
            if (_staminaBar)
                _staminaBar->setVisible(false);
            if (_usingCanisterSystem && shouldShowCanisterTracker())
            {
                if (_staminaBar)
                    _staminaBar->setVisible(true);
                if (_canisterTracker)
                    _canisterTracker->setVisible(true);
            }
            const std::string category = _safariMap ? gd->randomWildCategoryForSafari() : gd->randomWildCategory();
            const auto names = split(at(asMap(at(props, "Categories")), category).asString(), ",");
            const std::string picked = names.empty() ? std::string() : names[randomUniform(static_cast<uint32_t>(names.size()))];
            const auto& levels = asList(at(props, "Levels"));
            const int level    = at(levels, randomUniform(static_cast<uint32_t>(levels.size()))).asInt();
            const int rate     = gd->randomGrowthRateForWildMicromon();
            gd->setTemp_mob_data(gd->generateDataForMicromonWithLevelAndGrowthRate(picked, level, rate));
            info["BGM"]        = "BattleBGM_Grass.mp3";
            info["Background"] = at(props, "BattleBG");
            Audio::shared().playEffect("SpotBattle.wav");
            createBubblexOnTargetOfType("Player", "battle");
            _player->sprite()->sprite()->stopAllActions();
            schedule([this](float) { transitionToBattle(); }, 0.5f, "transitionToBattle");
        }
    }

    if (!stair)
    {
        const Vec2 p = _player->getPosition();
        _player->setPosition(Vec2(static_cast<float>(speedX * dt + p.x), static_cast<float>(speedY * dt + p.y)));
    }
    else
    {
        // Stairs: "_direction" lists keypad cells (e.g. "9,1"). Sideways
        // movement on a diagonal stair also climbs 1.8 points per tick;
        // vertical movement is 1.8x faster.
        const auto dirs = split(at(asMap(at(*stair, "DATA")), "_direction").asString(), ",");
        auto has        = [&](const char* s) { return std::find(dirs.begin(), dirs.end(), s) != dirs.end(); };
        Pet* pt         = pet();
        auto moveBoth   = [&](float dx, float dy) {
            const Vec2 p = _player->getPosition();
            _player->setPosition(Vec2(p.x + dx, p.y + dy));
            if (pt)
            {
                const Vec2 q = pt->getPosition();
                pt->setPosition(Vec2(q.x + dx, q.y + dy));
            }
        };
        std::string petDirection;
        if (speedY <= 0.0f)
        {
            if (!(speedY < 0.0f))
            {
                const float dx = static_cast<float>(static_cast<double>(static_cast<float>(speedX * dt)) * 1.17);
                if (speedX > 0.0f)
                {
                    if (has("3"))
                    {
                        moveBoth(dx, -1.8f);
                        petDirection = "Right";
                    }
                    else if (has("9"))
                    {
                        moveBoth(dx, 1.8f);
                        petDirection = "Right";
                    }
                }
                else if (speedX < 0.0f)
                {
                    if (has("7"))
                    {
                        moveBoth(dx, 1.8f);
                        petDirection = "Left";
                    }
                    else if (has("1"))
                    {
                        moveBoth(dx, -1.8f);
                        petDirection = "Left";
                    }
                }
            }
            else if (has("2"))
            {
                moveBoth(0.0f, static_cast<float>(static_cast<double>(static_cast<float>(speedY * dt)) * 1.8));
                petDirection = "Down";
            }
        }
        else if (has("8"))
        {
            moveBoth(0.0f, static_cast<float>(static_cast<double>(static_cast<float>(speedY * dt)) * 1.8));
            petDirection = "Up";
        }
        if (!petDirection.empty() && pt && pt->sprite())
            pt->sprite()->changeDirection(petDirection);
    }

    if (_particleSprite)
        _particleSprite->setPosition(mapPos + _player->getPosition() + Vec2(0.0f, _usingIPad ? 36.0f : 18.0f));
    updateGrassZ();
    updateAgujaZ();
    if (_eagleMap && _eagleMap->map())
        _eagleMap->map()->updateWithPlayerPosition(_player->getPosition());

    // Footprints: every 4th tick inside a FOOTPRINTS area, alternating feet.
    if (_footprints.empty())
        return;
    if (!insideFootprintAera(_player->getPosition()) || _footprintsSteps++ < 3)
        return;
    _footprintsSteps = 0;
    float fx = _player->getPosition().x;
    float fy = _player->getPosition().y;
    if (!gd->usingVehicle())
    {
        const std::string& dir = _player->sprite()->direction();
        const float feet       = _usingIPad ? 10.0f : 5.0f;  // DAT_0008fb94 / DAT_0008fb90
        if (dir == "Right" || dir == "Left")
        {
            fy -= _usingIPad ? 44.0f : 22.0f;  // DAT_0008fb8c / DAT_0008fb88
            if (_player->rightFeet())
            {
                _player->setRightFeet(false);
                fy += feet;
            }
            else
            {
                _player->setRightFeet(true);
                fy -= feet;
            }
        }
        else if (dir == "Up" || dir == "Down")
        {
            if (_player->rightFeet())
            {
                _player->setRightFeet(false);
                fx += feet;
            }
            else
            {
                _player->setRightFeet(true);
                fx -= feet;
            }
        }
    }
    else
    {
        fy -= _usingIPad ? 50.0f : 25.0f;  // DAT_0008fb84 / DAT_0008fb80
    }
    if (_player->sprite() && !_player->sprite()->direction().empty())
        spawnFootprintAtWithDirection(Vec2(fx, fy), _player->sprite()->direction());
}

// PORT: -[Game playerCollidesWithCollision]  @ 0x00090010
bool Game::playerCollidesWithCollision()
{
    const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
    const float limit = _usingIPad ? 40.0f : 20.0f;  // DAT_00090558 / DAT_0009055c
    for (const Rect& r : _collisions.rectCollisions())
    {
        // Corner margins: half the rect's size, at most `limit`.
        const float marginW = std::min(r.size.width * 0.5f, limit);
        const float marginH = std::min(r.size.height * 0.5f, limit);
        if (!cgIntersects(front, r))
            continue;
        // Hitting a rect near one of its corners pushes the player around it.
        const float cx = front.origin.x + front.size.width * 0.5f;
        const float cy = front.origin.y + front.size.height * 0.5f;
        auto dir       = [&]() { return lowercase(_player->sprite()->direction()); };
        if (dir() == "up")
        {
            if (r.origin.x + r.size.width - marginW <= cx)
                interpretPushWithDirectionMatrixPoint("up", 9);
            else if (!(r.origin.x + marginW <= cx))
                interpretPushWithDirectionMatrixPoint("up", 7);
        }
        if (dir() == "down")
        {
            if (r.origin.x + r.size.width - marginW <= cx)
                interpretPushWithDirectionMatrixPoint("down", 3);
            else if (!(r.origin.x + marginW <= cx))
                interpretPushWithDirectionMatrixPoint("down", 1);
        }
        if (dir() == "right")
        {
            if (r.origin.y + r.size.height - marginH <= cy)
                interpretPushWithDirectionMatrixPoint("right", 7);
            else if (!(r.origin.y + marginH <= cy))
                interpretPushWithDirectionMatrixPoint("right", 1);
        }
        if (dir() == "left")
        {
            if (r.origin.y + r.size.height - marginH <= cy)
                interpretPushWithDirectionMatrixPoint("left", 9);
            else if (!(r.origin.y + marginH <= cy))
                interpretPushWithDirectionMatrixPoint("left", 3);
        }
        return true;
    }
    for (const Rect& r : _collisions.tileRects())
        if (cgIntersects(front, r))
            return true;
    return false;
}

// PORT: -[Game getBodyRectForDirection:]  @ 0x00091594
ax::Rect Game::getBodyRectForDirection(const std::string& direction0)
{
    // Only used by interpretPushWithDirection:matrixPoint: through
    // rectCollidesWithCollision:, which always answers NO, so the result has no
    // effect. Translated as lifted (Ghidra lost some lanes, e.g. the zero y).
    const Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
    SpriteCharacter* sc = _player ? _player->sprite() : nullptr;
    const Size charSize  = sc ? sc->getContentSize() : Size::ZERO;
    const Size innerSize = (sc && sc->sprite()) ? sc->sprite()->getContentSize() : Size::ZERO;
    if (direction0 == "right")
        return Rect(p.x + innerSize.width, 0.0f, 3.0f, 5.0f);
    if (direction0 == "left")
        return Rect(p.x, 0.0f, 3.0f, 5.0f);
    if (direction0 == "down")
        return Rect(p.x, innerSize.height, charSize.width, 0.0f);
    if (direction0 == "up")
        return Rect(p.x, 0.0f, charSize.width, 0.0f);
    return Rect::ZERO;
}

// PORT: -[Game rectCollidesWithCollision:]  @ 0x00091864
bool Game::rectCollidesWithCollision(const ax::Rect& collision0)
{
    (void)collision0;
    return false;  // the original always returns NO
}

// PORT: -[Game playerViewRect]  @ 0x00091a68
ax::Rect Game::playerViewRect()
{
    const Vec2 p   = _player ? _player->getPosition() : Vec2::ZERO;
    const Size win = winSize();
    return Rect(p.x - win.width * 0.5f, p.y - win.height * 0.5f, win.width, win.height);
}

// PORT: -[Game sendPlayerBack:]  @ 0x00092534
void Game::sendPlayerBack(const ax::Vec2& back0)
{
    if (_player)
        _player->setPosition(_player->getPosition() - back0);
    if (Pet* pt = pet())
        pt->setPosition(pt->getPosition() - back0);
}

// PORT: -[Game signCollidesWith:]  @ 0x000927f4
ax::Object* Game::signCollidesWith(const ax::Rect& with0)
{
    // Returns the first letrero (sign) event whose collision rect intersects.
    // (The lifted code returns the last enumerated event when none matches;
    // that is taken as Ghidra noise for "return nil".)
    for (auto* ev : _eventNodes)
        if (ev->isLetrero() && cgIntersects(ev->getCollisionRect(), with0))
            return ev;
    return nullptr;
}

// PORT: -[Game getFrontOfPlayer]  @ 0x00092a94
ax::Rect Game::getFrontOfPlayer()
{
    return _player ? _player->getFrontRect() : Rect::ZERO;
}

// PORT: -[Game checkOutsideBounds:]  @ 0x00092ac4
bool Game::checkOutsideBounds(const ax::Vec2& bounds0)
{
    // bounds0 is in the map's parent space (map position + map-local point).
    const Vec2 mp   = _map ? _map->getPosition() : Vec2::ZERO;
    const Size ms   = (_map && _map->map()) ? _map->map()->getMapSize() : Size::ZERO;
    const float k   = _usingIPad ? 64.0f : 32.0f;  // DAT_00092c98 / DAT_00092c94: tile size in points
    if (bounds0.x <= mp.x + ms.width * k && mp.x <= bounds0.x && bounds0.y <= mp.y + ms.height * k)
        return bounds0.y < mp.y;
    return true;
}

// PORT: -[Game tileCoordForPosition:]  @ 0x00097944
ax::Vec2 Game::tileCoordForPosition(const ax::Vec2& position0)
{
    // TMX tile size is in pixels; p + p*0.0625*16 converts points to (retina) pixels.
    auto* tmx      = _map ? _map->map() : nullptr;
    const Size ts  = tmx ? tmx->getTileSize() : Size::ZERO;
    const Size ms  = tmx ? tmx->getMapSize() : Size::ZERO;
    const float px = position0.x + position0.x * 0.0625f * 16.0f;
    const float py = position0.y + position0.y * 0.0625f * 16.0f;
    const int x    = static_cast<int>(px / ts.width);
    const int y    = static_cast<int>((ms.height * ts.height - py) / ts.height);
    return Vec2(static_cast<float>(x), static_cast<float>(y));
}

// PORT: -[Game spawnJoystickSplash:]  @ 0x00097ac0
void Game::spawnJoystickSplash(const ax::Vec2& splash0)
{
    (void)splash0;  // empty in the original
}

// PORT: -[Game joystick]  @ 0x00097ac4
void Game::joystick()
{
    // Original: SneakyJoystickSkinnedBase at (-500,-500), JoystickBase.png /
    // JoystickButton.png (background opacity 125), SneakyJoystick rect
    // 128x128, added at z 10, scale 0.01 (shown by touches). VirtualJoystick
    // does all of that itself and feeds mm::Input.
    auto* stick    = VirtualJoystick::create();
    const Size vis = Director::getInstance()->getVisibleSize();
    stick->setActiveArea(Rect(0, 0, vis.width * 0.6f, vis.height));  // port: same area as Game::init
    _joystickbase = stick;
    _joystick     = stick;
    addChild(stick, 10);
}

// PORT: -[Game ccTouchesBegan:withEvent:]  @ 0x00097cb0
void Game::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    // port: began0 is the touch ([touches anyObject]); event1 is unused.
    (void)event1;
    auto* touch = dynamic_cast<ax::Touch*>(began0);
    if (!touch || !_map)
        return;
    const Vec2 mp = _map->getPosition();
    // Quirk kept: the map position is added to the touch (not subtracted),
    // and the event rect below is in screen space too.
    const Vec2 loc = touch->getLocation() + mp;
    for (auto* ev : _eventNodes)
    {
        const Value& box = at(ev->eventData(), "_boxID");
        if (box.isNull() || box.asInt() != _puzzleModeID)
            continue;
        const Size cs = ev->sprite() ? ev->sprite()->getContentSize() : Size::ZERO;
        const Rect evRect(mp.x + ev->getPositionX() - cs.width * 0.5f, mp.y + ev->getPositionY() - cs.height * 0.5f,
                          cs.width, cs.height);
        if (cgIntersects(Rect(loc.x - 14.0f, loc.y - 14.0f, 28.0f, 28.0f), evRect))
        {
            auto* arrow = Sprite::create("BoxArrow.png");
            arrow->setPosition(ev->getPosition());
            arrow->setTag(0x19);
            arrow->setVisible(false);
            _map->map()->addChild(arrow, 30000000);
            _startingTouch = loc;
            _currentTouch  = loc;
            _touching      = true;
            _touchingEvent = ev;
            return;
        }
    }
}

// PORT: -[Game ccTouchesMoved:withEvent:]  @ 0x0009819c
void Game::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    // port: moved0 is the touch ([touches anyObject]); event1 is unused.
    (void)event1;
    if (!_touching)
        return;
    Node* arrow = _map->map()->getChildByTag(0x19);
    if (arrow)
        arrow->setVisible(true);
    auto* touch = dynamic_cast<ax::Touch*>(moved0);
    if (!touch)
        return;
    // Quirk kept: currentTouch is the raw location while startingTouch had the map position added.
    _currentTouch  = touch->getLocation();
    const float dx = _currentTouch.x - _startingTouch.x;
    const float dy = _currentTouch.y - _startingTouch.y;
    std::string dir      = dx >= 0.0f ? "Right" : "Left";
    const std::string vt = dy >= 0.0f ? "Up" : "Down";
    const int ix         = std::abs(static_cast<int>(dy));
    const int jx         = std::abs(static_cast<int>(dx));
    if (jx <= ix)
        dir = jx < ix ? vt : "NONE";

    const Vec2 ap = arrow ? arrow->getPosition() : Vec2::ZERO;
    const Size as = arrow ? arrow->getContentSize() : Size::ZERO;
    // Probe one point 45 pt ahead of the arrow's tip: a box track there that no event occupies.
    auto probe = [&](const Vec2& p, float rotation) {
        const Rect r(p.x, p.y, 1.0f, 1.0f);
        const bool ok = boxTrackCollidesWith(r) && !eventCollidesWith(r);
        if (arrow)
            arrow->setColor(ok ? Color3B(255, 255, 255) : Color3B(0xdc, 0x14, 0x14));
        _canMoveBox = ok;
        if (arrow)
            arrow->setRotation(rotation);
    };
    if (dir == "Up")
        probe(Vec2(ap.x, ap.y + as.height * 0.5f - 45.0f), -90.0f);
    else if (dir == "Down")
        probe(Vec2(ap.x, ap.y - as.height * 0.5f + 45.0f), 90.0f);
    if (dir == "Right")
        probe(Vec2(ap.x + as.width * 0.5f - 45.0f, ap.y), 0.0f);
    if (dir == "Left")
        probe(Vec2(ap.x - as.width * 0.5f + 45.0f, ap.y), 180.0f);
}

// PORT: -[Game ccTouchesEnded:withEvent:]  @ 0x000988c8
void Game::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    (void)ended0;
    (void)event1;
    if (!_touching)
        return;
    _touching = false;
    if (_canMoveBox && _touchingEvent)
    {
        const float dx = _currentTouch.x - _startingTouch.x;
        const float dy = _currentTouch.y - _startingTouch.y;
        std::string dir      = dx > 0.0f ? "Right" : (dx < 0.0f ? "Left" : "NONE");
        const std::string vt = dy > 0.0f ? "Up" : (dy < 0.0f ? "Down" : "NONE");
        const int ix         = std::abs(static_cast<int>(dy));
        const int jx         = std::abs(static_cast<int>(dx));
        if (jx <= ix)
            dir = jx < ix ? vt : "NONE";
        // TODO(other class): checkForFloorSwitchesWithEvent: receives the moved event (CCCallFuncN);
        // the generated signature takes a ValueVector.
        auto push = [this](const Vec2& by) {
            _touchingEvent->runAction(Sequence::create(
                MoveBy::create(0.2f, by), CallFuncN::create([this](Node*) { checkForFloorSwitchesWithEvent({}); }),
                nullptr));
        };
        if (dir == "Up")
            push(Vec2(0.0f, 32.0f));
        else if (dir == "Down")
            push(Vec2(0.0f, -32.0f));
        if (dir == "Right")
            push(Vec2(32.0f, 0.0f));
        if (dir == "Left")
            push(Vec2(-32.0f, 0.0f));
    }
    if (_map->map()->getChildByTag(0x19))
        _map->map()->removeChildByTag(0x19, true);
}

// PORT: -[Game checkForFootprints]  @ 0x0009db0c
void Game::checkForFootprints()
{
    auto* gd          = GameData::sharedData();
    const auto& props = asMap(at(gd->mapPropertyData(), _mapName));
    const Value& kind = at(props, "Footprints");
    if (kind.isNull())
        return;
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Footprints.plist");
    _footprints      = kind.asString();
    _footprintsBatch = SpriteBatchNode::create("Footprints.png");
    _footprintsBatch->setPosition(Vec2::ZERO);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _interactiveLayer->addChild(_footprintsBatch, -1);
    _footprintAreas.clear();
    if (auto* group = _map->map()->getObjectGroup("FOOTPRINTS"))
    {
        // Axmol already gives object rects in points (the original's x0.5 on
        // iPhone); on iPad the original used the raw pixel values.
        const float s = _usingIPad ? Director::getInstance()->getContentScaleFactor() : 1.0f;
        for (const auto& obj : group->getObjects())
        {
            const auto& o = obj.asValueMap();
            _footprintAreas.push_back(valueFromRect(Rect(at(o, "x").asFloat() * s, at(o, "y").asFloat() * s,
                                                         at(o, "width").asFloat() * s, at(o, "height").asFloat() * s)));
        }
    }
}

// PORT: -[Game spawnFootprintAt:withDirection:]  @ 0x0009df9c
void Game::spawnFootprintAtWithDirection(const ax::Vec2& at0, const std::string& direction1)
{
    const std::string dir = lowercase(direction1);
    std::string name      = nsformat("%@Footprint", _footprints);  // e.g. "NormalFootprintHorizontal.png"
    name += (dir == "right" || dir == "left") ? "Horizontal" : "Vertical";
    if (GameData::sharedData()->usingVehicle())
        name += "Vehicle";
    name += ".png";
    auto* print = Sprite::createWithSpriteFrameName(name);
    if (!print)
        return;
    print->setPosition(at0);
    _footprintsBatch->addChild(print, 0);
    print->runAction(Sequence::create(FadeOut::create(0.6f),
                                      CallFuncN::create([this](Node* n) { removeSpriteFromParent(n); }), nullptr));
    if ((dir == "down" || dir == "up") && _player->rightFeet())
        print->setFlippedX(true);
    if ((dir == "left" || dir == "right") && !_player->rightFeet())
        print->setFlippedY(true);
    if (dir == "down")
        print->setFlippedY(true);
    if (dir == "right")
        print->setFlippedX(true);
}

// PORT: -[Game insideFootprintAera:]  @ 0x0009e330
bool Game::insideFootprintAera(const ax::Vec2& aera0)
{
    const Rect probe(aera0.x - 2.0f, aera0.y - 2.0f, 4.0f, 4.0f);
    for (const auto& v : _footprintAreas)
        if (cgIntersects(probe, rectFromValue(v)))
            return true;
    return false;
}

// PORT: -[Game followStaminaBar]  @ 0x000a3984
void Game::followStaminaBar()
{
    if (!_staminaBar)
        return;
    const Vec2 mp = _map ? _map->getPosition() : Vec2::ZERO;
    const Vec2 pp = _player ? _player->getPosition() : Vec2::ZERO;
    _staminaBar->setPosition(mp + pp + Vec2(35.0f, 35.0f));
}

// PORT: -[Game displayStaminaBar]  @ 0x000a3ab0
void Game::displayStaminaBar()
{
    if (!_staminaBar)
        return;
    _staminaBar->setVisible(true);
    if (_staminaBar->barSprite())
        _staminaBar->barSprite()->setFill(static_cast<int>(_player->stamina() * 3.6));
    _staminaBar->updateDisplay();
    if (!_usingCanisterSystem || !_canisterTracker)
        return;
    _canisterTracker->setVisible(shouldShowCanisterTracker());
}

// PORT: -[Game hideStaminaBar]  @ 0x000a3ba0
void Game::hideStaminaBar()
{
    if (_staminaBar)
        _staminaBar->setVisible(false);
}

// PORT: -[Game recoverFromWeakStamina]  @ 0x000a3bc0
void Game::recoverFromWeakStamina()
{
    unschedule("recoverFromWeakStamina");
    Sprite* s = _player->sprite()->sprite();
    s->stopActionByTag(0x32);
    s->setColor(Color3B(255, 255, 255));
    _weakStamina = false;
    _player->setStamina(15.0f);
}

// PORT: -[Game recoverStamina]  @ 0x000a3c70
void Game::recoverStamina()
{
    if (_playerRunning || _weakStamina || !_player)
        return;
    _player->setStamina(_player->stamina() + 2.5f);
    if (_staminaBar)
    {
        if (_staminaBar->barSprite())
            _staminaBar->barSprite()->setFill(static_cast<int>(_player->stamina() * 3.6));
        _staminaBar->updateDisplay();
    }
    if (_player->stamina() > 100.0f && !_enteringBattle)
    {
        _player->setStamina(100.0f);
        hideStaminaBar();
        if (_usingCanisterSystem && _canisterTracker && shouldShowCanisterTracker())
        {
            // The stamina bar is shown again with the canister tracker.
            if (_staminaBar)
                _staminaBar->setVisible(true);
            _canisterTracker->setVisible(true);
        }
    }
}

// PORT: -[Game checkForOverburden]  @ 0x000a8748
void Game::checkForOverburden()
{
    // Empty in the original.
}

// PORT: -[Game startFrenzyRun]  @ 0x000abbf8
void Game::startFrenzyRun()
{
    _player->sprite()->playAnimationAndForced("Run", true);
    _pointsForFrenzy.clear();
    const float s = _usingIPad ? 2.0f : 1.0f;
    auto* seq     = Sequence::create(CallFunc::create([this] { pFaceLeft(); }), MoveBy::create(0.15f, Vec2(-40.0f * s, 0.0f)),
                                     CallFunc::create([this] { pFaceUp(); }), MoveBy::create(0.3f, Vec2(0.0f, 70.0f * s)),
                                     CallFunc::create([this] { pFaceRight(); }), MoveBy::create(0.3f, Vec2(80.0f * s, 0.0f)),
                                     CallFunc::create([this] { pFaceDown(); }), MoveBy::create(0.3f, Vec2(0.0f, -70.0f * s)),
                                     CallFunc::create([this] { pFaceLeft(); }), MoveBy::create(0.15f, Vec2(-40.0f * s, 0.0f)),
                                     nullptr);
    auto* rep = RepeatForever::create(seq);
    rep->setTag(1000);
    _player->runAction(rep);
    _frenzyMode = true;
}

// PORT: -[Game stopFrenzyRun]  @ 0x000abea4
void Game::stopFrenzyRun()
{
    _frenzyMode = false;
    _player->stopAllActions();
}

// PORT: -[Game pFaceUp]  @ 0x000abed4
void Game::pFaceUp()
{
    _player->sprite()->changeDirection("Up");
}

// PORT: -[Game pFaceDown]  @ 0x000abf14
void Game::pFaceDown()
{
    _player->sprite()->changeDirection("Down");
}

// PORT: -[Game pFaceRight]  @ 0x000abf54
void Game::pFaceRight()
{
    _player->sprite()->changeDirection("Right");
}

// PORT: -[Game pFaceLeft]  @ 0x000abf94
void Game::pFaceLeft()
{
    _player->sprite()->changeDirection("Left");
}

// PORT: -[Game mightNotDash]  @ 0x000ac5a4
void Game::mightNotDash()
{
    _mightDash = false;
    unschedule("mightNotDash");
}

// PORT: -[Game allowDash]  @ 0x000ac5d4
void Game::allowDash()
{
    unschedule("allowDash");
    _mightDash = true;
}

// PORT: -[Game dash]  @ 0x000ac60c
void Game::dash()
{
    if (_enteringBattle)
        return;
    _player->setStamina(_player->stamina() - 20.0f);
    if (_player->stamina() <= 0.0f)
        _player->setStamina(0.0f);
    const int pixels = walkablePixelsAheadOfPlayerUpTo(_usingIPad ? 160 : 80);
    if (pixels <= (_usingIPad ? 20 : 10))
        return;
    _randomBattleSteps += static_cast<int>(static_cast<double>(pixels) / 3.0);
    Audio::shared().playEffect("Shovel.wav");
    _dashing   = true;
    _mightDash = false;
    const std::string dir = lowercase(_player->sprite()->direction());
    Vec2 by               = Vec2::ZERO;
    if (dir == "down")
        by = Vec2(0.0f, static_cast<float>(-pixels));
    else if (dir == "right")
        by = Vec2(static_cast<float>(pixels), 0.0f);
    else if (dir == "left")
        by = Vec2(static_cast<float>(-pixels), 0.0f);
    else if (dir == "up")
        by = Vec2(0.0f, static_cast<float>(pixels));
    _player->runAction(
        Sequence::create(MoveBy::create(0.2f, by), CallFuncN::create([this](Node*) { dashFinished(); }), nullptr));
    _player->sprite()->playAnimationAndForced("Run", true);
    schedule([this](float) { spawnPlayerShadow(); }, 0.06f, "spawnPlayerShadow");
    if (!pet())
        return;
    Sprite* ps = pet()->sprite()->sprite();
    ps->stopActionByTag(100);
    auto* fade = FadeTo::create(0.35f, 0);
    fade->setTag(100);
    ps->runAction(fade);
}

// PORT: -[Game dashFinished]  @ 0x000aca24
void Game::dashFinished()
{
    _dashing   = false;
    _mightDash = false;
    _player->sprite()->playAnimationAndForced("Idle", true);
    unschedule("spawnPlayerShadow");
    if (!pet())
        return;
    Sprite* ps = pet()->sprite()->sprite();
    ps->stopActionByTag(100);
    auto* fade = FadeTo::create(0.65f, 255);
    fade->setTag(100);
    ps->runAction(fade);
    const Vec2 pp = _player->getPosition();
    pet()->setPosition(Vec2(pp.x, pp.y + 10.0f));
    _queuedPetSteps.clear();
    loadQueuedPetSteps();
    pet()->sprite()->changeDirection(_player->sprite()->direction());
}

// PORT: -[Game spawnPlayerShadow]  @ 0x000acc48
void Game::spawnPlayerShadow()
{
    Sprite* src   = _player->sprite()->sprite();
    auto* shadow  = Sprite::createWithTexture(src->getTexture(), src->getTextureRect());
    const Vec2 pp = _player->getPosition();
    shadow->setPosition(Vec2(pp.x, pp.y - (_usingIPad ? 10.0f : 5.0f)));  // DAT_000acea0 / DAT_000ace9c
    _interactiveLayer->addChild(shadow, 2);
    shadow->setFlippedX(src->isFlippedX());
    shadow->setOpacity(200);
    shadow->runAction(
        Sequence::create(FadeTo::create(0.15f, 0), CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
    shadow->setTag(0x200f1);
}

// PORT: -[Game walkablePixelsFromPlayerTowards:andLimit:]  @ 0x000acea4
int Game::walkablePixelsFromPlayerTowardsAndLimit(int towards0, int limit1)
{
    // towards0 is a keypad direction: 2 down, 4 left, 6 right, 8 up.
    const Vec2 pp  = _player ? _player->getPosition() : Vec2::ZERO;
    const int s    = _usingIPad ? 2 : 1;
    float x        = pp.x - (_usingIPad ? 30.0f : 15.0f);  // DAT_000ad008 / DAT_000ad004
    float y        = pp.y - static_cast<float>(s * 22);
    const float wh = static_cast<float>(s * 30);
    float dx = 0.0f, dy = 0.0f;
    switch (towards0)
    {
    case 2: dy = -1.0f; break;
    case 4: dx = -1.0f; break;
    case 6: dx = 1.0f; break;
    case 8: dy = 1.0f; break;
    default: break;
    }
    int n = 0;
    while (n < limit1)
    {
        if (!isRectWalkable(Rect(x, y, wh, wh)))
            return n;
        y += dy;
        n++;
        x += dx;
    }
    return n;
}

// PORT: -[Game walkablePixelsAheadOfPlayerUpTo:]  @ 0x000ad00c
int Game::walkablePixelsAheadOfPlayerUpTo(int to0)
{
    const Vec2 pp  = _player ? _player->getPosition() : Vec2::ZERO;
    const int s    = _usingIPad ? 2 : 1;
    float x        = pp.x - (_usingIPad ? 30.0f : 15.0f);  // DAT_000ad258 / DAT_000ad254
    float y        = pp.y - static_cast<float>(s * 22);
    const float wh = static_cast<float>(s * 30);
    const std::string dir = lowercase(_player->sprite()->direction());
    float dx = 0.0f, dy = 0.0f;
    if (dir == "down")
        dy = -1.0f;
    else if (dir == "right")
        dx = 1.0f;
    else if (dir == "left")
        dx = -1.0f;
    else if (dir == "up")
        dy = 1.0f;
    int n = 0;
    while (n < to0)
    {
        if (!isRectWalkable(Rect(x, y, wh, wh)))
            return n;
        y += dy;
        n++;
        x += dx;
    }
    return n;
}

// PORT: -[Game isRectWalkable:]  @ 0x000ad25c
bool Game::isRectWalkable(const ax::Rect& walkable0)
{
    for (const Rect& r : _collisions.rectCollisions())
        if (cgIntersects(r, walkable0))
            return false;
    return eventCollidesWith(walkable0) == nullptr;
}

}  // namespace mm
