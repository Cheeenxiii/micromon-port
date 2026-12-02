// Event-script action handlers, group "Movement" (stubs).
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT-ACTION: JumpBy
// Original branch: ie.m lines 1871-1977.
// Shared tails jumped to: LAB_0007dfba (line 1956).
// Catalogue: 160 uses; keys: Duration (160), Height (160), Jumps (160), Position (160), Target (160), Conditions (6), NoSound (4).
EventActions::Flow EventActions::JumpBy(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: NinjaUp
// Original branch: ie.m lines 1981-2063.
// Shared tails jumped to: LAB_0007be76 (line 1973), LAB_00080822 (line 3181).
// Catalogue: 9 uses; keys: Target (9).
EventActions::Flow EventActions::NinjaUp(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: NinjaDown
// Original branch: ie.m lines 2067-2179.
// Shared tails jumped to: LAB_0007be76 (line 1973), LAB_0007e2dc (line 2150), LAB_0007e5c8 (line 2176).
// Catalogue: 3 uses; keys: Target (3).
EventActions::Flow EventActions::NinjaDown(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: SetEventCollision
// Original branch: ie.m lines 2183-2224.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::SetEventCollision(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: AdjustCamera
// Original branch: ie.m lines 2228-2232.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 2 uses; keys: none.
EventActions::Flow EventActions::AdjustCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: LockCamera
// Original branch: ie.m lines 2236-2240.
// Shared tails jumped to: LAB_00083b62 (line 3983).
// Catalogue: 2 uses; keys: none.
EventActions::Flow EventActions::LockCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: UnlockCamera
// Original branch: ie.m lines 2244-2250.
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::UnlockCamera(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: CameraOffset
// Original branch: ie.m lines 1404-1422.
// Shared tails jumped to: LAB_0007c282 (line 4810).
// Catalogue: 4 uses; keys: X (4), Y (4).
EventActions::Flow EventActions::CameraOffset(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: ModifyEventPosition
// Original branch: ie.m Type check at line 4434 (negated if); branch body lines 5740-5822.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 107 uses; keys: Duration (107), Target (107), X (107), Y (107), AutoDirection (13), AutoRun (13), AutoWalk (13), Conditions (5).
EventActions::Flow EventActions::ModifyEventPosition(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Direction
// Original branch: ie.m lines 5028-5047.
// Shared tails jumped to: LAB_00086fa6 (line 2518).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
// Note: Value "Player" means the opposite of the player direction (lines 5033-5047).
EventActions::Flow EventActions::Direction(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Transfer
// Original branch: ie.m lines 5285-5387.
// Catalogue: 114 uses; keys: Direction (114), Name (114), Position (114), Extra (113), Conditions (53), Tunnel (5).
EventActions::Flow EventActions::Transfer(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: FastTravel
// Original branch: ie.m lines 1125-1150.
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::FastTravel(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Seaman
// Original branch: ie.m lines 2286-2311.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 3 uses; keys: Conditions (3), Flipped (2).
EventActions::Flow EventActions::Seaman(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Balance
// Original branch: ie.m lines 3865-3869.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Balance(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Puzzle
// Original branch: ie.m lines 5262-5273.
// Shared tails jumped to: LAB_0007c282 (line 4810).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Puzzle(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: PuzzleComplete
// Original branch: ie.m lines 5277-5281.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::PuzzleComplete(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: FrenzyRun
// Original branch: ie.m lines 1677-1681.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::FrenzyRun(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: StopFrenzy
// Original branch: ie.m lines 1685-1689.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::StopFrenzy(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: BlinkingEvent
// Original branch: ie.m lines 1732-1770.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 11 uses; keys: Target (11).
EventActions::Flow EventActions::BlinkingEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: FadeOutEvent
// Original branch: ie.m lines 4439-4603.
// Shared tails jumped to: LAB_00084716 (line 4594), LAB_00084f3c (line 4569), LAB_00084fce (line 5775).
// Catalogue: 65 uses; keys: Duration (65), Target (65), Conditions (10).
EventActions::Flow EventActions::FadeOutEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: FadeInEvent
// Original branch: ie.m Type check at line 4607 (negated if); branch body lines 5534-5739.
// Shared tails jumped to: LAB_00084ac6 (line 5550), LAB_00084fce (line 5775), LAB_00085460 (line 5675).
// Catalogue: 90 uses; keys: Duration (90), Target (90), Conditions (3).
EventActions::Flow EventActions::FadeInEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: ScaleVaithe
// Original branch: ie.m lines 4612-4682.
// Catalogue: 1 uses; keys: Target (1).
EventActions::Flow EventActions::ScaleVaithe(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

}  // namespace mm
