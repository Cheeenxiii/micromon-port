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

#include "game/All.h"
#include "game/DialogManager.h"
#include "game/Event.h"
#include "game/Player.h"

using namespace ax;

// Game methods: Puzzles (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
// CCNode category "extraTag" of the original (an int stored on the node).
// Axmol has no such field; it is kept in the node's user data.
int extraTagOf(const ax::Node* n)
{
    return n ? static_cast<int>(reinterpret_cast<intptr_t>(n->getUserData())) : 0;
}
void setExtraTagOf(ax::Node* n, int v)
{
    n->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(v)));
}

// PORT: the original Game ivar "floorCracks" (NSMutableArray of CCSprite). Game.h declares
// _floorCracks as a ValueVector, which cannot hold sprites, so the sprites live here.
// Cleared by createFloorCracks (the original array was created empty in -[Game init]).
// Intentionally leaked (never destroyed) so no release happens during static teardown.
ax::Vector<ax::Sprite*>& floorCracksStore()
{
    static auto* v = new ax::Vector<ax::Sprite*>();
    return *v;
}

// CGRect stored in a plist-shaped value (NSValue valueWithCGRect: in the original).
ax::Rect rectFromValue(const ax::Value& v)
{
    const auto& m = asMap(v);
    return ax::Rect(at(m, "x").asFloat(), at(m, "y").asFloat(), at(m, "width").asFloat(), at(m, "height").asFloat());
}
ax::Value valueFromRect(const ax::Rect& r)
{
    ax::ValueMap m;
    m["x"]      = ax::Value(r.origin.x);
    m["y"]      = ax::Value(r.origin.y);
    m["width"]  = ax::Value(r.size.width);
    m["height"] = ax::Value(r.size.height);
    return ax::Value(std::move(m));
}
// CGPoint stored as {"x","y"} (NSValue valueWithCGPoint: in the original).
ax::Vec2 pointFromValue(const ax::Value& v)
{
    const auto& m = asMap(v);
    return ax::Vec2(at(m, "x").asFloat(), at(m, "y").asFloat());
}

// "12.34" -> (12, 34): componentsSeparatedByString:@"." + intValue.
ax::Vec2 dottedPoint(const std::string& s)
{
    auto parts = split(s, ".");
    float x    = parts.size() > 0 ? static_cast<float>(ax::Value(parts[0]).asInt()) : 0.0f;
    float y    = parts.size() > 1 ? static_cast<float>(ax::Value(parts[1]).asInt()) : 0.0f;
    return ax::Vec2(x, y);
}

// -[Aguja initWithSprite:andAxis:andID:] takes (file, axis, id). The generated header still
// declares the first two as ax::Object*; until Aguja is ported with string parameters the
// Aguja cannot be built.
template <class A>
bool initAguja(A* a, const std::string& file, const std::string& axis, int id)
{
    if constexpr (requires { a->initWithSpriteAndAxisAndID(file, axis, id); })
        return a->initWithSpriteAndAxisAndID(file, axis, id);
    else
        return false;
}

// Body of -[Game checkForFloorSwitchesWithEvent:] (everything except the final
// checkForBoxPuzzleCompletion call). `sw` is the event the CCCallFuncN passes in.
[[maybe_unused]] void floorSwitchCheck(const ax::Vector<Event*>& events, Event* sw)
{
    // CGRectMake(pos - 8, 16, 16) for both rectangles.
    const ax::Rect swRect = sw ? ax::Rect(sw->getPosition().x - 8.0f, sw->getPosition().y - 8.0f, 16.0f, 16.0f)
                               : ax::Rect(-8.0f, -8.0f, 16.0f, 16.0f);
    for (Event* ev : events)
    {
        if (at(ev->eventData(), "_trigger").asString() != "BOX")
            continue;
        const ax::Rect boxRect(ev->getPosition().x - 8.0f, ev->getPosition().y - 8.0f, 16.0f, 16.0f);
        if (swRect.intersectsRect(boxRect))
        {
            if (sw)
                sw->setTempGotPuzzleFloorSwitch(true);  // "Got it"
            return;
        }
        if (sw)
            sw->setTempGotPuzzleFloorSwitch(false);  // "Lost it"
    }
}
}  // namespace

// PORT: -[Game thereWasNoConfirmationBox]  @ 0x000671c8
void Game::thereWasNoConfirmationBox()
{
    unschedule("thereWasNoConfirmationBox");
    _thereWasAConfirmationBox = false;
}

