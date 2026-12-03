// Event-script action handlers, group "Movement" (movement / camera / transfers).
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/Event.h"
#include "game/FastTravel.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/IntroToGame.h"
#include "game/Player.h"
#include "game/Seaman.h"
#include "game/SpriteCharacter.h"
#include "game/Sunburst.h"

using namespace ax;

namespace mm
{
namespace
{
// First event whose "_actions" name equals `name` exactly (the original compares without
// lowercasing in JumpBy, NinjaUp/Down, SetEventCollision and BlinkingEvent).
Event* findEventExact(const ax::Vector<Event*>& events, const std::string& name)
{
    for (Event* e : events)
    {
        if (at(e->eventData(), "_actions").asString() == name)
            return e;
    }
    return nullptr;
}

// "a,b" -> (a, b) as ints converted to floats ([[s componentsSeparatedByString:@","] intValue]).
// The lifted code shows @"." here, but that label is shared by 17 one-character strings
// (tools/re/lift.py lists only six). The game data is all "x,y", so the separator is ",".
ax::Vec2 pointFromDotted(const std::string& s)
{
    const std::vector<std::string> parts = split(s, ",");
    // (objectAtIndex: raises when out of range in the original; 0 here)
    const int x = parts.size() > 0 ? ax::Value(parts[0]).asInt() : 0;
    const int y = parts.size() > 1 ? ax::Value(parts[1]).asInt() : 0;
    return ax::Vec2(static_cast<float>(x), static_cast<float>(y));
}

// Children of an event's Sunburst base (the original enumerates [[[event sun] getBase] children]).
ax::Vector<ax::Node*> sunChildren(Event* e)
{
    ax::Vector<ax::Node*> out;
    if (!e->sun())
        return out;
    if (auto* base = dynamic_cast<ax::Node*>(e->sun()->getBase()))
        out = base->getChildren();
    return out;
}

// Shared by FadeOutEvent / FadeInEvent: fade the "npc" sprite, or the event's own sprite.
void fadeEventSprite(Event* e, float duration, GLubyte opacity)
{
    ax::Sprite* target = nullptr;
    if (e->npc())
        target = e->npc()->sprite();
    else if (e->sprite())
        target = e->sprite();
    else
        return;
    if (target)
        target->runAction(ax::FadeTo::create(duration, opacity));
}
}  // namespace

// PORT-ACTION: JumpBy
// Original branch: ie.m lines 1871-1977.
// Shared tails jumped to: LAB_0007dfba (line 1956).
// Catalogue: 160 uses; keys: Duration (160), Height (160), Jumps (160), Position (160), Target (160), Conditions (6), NoSound (4).
EventActions::Flow EventActions::JumpBy(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = at(action, "Target").asString();
    ax::Vec2 position        = pointFromDotted(at(action, "Position").asString());
    int height               = at(action, "Height").asInt();
    GameData* gd             = GameData::sharedData();
    if (gd->ipad())  // x2 on iPad
    {
        height *= 2;
        position = position * 2.0f;
    }
    const int jumps      = at(action, "Jumps").asInt();
    const float duration = at(action, "Duration").asFloat();
    auto* jump           = ax::JumpBy::create(duration, position, static_cast<float>(height), jumps);
    jump->setTag(2000);

    if (lowercase(target) == "player")
    {
        if (game._player)
            game._player->runAction(jump);
    }
    else if (Event* e = findEventExact(game._eventNodes, target))
    {
        e->runAction(jump);
    }
    // (no matching event: nothing runs, the sound still plays)

    const ax::Value& noSound = at(action, "NoSound");
    if (!noSound.isNull() && boolValue(noSound))
        return Flow::Continue;
    Audio::shared().playEffect("JumpSound.wav");
    return Flow::Continue;
}

// PORT-ACTION: NinjaUp
// Original branch: ie.m lines 1981-2063.
// Shared tails jumped to: LAB_0007be76 (line 1973), LAB_00080822 (line 3181).
// Catalogue: 9 uses; keys: Target (9).
EventActions::Flow EventActions::NinjaUp(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = at(action, "Target").asString();
    auto* squash             = ax::ScaleTo::create(0.1f, 0.07f, 1.0f);
    auto* delay              = ax::DelayTime::create(0.08f);
    const float rise         = game._usingIPad ? 800.0f : 400.0f;
    auto* move               = ax::MoveBy::create(0.55f, ax::Vec2(0.0f, rise));
    auto* seq                = ax::Sequence::create(squash, delay, move, nullptr);

    if (lowercase(target) == "player")
    {
        if (game._player)
            game._player->runAction(seq);
        return Flow::Continue;
    }
    if (Event* e = findEventExact(game._eventNodes, target))
    {
        e->runAction(seq);
        const ax::Value& smoke = at(action, "Smoke");
        if (smoke.isNull() || !boolValue(smoke))
            return Flow::Continue;
        game.spawnSmokeAt(e->getPosition());  // LAB_00080822
    }
    return Flow::Continue;
}

// PORT-ACTION: NinjaDown
// Original branch: ie.m lines 2067-2179.
// Shared tails jumped to: LAB_0007be76 (line 1973), LAB_0007e2dc (line 2150), LAB_0007e5c8 (line 2176).
// Catalogue: 3 uses; keys: Target (3).
EventActions::Flow EventActions::NinjaDown(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = at(action, "Target").asString();
    const float drop         = game._usingIPad ? -800.0f : -400.0f;
    auto* move               = ax::MoveBy::create(0.28f, ax::Vec2(0.0f, drop));
    auto* delay              = ax::DelayTime::create(0.08f);
    auto* stretch            = ax::ScaleTo::create(0.07f, 1.0f, 1.0f);
    auto* seq                = ax::Sequence::create(move, delay, stretch, nullptr);
    // Data constants at 0x7f284 / 0x7f288: 400.0 / 800.0 (start the fall that high above).
    const float lift = game._usingIPad ? 800.0f : 400.0f;

    if (lowercase(target) == "player")
    {
        if (game._player)
        {
            const ax::Vec2 p = game._player->getPosition();
            game._player->setPosition(ax::Vec2(p.x, p.y + lift));
            game._player->setScaleX(0.07f);
            game._player->runAction(seq);
        }
        return Flow::Continue;
    }
    if (Event* e = findEventExact(game._eventNodes, target))
    {
        const ax::Vec2 p = e->getPosition();
        e->setPosition(ax::Vec2(p.x, p.y + lift));
        e->setScaleX(0.07f);
        e->runAction(seq);
    }
    return Flow::Continue;
}

// PORT-ACTION: SetEventCollision
// Original branch: ie.m lines 2183-2224.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::SetEventCollision(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (Event* e = findEventExact(game._eventNodes, at(action, "Name").asString()))
        e->eventData()["_collision"] = at(action, "Value");
    return Flow::Continue;
}

