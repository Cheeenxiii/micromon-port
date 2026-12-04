#pragma once
// Developer autopilot for playtesting (desktop). Off unless the environment asks for it;
// adds no art and changes no game logic.
//
//   MICROMON_LOAD=file            start from this save (a copy of the DATA file the game writes)
//   MICROMON_START=map,x,y        boot on this map at tile (x, y) (1-based, y from the bottom)
//   MICROMON_SWITCHES=A=YES,B=NO  set story switches before the first scene
//   MICROMON_ITEMS=A=n,B=m        set backpack amounts (item names as in the game, e.g. Golden Chip=20)
//   MICROMON_HURT=n               set the HP of every party monster to n (below its maximum)
//   MICROMON_ROUTE=step;step;...  run these steps, in order:
//     goto:x,y     walk to map point (x, y) in points, steering by the player's live position
//     walk:x,y     like goto, but stopping on the way (an encounter, a cutscene) ends the step
//     encounter:x1,y1,x2,y2  pace between two points until a battle starts (encounters are random)
//     grass        walk to just above the shaking grass that holds a monster (ends when the battle starts)
//     face:Dir     push the stick that way for 0.15 s (Up, Down, Left, Right)
//     action       press and release the action button (talk, examine)
//     tap          tap the middle of the screen once
//     tapat:x,y    tap the point (x, y) in design coordinates
//     battle       play the battle: tutorial pages, the button each tutorial step waits for, the
//                  post-battle screens (ends when the map is back)
//     dialogs      tap until no dialog or cutscene has been running for 1.5 s
//     wait:s       wait s seconds
//     shot:name    save a screenshot as name.png (in MICROMON_SHOTS, default the working dir)
//     quit         end the program
//   MICROMON_ROUTE_LIVE=file      once the route is done, keep reading steps appended to this file
//                                 (one or more ';'-separated steps per line), for a game left running
//
// Each step logs a "ROUTE" line (position on arrival, or why it stopped).

namespace mm::debugroute
{
// True when any of the variables above is set: the game then boots straight onto the map.
bool requested();
// Applies MICROMON_START / MICROMON_SWITCHES to GameData. Call after GameData is reset.
void applyStartState();
// Starts the MICROMON_ROUTE runner on the director's scheduler. Safe to call when unset.
void startRoute();
}  // namespace mm::debugroute