// PORT: -[Game checkSafariTimerFinished]  @ 0x0006d78c
void Game::checkSafariTimerFinished()
{
    if (_safariMap && !_movieMode && _safariTimer && _safariTimer->finished())
    {
        if (_questView)
            _questView->removeFromParentAndCleanup(true);
        // Iterates a copy: the script can kill events.
        const ax::Vector<Event*> events(_eventNodes);
        for (Event* ev : events)
        {
            if (lowercase(at(ev->eventData(), "_trigger").asString()) == "safaritimerdone")
            {
                interpretEvent(ev);
                break;
            }
        }
        unschedule("checkSafariTimerFinished");
    }
}

// PORT: -[Game activatePuzzleMode]  @ 0x00089860
void Game::activatePuzzleMode()
{
    auto* banner = Sprite::create("PuzzleMode.png");
    banner->setPosition(Vec2(240.0f, 160.0f));
    banner->setTag(0x4b);
    addChild(banner, 100000);

    if (_questButtonMenu)
        _questButtonMenu->setVisible(false);
    if (_actionButton)
        _actionButton->setVisible(false);

    auto* cancel = MenuItemImage::create("CancelPuzzleMode1.png", "CancelPuzzleMode2.png",
                                         [this](ax::Object*) { cancelPuzzleMode(); });
    const Size cs = cancel->getContentSize();
    // Top-left corner of the 480x320 screen.
    cancel->setPosition(Vec2(cs.width * 0.5f, 320.0f - cs.height * 0.5f));
    auto* menu = Menu::create(cancel, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 1000000);
    menu->setTag(0x4c);

    for (Event* ev : _eventNodes)
    {
        if (at(ev->eventData(), "_boxID").asInt() == _puzzleModeID)
        {
            auto* glow = Sprite::create("BoxGlow.png");
            glow->setPosition(Vec2::ZERO);
            glow->setTag(0x4d);
            ev->addChild(glow, -10);
            ev->saveTempPosition();
        }
    }
}

// PORT: -[Game cancelPuzzleMode]  @ 0x00089b98
void Game::cancelPuzzleMode()
{
    removeChildByTag(0x4b, true);
    removeChildByTag(0x4c, true);
    if (_questButtonMenu)
        _questButtonMenu->setVisible(true);
    if (_actionButton)
        _actionButton->setVisible(true);

    for (Event* ev : _eventNodes)
    {
        if (ev->eventData().count("_boxID") && at(ev->eventData(), "_boxID").asInt() == _puzzleModeID)
        {
            ev->removeChildByTag(0x4d, true);
            ev->returnToTempPosition();
        }
    }
    _puzzleModeActive = false;
    _puzzleModeID     = 0;
}

// PORT: -[Game completePuzzle]  @ 0x00089d60
void Game::completePuzzle()
{
    removeChildByTag(0x4b, true);
    removeChildByTag(0x4c, true);
    if (_questButtonMenu)
        _questButtonMenu->setVisible(true);
    if (_actionButton)
        _actionButton->setVisible(true);

    for (Event* ev : _eventNodes)
    {
        if (ev->eventData().count("_boxID") && at(ev->eventData(), "_boxID").asInt() == _puzzleModeID)
            ev->removeChildByTag(0x4d, true);
    }
    _puzzleModeActive = false;
    _puzzleModeID     = 0;
}

// PORT: -[Game updateAgujaZ]  @ 0x00091db0
void Game::updateAgujaZ()
{
    for (Aguja* aguja : _agujas)
    {
        if (!isPointInsideScreen(aguja->getPosition()))
            continue;
        const float playerY = _player ? _player->getPosition().y : 0.0f;
        // FPToFixed truncates toward zero, then abs.
        int dy = static_cast<int>(playerY - aguja->getPosition().y);
        if (dy < 0)
            dy = -dy;
        if (static_cast<float>(dy) < 50.0f)
            aguja->updateWithPlayerPosition(_player ? _player->getPosition() : Vec2::ZERO);
    }
}

// PORT: -[Game checkForFloorSwitchesWithEvent:]  @ 0x00098cd0
void Game::checkForFloorSwitchesWithEvent(const ax::ValueVector& event0)
{
    // The generated parameter type is wrong: the original receives the switch Event* (it is
    // the target of a CCCallFuncN). The logic is translated in floorSwitchCheck() above; once
    // Game.h declares this as checkForFloorSwitchesWithEvent(Event* event), the body is:
    //     floorSwitchCheck(_eventNodes, event0);
    //     checkForBoxPuzzleCompletion();
    (void)event0;
    TODO_PORT();
}