// PORT-ACTION: AdjustCamera
// Original branch: ie.m lines 2228-2232.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 2 uses; keys: none.
EventActions::Flow EventActions::AdjustCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.perfectCamera();
    return Flow::Continue;
}

// PORT-ACTION: LockCamera
// Original branch: ie.m lines 2236-2240.
// Shared tails jumped to: LAB_00083b62 (line 3983).
// Catalogue: 2 uses; keys: none.
EventActions::Flow EventActions::LockCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._cameraLocked = true;
    return Flow::Continue;
}

// PORT-ACTION: UnlockCamera
// Original branch: ie.m lines 2244-2250.
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::UnlockCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._cameraLocked = false;
    return Flow::Continue;
}

// PORT-ACTION: CameraOffset
// Original branch: ie.m lines 1404-1422.
// Shared tails jumped to: LAB_0007c282 (line 4810).
// Catalogue: 4 uses; keys: X (4), Y (4).
EventActions::Flow EventActions::CameraOffset(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const int x        = at(action, "X").asInt();
    const int y        = at(action, "Y").asInt();
    game._cameraOffset = ax::Vec2(static_cast<float>(x), static_cast<float>(y));
    game.perfectCamera();
    return Flow::Continue;
}

// PORT-ACTION: ModifyEventPosition
// Original branch: ie.m Type check at line 4434 (negated if); branch body lines 5740-5822.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 107 uses; keys: Duration (107), Target (107), X (107), Y (107), AutoDirection (13), AutoRun (13), AutoWalk (13), Conditions (5).
EventActions::Flow EventActions::ModifyEventPosition(Game& game, Event* event, const ax::ValueMap& action)
{
    float x = at(action, "X").asFloat();
    float y = at(action, "Y").asFloat();
    if (GameData::sharedData()->ipad())  // conditional lost by Ghidra (as in ModifyPlayerPosition)
    {
        y = y + y;
        x = x + x;
    }
    const float duration     = at(action, "Duration").asFloat();
    const std::string target = lowercase(at(action, "Target").asString());
    if (target == "self")
    {
        event->stopAllActions();
        event->runAction(ax::MoveBy::create(duration, ax::Vec2(x, y)));
        return Flow::Continue;
    }
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
        {
            e->stopAllActions();
            e->runAction(ax::MoveBy::create(duration, ax::Vec2(x, y)));
        }
    }
    // AutoWalk / AutoDirection / AutoRun (13 uses each) aren't read by this branch.
    return Flow::Continue;
}

