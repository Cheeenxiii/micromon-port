// Event-script action handlers, group "Misc" (stubs).
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT-ACTION: ForceCurrencyView
// Original branch: ie.m Type check at line 850 (negated if); branch body lines 6553-6573.
// Shared tails jumped to: LAB_000871cc (line 527).
// Catalogue: 4 uses; keys: none.
// Note: the branch body is the final else block of the chain, lines 6553-6564 (the rest is the loop tail).
EventActions::Flow EventActions::ForceCurrencyView(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: CheckForCPAd
// Original branch: ie.m lines 857-862.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: 1 uses; keys: Conditions (1).
EventActions::Flow EventActions::CheckForCPAd(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: UnforceCurrencyView
// Original branch: ie.m lines 866-878.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: 4 uses; keys: none.
EventActions::Flow EventActions::UnforceCurrencyView(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: RequestReview
// Original branch: ie.m lines 1089-1095.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::RequestReview(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: RewardBoard
// Original branch: ie.m lines 1154-1173.
// Shared tails jumped to: LAB_00087e7c (line 1143).
// Catalogue: 7 uses; keys: none.
EventActions::Flow EventActions::RewardBoard(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Popup
// Original branch: ie.m lines 1372-1383.
// Shared tails jumped to: LAB_00087d06 (line 842).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Popup(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: OpenManual
// Original branch: ie.m lines 1387-1400.
// Shared tails jumped to: LAB_00087fa4 (line 1146).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::OpenManual(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: OpenSilverMicroWheel
// Original branch: ie.m lines 1774-1781.
// Shared tails jumped to: LAB_00087fa4 (line 1146).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::OpenSilverMicroWheel(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Hatchery
// Original branch: ie.m lines 2387-2424.
// Shared tails jumped to: LAB_00086fa6 (line 2518).
// Catalogue: 2 uses; keys: none.
EventActions::Flow EventActions::Hatchery(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Credits
// Original branch: ie.m lines 2511-2520.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 2 uses; keys: Conditions (2).
EventActions::Flow EventActions::Credits(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: KeepInterfaceOnDialog
// Original branch: ie.m lines 2587-2591.
// Shared tails jumped to: LAB_00083b62 (line 3983).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::KeepInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: RemoveInterfaceOnDialog
// Original branch: ie.m lines 2595-2601.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::RemoveInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: SaveGame
// Original branch: ie.m lines 3093-3131.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::SaveGame(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Custom
// Original branch: ie.m Type check at line 3296 (negated if); branch body lines 6168-6521.
// Shared tails jumped to: LAB_0007b8c0 (line 2336), LAB_0007be76 (line 1973), LAB_0007bf2e (line 1543), LAB_0007c282 (line 4810), LAB_00082e44 (line 2567), LAB_000831b0 (line 3735), LAB_000835f6 (line 6518), LAB_00086fa6 (line 2518), LAB_00087666 (line 6561).
// Catalogue: 37 uses; keys: Value (37), Conditions (21).
// Sub-dispatch on "Value" inside the body: BotHiddenInGrass 6171, StopAllGrasses 6184, Reboot 6210,
// RemoveFirstMicromon 6223, UsingHealingConsole 6226, NotUsingHealingConsole 6231, StartSafariTimer 6234,
// PauseSafariTimer 6252, ResumeSafariTimer 6262, ResetActionButton 6265, StopBGM 6273, Funny 6285,
// EnableActionButton 6302, DisableActionButton 6326, Check50Bits 6350, Charge50Bits 6369,
// ResetSafariTimer 6386, GetAdventurerAvatar 6407, Boom 6410, HitRock 6458.
EventActions::Flow EventActions::Custom(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: FlurryEvent
// Original branch: ie.m lines 3301-3308.
// Shared tails jumped to: LAB_00086fa6 (line 2518).
// Catalogue: 12 uses; keys: Text (12), Conditions (1).
EventActions::Flow EventActions::FlurryEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: YesDialogBackground
// Original branch: ie.m lines 3720-3726.
// Shared tails jumped to: LAB_000835f6 (line 6518).
// Catalogue: 5 uses; keys: Conditions (1).
EventActions::Flow EventActions::YesDialogBackground(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: NoDialogBackground
// Original branch: ie.m lines 3730-3738.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 5 uses; keys: Conditions (1).
EventActions::Flow EventActions::NoDialogBackground(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: UITutorial
// Original branch: ie.m lines 3742-3765.
// Catalogue: 5 uses; keys: Value (5).
EventActions::Flow EventActions::UITutorial(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: ForceToPressShop
// Original branch: ie.m lines 3873-3878.
// Shared tails jumped to: LAB_000831b0 (line 3735).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::ForceToPressShop(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: ShoppingTutorial
// Original branch: ie.m lines 3882-3976.
// Shared tails jumped to: LAB_0007b8c0 (line 2336), LAB_0007c282 (line 4810), LAB_00083732 (line 3969), LAB_00083a4c (line 3944).
// Catalogue: 5 uses; keys: Stage (5).
EventActions::Flow EventActions::ShoppingTutorial(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

// PORT-ACTION: Shop
// Original branch: ie.m lines 5207-5258.
// Shared tails jumped to: LAB_00087d06 (line 842).
// Catalogue: 3 uses; keys: Name (3).
EventActions::Flow EventActions::Shop(Game& game, Event* event, const ax::ValueMap& action)
{
    TODO_PORT();
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;  // stub: skip to the next action
}

}  // namespace mm