// PORT: -[Game checkForBoxPuzzleCompletion]  @ 0x00098f38
void Game::checkForBoxPuzzleCompletion()
{
    const std::string key = nsformat("%d", _puzzleModeID);
    const int required    = at(asMap(at(GameData::sharedData()->boxPuzzleData(), key)), "_requiredSwitches").asInt();

    int got = 0;
    for (Event* ev : _eventNodes)
    {
        if (at(ev->eventData(), "_boxID").asInt() == _puzzleModeID && ev->tempGotPuzzleFloorSwitch())
            ++got;
    }
    if (required <= got)
    {
        const ax::Vector<Event*> events(_eventNodes);
        for (Event* ev : events)
        {
            if (at(ev->eventData(), "_trigger").asString() == "PUZZLE" &&
                at(ev->eventData(), "_puzzleID").asInt() == _puzzleModeID)
            {
                interpretEvent(ev);
                break;
            }
        }
    }
}

// PORT: -[Game boxTrackCollidesWith:]  @ 0x000991f4
bool Game::boxTrackCollidesWith(const ax::Rect& with0)
{
    // The box-track rectangles are kept in _collisions (see Collisions::build).
    for (const auto& r : _collisions.boxTrackRects())
    {
        if (r.intersectsRect(with0))
            return true;
    }
    return false;
}

// PORT: -[Game checkForAgujas]  @ 0x0009fcd8
void Game::checkForAgujas()
{
    _agujas.clear();
    _agujaCollisions.clear();

    auto* group = _map->map()->getObjectGroup("AGUJAS");
    if (!group)
        return;
    for (const auto& obj : group->getObjects())
    {
        const auto& o     = obj.asValueMap();
        const float x     = at(o, "x").asFloat();
        const float y     = at(o, "y").asFloat();
        const std::string type = at(o, "_type").asString();
        if (type == "SPRITE")
        {
            auto* aguja = mm::create<Aguja>([&](Aguja* a) {
                return initAguja(a, at(o, "_file").asString(), at(o, "_axis").asString(), at(o, "_id").asInt());
            });
            if (!aguja)
                continue;
            // The original halved the TMX pixels (x / 64 * 32) and added half a tile; Axmol
            // already gives points.
            aguja->setPosition(Vec2(x + 16.0f, y + 16.0f));
            _interactiveLayer->addChild(aguja, -1);
            _agujas.pushBack(aguja);
        }
        else if (type == "COLLISION")
        {
            // [rect, id] pairs; the rect is stored as {"x","y","width","height"}.
            ax::ValueVector pair;
            pair.push_back(valueFromRect(Rect(x, y, at(o, "width").asFloat(), at(o, "height").asFloat())));
            pair.push_back(ax::Value(at(o, "_id").asInt()));
            _agujaCollisions.push_back(ax::Value(std::move(pair)));
        }
    }
    schedule([this](float) { updateAgujaLowering(); }, 0.1f, "updateAgujaLowering");
}

// PORT: -[Game updateAgujaLowering]  @ 0x000a01d8
void Game::updateAgujaLowering()
{
    for (Aguja* aguja : _agujas)
    {
        Vec2 ref = aguja->getPosition();
        // Quirk kept: the half-width is read from the aguja's own sprite.
        const float halfW = aguja->sprite() ? aguja->sprite()->getContentSize().width * 0.5f : 0.0f;
        if (aguja->myAxis() == "Right")
            ref.x -= halfW;
        else if (aguja->myAxis() == "Left")
            ref.x += halfW;
        const Vec2 playerPos = _player ? _player->getPosition() : Vec2::ZERO;
        if (playerPos.distance(ref) > 45.0f)
            aguja->lower();
    }
}