// PORT-ACTION: Direction
// Original branch: ie.m lines 5028-5047.
// Shared tails jumped to: LAB_00086fa6 (line 2518).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
// Note: Value "Player" means the opposite of the player direction (lines 5033-5047).
EventActions::Flow EventActions::Direction(Game& game, Event* event, const ax::ValueMap& action)
{
    std::string dir;
    if (at(action, "Value").asString() == "Player")
        dir = game._player ? game._player->getOppositeDirection() : std::string();
    else
        dir = at(action, "Value").asString();
    event->setNPCDirection(dir);
    return Flow::Continue;
}

// PORT-ACTION: Transfer
// Original branch: ie.m lines 5285-5387.
// Catalogue: 114 uses; keys: Direction (114), Name (114), Position (114), Extra (113), Conditions (53), Tunnel (5).
EventActions::Flow EventActions::Transfer(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game.hideInterface();
    if (game._player && game._player->sprite())
        game._player->sprite()->playAnimationAndForced("Idle", true);

    const std::string name      = at(action, "Name").asString();
    const ax::Vec2 position     = pointFromDotted(at(action, "Position").asString());
    const std::string direction = at(action, "Direction").asString();
    GameData* gd                = GameData::sharedData();

    // Quirk: without "Extra" the original passes uninitialised registers to setExtraPostion:
    // (never happens in the game data, 113 of 114 uses have it); (0, 0) here.
    ax::Vec2 extra = ax::Vec2::ZERO;
    const ax::Value& extraValue = at(action, "Extra");
    if (!extraValue.isNull())
        extra = pointFromDotted(extraValue.asString());
    gd->setExtraPostion(extra);

    const ax::Value& tunnel = at(action, "Tunnel");
    if (!tunnel.isNull() && boolValue(tunnel))
    {
        gd->setWillFightReVaithe(false);
        gd->setMapName(name);
        gd->setPlayerPosition(position);
        gd->setPlayerDirection(direction);
        ax::Director::getInstance()->replaceScene(IntroToGame::scene());
        return Flow::Stop;
    }
    game.transferToMapWithPositionAndDirection(name, position, direction);
    return Flow::Stop;
}

// PORT-ACTION: FastTravel
// Original branch: ie.m lines 1125-1150.
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::FastTravel(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    Audio::shared().playEffect("UI Open Menu.wav");
    game.savePlayerPosition();
    GameData::sharedData()->switches()["SelectingInitialMicromon"] = ax::Value("YES");
    ax::Director::getInstance()->pushScene(mm::FastTravel::scene());
    return Flow::Stop;
}

// PORT-ACTION: Seaman
// Original branch: ie.m lines 2286-2311.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 3 uses; keys: Conditions (3), Flipped (2).
EventActions::Flow EventActions::Seaman(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    auto* seaman = mm::create<mm::Seaman>();
    seaman->setTag(0x15b38);
    seaman->setPosition(ax::Vec2::ZERO);
    game.addChild(seaman, 9999999);
    const ax::Value& flipped = at(action, "Flipped");
    if (!flipped.isNull() && boolValue(flipped))
        seaman->setScaleX(-1.0f);
    return Flow::Continue;
}

// PORT-ACTION: Balance
// Original branch: ie.m lines 3865-3869.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Balance(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.beginBalanceSequence();
    return Flow::Continue;
}

// PORT-ACTION: Puzzle
// Original branch: ie.m lines 5262-5273.
// Shared tails jumped to: LAB_0007c282 (line 4810).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Puzzle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game._puzzleModeActive = true;
    game._puzzleModeID     = at(action, "ID").asInt();
    game.activatePuzzleMode();
    return Flow::Continue;
}