// PORT: -[Game checkLavaBubbles]  @ 0x000a1b58
void Game::checkLavaBubbles()
{
    auto* group = _map->map()->getObjectGroup("LAVABUBBLES");
    if (!group)
        return;
    auto* cache = SpriteFrameCache::getInstance();
    cache->addSpriteFramesWithFile("LavaBubble.plist");
    auto* batch = SpriteBatchNode::create("LavaBubble.png");
    batch->setPosition(Vec2::ZERO);
    _interactiveLayer->addChild(batch, -5);

    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 6; ++i)
        frames.pushBack(cache->getSpriteFrameByName(nsformat("LavaBubble%d.png", i)));

    for (const auto& obj : group->getObjects())
    {
        const auto& o = obj.asValueMap();
        // (x / 64 * 32 + 16) in the original, i.e. points + half a tile (iPhone layout: scale 1).
        const float px = at(o, "x").asFloat() + 16.0f;
        const float py = at(o, "y").asFloat() + 16.0f;

        auto* first = cache->getSpriteFrameByName("LavaBubble1.png");
        Rect rect   = first ? first->getRect() : Rect::ZERO;
        auto* bubble = Sprite::createWithTexture(batch->getTexture(), rect);
        bubble->setPosition(Vec2(px, py));
        batch->addChild(bubble, 0);

        uint32_t r1 = randomUniform(0xffffffffu);
        uint32_t r2 = randomUniform(0xffffffffu);
        uint32_t r3 = randomUniform(0xffffffffu);
        randomUniform(0xffffffffu);  // a fourth arc4random() whose result is unused
        bubble->setOpacity(0);

        auto* animate = Animate::create(Animation::createWithSpriteFrames(frames, 0.08f));
        auto* fadeIn  = FadeIn::create(0.001f);
        auto* fadeOut = FadeOut::create(0.001f);
        const float wait = static_cast<float>(static_cast<double>(r1 % 6) * 0.05 + 0.7 +
                                              static_cast<double>(r2 % 6) * 0.06 + static_cast<double>(r3 % 6) * 0.06);
        auto* delay = DelayTime::create(wait);
        // The lifted code drops the Sequence arguments; fade in, animate, fade out, wait.
        bubble->runAction(RepeatForever::create(Sequence::create(fadeIn, animate, fadeOut, delay, nullptr)));
    }
}

// PORT: -[Game confirmationBoxReported]  @ 0x000a4498
void Game::confirmationBoxReported()
{
    if (_actionButton)
        _actionButton->setVisible(true);
    _usingConfirmationBox     = false;
    _lastConfirmationBoxAnswer = GameData::sharedData()->lastConfirmationBoxAnswer();
    _thereWasAConfirmationBox = true;
    schedule([this](float) { thereWasNoConfirmationBox(); }, 1.5f, "thereWasNoConfirmationBox");

    if (_dialogManager && _dialogManager->isActive())
    {
        closeMessageBox();
        if (_movieMode)
        {
            if (_actionButton)
                _actionButton->setVisible(false);
            return;
        }
    }
    else if (_eventAfterConfirmation)
    {
        interpretEvent(_eventAfterConfirmation);
        if (_actionButton)
            _actionButton->setVisible(false);
        _eventAfterConfirmation = nullptr;
    }
}

// PORT: -[Game closeMessageBox]  @ 0x000a4e08
void Game::closeMessageBox()
{
    if (_usingConfirmationBox)
        return;
    if (!_dialogManager || !_dialogManager->isActive())
        return;
    removeBubble();
    _dialogManager->clearExistingDialogs();
    if (!_movieMode)
    {
        // Members that ObjC would message as nil (or that aren't nodes in the port) are skipped.
        auto show = [](auto* o) {
            if (auto* n = dynamic_cast<ax::Node*>(o))
                n->setVisible(true);
        };
        show(_vehicleMenu);
        show(_actionButton);
        show(_keyItems);
        show(_backpackButton);
        show(_microDexButton);
        show(_newQuestButton);
        show(_eagleMap);
        show(_currencyView);
    }
    if (!_tempEventToRunAfterDialog)
    {
        auto* ev = dynamic_cast<Event*>(eventCollidesWith(_player ? _player->getFrontRect() : Rect::ZERO));
        if (ev && at(ev->eventData(), "_trigger").asString() == "ACTION")
        {
            if ((_canInteract || !_playerRunning) && _canTalkToEvent)
            {
                interpretEvent(ev);
                _canInteract = true;
                return;
            }
        }
    }
    else
    {
        interpretEvent(_tempEventToRunAfterDialog);
    }
    _canInteract = true;
}

// PORT: -[Game createBalanceObjects]  @ 0x000a5afc
void Game::createBalanceObjects()
{
    // Empty in the original.
}

// PORT: -[Game beginBalanceSequence]  @ 0x000a5b00
void Game::beginBalanceSequence()
{
    // Empty in the original.
}

// PORT: -[Game closestBalanceStartPoint]  @ 0x000a5b04
ax::Object* Game::closestBalanceStartPoint()
{
    return nullptr;  // the original is a stub returning nil
}

// PORT: -[Game closestBalanceEndPoint]  @ 0x000a5b08
ax::Object* Game::closestBalanceEndPoint()
{
    return nullptr;  // the original is a stub returning nil
}

// PORT: -[Game balanceAxis]  @ 0x000a5b0c
ax::Object* Game::balanceAxis()
{
    return nullptr;  // the original is a stub returning nil
}