// PORT-ACTION: PuzzleComplete
// Original branch: ie.m lines 5277-5281.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::PuzzleComplete(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.completePuzzle();
    return Flow::Continue;
}

// PORT-ACTION: FrenzyRun
// Original branch: ie.m lines 1677-1681.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::FrenzyRun(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.startFrenzyRun();
    return Flow::Continue;
}

// PORT-ACTION: StopFrenzy
// Original branch: ie.m lines 1685-1689.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::StopFrenzy(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.stopFrenzyRun();
    return Flow::Continue;
}

// PORT-ACTION: BlinkingEvent
// Original branch: ie.m lines 1732-1770.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 11 uses; keys: Target (11).
EventActions::Flow EventActions::BlinkingEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (Event* e = findEventExact(game._eventNodes, at(action, "Target").asString()))
        e->runAction(ax::Blink::create(2.5f, 25));
    return Flow::Continue;
}

// PORT-ACTION: FadeOutEvent
// Original branch: ie.m lines 4439-4603.
// Shared tails jumped to: LAB_00084716 (line 4594), LAB_00084f3c (line 4569), LAB_00084fce (line 5775).
// Catalogue: 65 uses; keys: Duration (65), Target (65), Conditions (10).
EventActions::Flow EventActions::FadeOutEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    const float duration     = at(action, "Duration").asFloat();
    const std::string target = lowercase(at(action, "Target").asString());

    if (target == "player")
    {
        if (game._player && game._player->sprite() && game._player->sprite()->sprite())
            game._player->sprite()->sprite()->runAction(ax::FadeTo::create(duration, 0));
        return Flow::Continue;
    }
    if (target == "self")
    {
        // Neither npc nor sprite: nothing (the sun, if any, is not touched for "self").
        fadeEventSprite(event, duration, 0);
        return Flow::Continue;
    }

    const ax::Vector<Event*> events(game._eventNodes);
    // First the sun children of the matching events...
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
        {
            for (ax::Node* child : sunChildren(e))
                child->runAction(ax::FadeTo::create(duration, 0));
        }
    }
    // ...then their npc / own sprite.
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
            fadeEventSprite(e, duration, 0);
    }
    return Flow::Continue;
}

// PORT-ACTION: FadeInEvent
// Original branch: ie.m Type check at line 4607 (negated if); branch body lines 5534-5739.
// Shared tails jumped to: LAB_00084ac6 (line 5550), LAB_00084fce (line 5775), LAB_00085460 (line 5675).
// Catalogue: 90 uses; keys: Duration (90), Target (90), Conditions (3).
EventActions::Flow EventActions::FadeInEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    const float duration     = at(action, "Duration").asFloat();
    const std::string target = lowercase(at(action, "Target").asString());

    if (target == "player")
    {
        if (game._player && game._player->sprite() && game._player->sprite()->sprite())
            game._player->sprite()->sprite()->runAction(ax::FadeTo::create(duration, 255));
        return Flow::Continue;
    }
    if (target == "self")
    {
        if (event->npc())
        {
            if (event->npc()->sprite())
                event->npc()->sprite()->runAction(ax::FadeTo::create(duration, 255));
        }
        else if (event->sprite())
        {
            event->sprite()->runAction(ax::FadeTo::create(duration, 255));
            for (ax::Node* child : sunChildren(event))
                child->runAction(ax::FadeTo::create(duration, 255));
        }
        return Flow::Continue;
    }

    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
        {
            for (ax::Node* child : sunChildren(e))
                child->runAction(ax::FadeTo::create(duration, 255));
        }
    }
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
            fadeEventSprite(e, duration, 255);
    }
    return Flow::Continue;
}

// PORT-ACTION: ScaleVaithe
// Original branch: ie.m lines 4612-4682.
// Catalogue: 1 uses; keys: Target (1).
EventActions::Flow EventActions::ScaleVaithe(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // Quirk kept: "Duration" is read but unused, the effect always lasts 3.5 s.
    const std::string target = lowercase(at(action, "Target").asString());
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target && e->npc() && e->npc()->sprite())
        {
            ax::Sprite* s = e->npc()->sprite();
            s->runAction(ax::ScaleTo::create(3.5f, 0.1f));
            s->runAction(ax::FadeOut::create(3.5f));
            s->runAction(ax::MoveBy::create(3.5f, ax::Vec2(0.0f, 70.0f)));
        }
    }
    return Flow::Continue;
}

}  // namespace mm