// PORT: -[Game updateBalanceLogic]  @ 0x000a5b10
void Game::updateBalanceLogic()
{
    // Empty in the original.
}

// PORT: -[Game balanceRectForDirection:]  @ 0x000a5b14
ax::Rect Game::balanceRectForDirection(const std::string& direction0)
{
    (void)direction0;
    // The original is a stub that returns uninitialised stack memory.
    return Rect::ZERO;
}

// PORT: -[Game playerBalanceWalk]  @ 0x000a5b28
void Game::playerBalanceWalk()
{
    // Empty in the original.
}

// PORT: -[Game balanceDirectionChosen:]  @ 0x000a5b2c
void Game::balanceDirectionChosen(const std::string& chosen0)
{
    (void)chosen0;
    // Empty in the original.
}

// PORT: -[Game balanceJumpByPointToEnd:]  @ 0x000a5b34
ax::Vec2 Game::balanceJumpByPointToEnd(ax::Object* end0)
{
    (void)end0;
    // The original is a stub that returns an unset struct.
    return Vec2::ZERO;
}

// PORT: -[Game balancePlayerFallOfType:]  @ 0x000a5b38
void Game::balancePlayerFallOfType(int type0)
{
    (void)type0;
    // Empty in the original.
}

// PORT: -[Game repositionPlayerAtBalanceCheckPoint]  @ 0x000a5fec
void Game::repositionPlayerAtBalanceCheckPoint()
{
    unschedule("repositionPlayerAtBalanceCheckPoint");
    if (!_player)
        return;
    _player->runAction(MoveTo::create(0.25f, _balanceCheckPoint));
    if (_pet)
    {
        _pet->setPosition(_balanceCheckPoint);
        _queuedPetSteps.clear();
        loadQueuedPetSteps();
    }
    _player->setRotation(0.0f);
    _player->setScale(1.0f);
    if (_player->sprite())
    {
        _player->sprite()->playAnimationAndForced("Idle", true);
        _player->sprite()->changeDirection("down");
    }
    perfectCamera();
}

// PORT: -[Game recoverFromBalanceSequence]  @ 0x000a6178
void Game::recoverFromBalanceSequence()
{
    unschedule("recoverFromBalanceSequence");
    _balanceMode            = false;
    _choosingBalanceDirection = false;
    _balanceLost            = false;
    _balanceWind            = 0.0f;
    _balanceCheckPoint      = Vec2::ZERO;
    showInterface();
}

// PORT: -[Game loseBalanceMode]  @ 0x000a6210
void Game::loseBalanceMode()
{
    unschedule("spawnBalanceWind");
    unschedule("updateBalanceLogic");
    fadeOut();
    schedule([this](float) { repositionPlayerAtBalanceCheckPoint(); }, 1.2f, "repositionPlayerAtBalanceCheckPoint");
    schedule([this](float) { fadeIn(); }, 1.7f, "fadeIn");
    schedule([this](float) { recoverFromBalanceSequence(); }, 2.5f, "recoverFromBalanceSequence");
}

// PORT: -[Game unlockBalanceAcceleration]  @ 0x000a62c0
void Game::unlockBalanceAcceleration()
{
    unschedule("unlockBalanceAcceleration");
    _balanceAccelerometerLocked = false;
    _balanceWind                = 0.0f;
    _ax                         = 0.0f;
    _ay                         = 0.0f;
    _balanceControl             = 0.0f;
}

// PORT: -[Game createFloorCracks]  @ 0x000a6330
void Game::createFloorCracks()
{
    auto* group = _map->map()->getObjectGroup("CRACKS");
    floorCracksStore().clear();
    if (group)
    {
        schedule([this](float) { updateFloorCrackLogic(); }, 0.025f, "updateFloorCrackLogic");
        SpriteFrameCache::getInstance()->addSpriteFramesWithFile("FloorCracksTexture.plist");
        auto* batch = SpriteBatchNode::create("FloorCracksTexture.png");
        batch->setPosition(Vec2::ZERO);

        int index = 0;
        for (const auto& obj : group->getObjects())
        {
            const auto& o = obj.asValueMap();
            auto* crack   = Sprite::createWithSpriteFrameName(at(o, "_file").asString());
            if (!crack)
            {
                ++index;
                continue;
            }
            const float x = at(o, "x").asFloat();
            const float y = at(o, "y").asFloat();
            // Object x/y are the bottom-left corner; the sprite is centred (Axmol already
            // gives points, the original scaled the TMX pixels by 0.5).
            crack->setPosition(Vec2(x + crack->getContentSize().width * 0.5f, y + crack->getContentSize().height * 0.5f));
            crack->setTag(10 + index);
            batch->addChild(crack, 0);
            floorCracksStore().pushBack(crack);
            // extraTag: index into the CRACKS group, or -100 when the crack has no "_event".
            setExtraTagOf(crack, o.count("_event") ? index : -100);
            ++index;
        }
        _interactiveLayer->addChild(batch, -100);
    }
    loadCrackCheckpoints();
}

// PORT: -[Game updateFloorCrackLogic]  @ 0x000a69a8
void Game::updateFloorCrackLogic()
{
    if (_fallingFromFloorCrack)
        return;
    const int tag = playerOnWhatCrack();
    if (tag == 0)
    {
        _floorCrackFallScheduled = false;
        unschedule("breakCurrentFloorCrack");
        _lastFloorCrackTag = 0;
        return;
    }
    auto scheduleBreak = [this] {
        schedule([this](float) { breakCurrentFloorCrack(); }, 1.1f, "breakCurrentFloorCrack");
    };
    if (tag != _lastFloorCrackTag)
    {
        unschedule("breakCurrentFloorCrack");
        _floorCrackFallScheduled = true;
        scheduleBreak();
        _lastFloorCrackTag = tag;
        return;
    }
    if (!_floorCrackFallScheduled)
    {
        _floorCrackFallScheduled = true;
        scheduleBreak();
    }
    if (GameData::sharedData()->canVibrate())
        Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
    if (_player)
        _player->setPosition(Vec2(_player->getPosition().x + _nextCrackVibrationValue, _player->getPosition().y));
    // iPhone layout: scale 1.
    const float scale = 1.0f;
    if (!_crackVibrationRight)
    {
        _nextCrackVibrationValue = static_cast<float>(scale * -3.6);
        _crackVibrationRight     = true;
    }
    else
    {
        _nextCrackVibrationValue = static_cast<float>(scale * 3.6);
        _crackVibrationRight     = false;
    }
    _lastFloorCrackTag = tag;
}

// PORT: -[Game playerOnWhatCrack]  @ 0x000a6c38
int Game::playerOnWhatCrack()
{
    // iPhone layout (usingIPad is always false in the port): every size below has scale 1.
    const Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
    const Rect playerRect(p.x - 12.0f, p.y - 20.0f, 24.0f, 20.0f);
    int found = 0;
    // No early exit in the original: the last crack that overlaps wins.
    for (ax::Sprite* crack : floorCracksStore())
    {
        const Vec2 c = crack->getPosition();
        const Rect crackRect(c.x - 5.0f, c.y - 5.0f, 10.0f, 10.0f);
        if (playerRect.intersectsRect(crackRect))
            found = crack->getTag();
    }
    return found;
}

// PORT: -[Game breakCurrentFloorCrack]  @ 0x000a6ed0
void Game::breakCurrentFloorCrack()
{
    const int tag = playerOnWhatCrack();
    // The original keeps the last sprite it looked at when none matches.
    ax::Sprite* crack = nullptr;
    for (ax::Sprite* s : floorCracksStore())
    {
        crack = s;
        if (s->getTag() == tag)
        {
            if (auto* hole = Sprite::createWithSpriteFrameName("FloorHole1.png"))
                s->setTextureRect(hole->getTextureRect());
            break;
        }
    }
    AXLOGD("Floor crack fall!!");
    if (_player)
    {
        _player->runAction(ScaleTo::create(0.15f, 0.01f));
        _player->runAction(MoveBy::create(0.1f, Vec2(0.0f, -7.0f)));
    }
    if (_pet && _pet->sprite() && _pet->sprite()->sprite())
        _pet->sprite()->sprite()->runAction(FadeOut::create(0.1f));
    unschedule("breakCurrentFloorCrack");
    _lastFloorCrackTag       = 0;
    _floorCrackFallScheduled = false;
    _fallingFromFloorCrack   = true;
    schedule([this](float) { fadeOut(); }, 0.7f, "fadeOut");

    const int extra = extraTagOf(crack);
    if (extra == -100)
    {
        schedule([this](float) { repositionPlayerAtBalanceCheckPoint(); }, 2.0f, "repositionPlayerAtBalanceCheckPoint");
        schedule([this](float) { resetAllFloorCracks(); }, 2.0f, "resetAllFloorCracks");
        schedule([this](float) { recoverFromFloorCrackFall(); }, 3.3f, "recoverFromFloorCrackFall");
        schedule([this](float) { fadeIn(); }, 3.0f, "fadeIn");
        return;
    }

    // The crack leads to another map: its "_event" names an action list whose first entry is a Transfer.
    auto* group = _map->map()->getObjectGroup("CRACKS");
    if (!group)
        return;
    const auto& objects = group->getObjects();
    if (extra < 0 || static_cast<size_t>(extra) >= objects.size())
        return;
    const std::string eventName = at(asMap(at(objects, extra)), "_event").asString();
    const auto& actions         = asList(at(GameData::sharedData()->actionsData(), eventName));
    const auto& action          = asMap(at(actions, 0));
    const std::string name      = at(action, "Name").asString();
    const Vec2 position         = dottedPoint(at(action, "Position").asString());
    const std::string direction = at(action, "Direction").asString();
    Vec2 extraPos               = Vec2::ZERO;
    if (!at(action, "Extra").isNull())
        extraPos = dottedPoint(at(action, "Extra").asString());
    GameData::sharedData()->setExtraPostion(extraPos);
    transferToMapWithPositionAndDirection(name, position, direction);
}

// PORT: -[Game recoverFromFloorCrackFall]  @ 0x000a74b0
void Game::recoverFromFloorCrackFall()
{
    unschedule("recoverFromFloorCrackFall");
    _fallingFromFloorCrack = false;
    updateGrassZ();
    if (_pet && _pet->sprite() && _pet->sprite()->sprite())
        _pet->sprite()->sprite()->setOpacity(255);
}

// PORT: -[Game resetAllFloorCracks]  @ 0x000a7548
void Game::resetAllFloorCracks()
{
    unschedule("resetAllFloorCracks");
    auto* proto = Sprite::createWithSpriteFrameName("FloorCrack1.png");
    const Rect rect = proto ? proto->getTextureRect() : Rect::ZERO;
    for (ax::Sprite* crack : floorCracksStore())
        crack->setTextureRect(rect);
}

// PORT: -[Game playerFloorCrackFall]  @ 0x000a7864
void Game::playerFloorCrackFall()
{
    // Empty in the original.
}

// PORT: -[Game checkForCrackCheckpoints]  @ 0x000a7878
void Game::checkForCrackCheckpoints()
{
    // iPhone layout: a 100x100 box centred on the player.
    const Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
    const Rect box(p.x - 50.0f, p.y - 50.0f, 100.0f, 100.0f);
    // Each checkpoint is a {"x","y"} map (NSValue valueWithCGPoint: in the original).
    for (const auto& v : _crackCheckpoints)
    {
        const Vec2 pt = pointFromValue(v);
        if (box.containsPoint(pt))
        {
            _balanceCheckPoint = pt;
            AXLOGD("Registered checkpoint: ({:.0f},{:.0f})", pt.x, pt.y);
            break;
        }
    }
}

// PORT: -[Game spawnBalanceWind]  @ 0x000a9cf0
void Game::spawnBalanceWind()
{
    if (!_balanceMode)
    {
        unschedule("spawnBalanceWind");
        return;
    }
    // -[Game balanceAxis] is a stub that returns nil in the original, so this comparison with
    // @"Horizontal" is always false and the wind is never spawned. Kept for fidelity.
    const bool horizontal = false;
    if (!horizontal)
        return;

    auto* cache = SpriteFrameCache::getInstance();
    cache->addSpriteFramesWithFile("WindA.plist");
    Vector<SpriteFrame*> frames;
    for (int i = 1; i != 8; ++i)
        frames.pushBack(cache->getSpriteFrameByName(nsformat("WindA%d.png", i)));
    auto* animate = Animate::create(Animation::createWithSpriteFrames(frames, 0.1f));

    auto* wind = Sprite::createWithSpriteFrameName("WindA1.png");
    wind->setPosition(Vec2(240.0f, static_cast<float>(randomUniform(0x140))));
    auto* fadeIn  = FadeTo::create(0.01f, 255);
    auto* fadeOut = FadeTo::create(0.01f, 0);
    auto* delay   = DelayTime::create(static_cast<float>(static_cast<double>(randomUniform(7)) * 0.13 + 1.1));
    auto* kill    = CallFuncN::create([this](Node* n) { killSprite(n); });
    // The lifted code drops the Sequence arguments (dead code, see above).
    wind->runAction(Sequence::create(fadeIn, animate, delay, fadeOut, kill, nullptr));
    addChild(wind, 100);
    if (_balanceWind > 0.0f)
        wind->setFlippedX(true);
}

// PORT: -[Game rockExplosionAt:]  @ 0x000ab758
void Game::rockExplosionAt(const ax::Vec2& at0)
{
    // iPhone layout (usingIPad is false in the port).
    auto* rock1 = Sprite::create("MineraliaRock1.png");
    auto* rock2 = Sprite::create("MineraliaRock2.png");
    auto* rock3 = Sprite::create("MineraliaRock3.png");
    rock1->setPosition(at0);
    rock2->setPosition(Vec2(at0.x - 30.0f, at0.y - 30.0f));
    rock3->setPosition(Vec2(at0.x + 25.0f, at0.y - 30.0f));

    auto kill = [this] { return CallFuncN::create([this](Node* n) { killSprite(n); }); };
    rock1->runAction(Sequence::create(JumpBy::create(0.5f, Vec2(25.0f, -25.0f), 35.0f, 1), kill(), nullptr));
    rock2->runAction(Sequence::create(JumpBy::create(0.5f, Vec2(-35.0f, -20.0f), 25.0f, 2), kill(), nullptr));
    rock3->runAction(Sequence::create(JumpBy::create(0.5f, Vec2(25.0f, -30.0f), 30.0f, 2), kill(), nullptr));
    rock1->runAction(Sequence::create(DelayTime::create(0.35f), FadeOut::create(0.15f), nullptr));
    rock2->runAction(Sequence::create(DelayTime::create(0.35f), FadeOut::create(0.15f), nullptr));
    rock3->runAction(Sequence::create(DelayTime::create(0.35f), FadeOut::create(0.15f), nullptr));
    _interactiveLayer->addChild(rock1, 100);
    _interactiveLayer->addChild(rock2, 100);
    _interactiveLayer->addChild(rock3, 100);
}

// PORT: -[Game shouldShowCanisterTracker]  @ 0x000af090
bool Game::shouldShowCanisterTracker()
{
    if (_usingCanisterSystem && _canisterTracker)
    {
        // iPhone layout: sizes with scale 1.
        const Vec2 p = _player ? _player->getPosition() : Vec2::ZERO;
        const Rect playerRect(p.x - 9.0f, p.y - 35.0f, 18.0f, 20.0f);
        for (Grass* grass : _grasses)
        {
            const Vec2 g = grass->getPosition();
            const Rect grassRect(g.x - 20.0f, g.y - 20.0f, 40.0f, 40.0f);
            if (playerRect.intersectsRect(grassRect))
                return true;
        }
    }
    return false;
}

// PORT: -[Game hitRockSplashAt:]  @ 0x000af32c
void Game::hitRockSplashAt(const ax::Vec2& at0)
{
    auto kill = [this] { return CallFuncN::create([this](Node* n) { killSprite(n); }); };
    auto* splash = Sprite::create("HitRockSplash.png");
    splash->setPosition(at0);
    _interactiveLayer->addChild(splash, 1);
    splash->setScale(0.01f);
    splash->runAction(Sequence::create(FadeOut::create(0.7f), kill(), nullptr));
    splash->runAction(ScaleTo::create(0.6f, 1.3f));

    // iPhone layout (usingIPad is false in the port): scale 1.
    for (int i = 0; i < 4; ++i)
    {
        auto* rock = Sprite::create(nsformat("MineraliaRock%d.png", static_cast<int>(randomUniform(3)) + 1));
        rock->setPosition(at0);
        _interactiveLayer->addChild(rock, 1);
        const float dx     = static_cast<float>(static_cast<int>(randomUniform(0x8c)) - 0x46);
        const float height = static_cast<float>(randomUniform(0x14) + 0x19);
        rock->runAction(JumpBy::create(0.5f, Vec2(dx, -25.0f), height, 1));
        rock->runAction(Sequence::create(FadeOut::create(0.6f), kill(), nullptr));
        rock->runAction(RotateBy::create(0.5f, randomUniform(2) == 0 ? 360.0f : -360.0f));
        rock->setScale(0.35f);
    }
}

// PORT: -[Game finishHitRock]  @ 0x000af66c
void Game::finishHitRock()
{
    if (!_hitRockLayer)
        return;
    schedule([this](float) { destroyHitRockLayer(); }, 1.0f, "destroyHitRockLayer");
}

// PORT: -[Game destroyHitRockLayer]  @ 0x000af6a0
void Game::destroyHitRockLayer()
{
    unschedule("destroyHitRockLayer");
    if (!_hitRockLayer)
        return;
    _hitRockLayer->removeFromParentAndCleanup(true);
    if (_eventAfterBattle)
        interpretEvent(_eventAfterBattle);
}

}  // namespace mm
