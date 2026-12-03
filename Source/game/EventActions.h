#pragma once
// Event-script interpreter, split out of -[Game interpretEvent:] (one huge method in the
// original, cleaned extract: work/re/ie.m). EventActions::interpretEvent is the framework
// (action index, "Conditions", common prologue, dispatch); each action "Type" has one handler.
//
// Handler files:
//   EventActions.cpp            framework + fully translated handlers (most used types)
//   EventActions_Movement.cpp   movement / camera / transfers (stubs)
//   EventActions_Effects.cpp    screen effects, shakes, music (stubs)
//   EventActions_Animations.cpp particles, recall/hit/spawn animations, emotions (stubs)
//   EventActions_Battles.cpp    battles, party (stubs)
//   EventActions_Items.cpp      items, quests, currencies, notifications (stubs)
//   EventActions_Misc.cpp       UI, scenes, Custom sub-actions (stubs)
// Every handler has a "// PORT-ACTION: <Type>" line and a comment with its branch in ie.m.
//
// Control flow of the original branch (labels in ie.m):
//   LAB_0008766e / LAB_0008766a       continue with the next action      -> return Flow::Continue
//   LAB_00087666                      [pcVar28 pcVar30] then continue
//   LAB_0007bf2e                      [pcVar28 pcVar30:pcVar17] then continue
//   LAB_0007b8c0                      [pcVar28 pcVar30:pcVar17 :pcVar18] then continue
//   LAB_0007be76                      [pcVar27 pcVar30:pcVar17] then continue
//   LAB_00087d0c                      return (the event waits: dialog, Wait, scene change...) -> Flow::Stop
//   LAB_00087d06                      [pcVar28 pcVar30:0] then return     -> Flow::Stop
//   LAB_00087694                      end of script: actionIndex = 0, shownTalkingBubble = NO
// pcVar30 / local_xxx selector and ivar names are assigned at the top of ie.m (lines 70-550).
// Stubs return Flow::Continue so scripts keep running until they are translated.
//
// Game.h declares `friend struct EventActions;`, so handlers use Game's members directly.
// Inside EventActions, handler names hide classes with the same name (Bubblex, Bubble, Dialog,
// Emotion, Credits, Hatchery, Seaman, Shop, UITutorial, RewardBoard...): write mm::Bubblex etc.

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Game;
class Event;

struct EventActions
{
    enum class Flow
    {
        Continue,  // go on with the next action of the script
        Stop,      // return from interpretEvent (the event waits, or the script was ended/killed)
    };
    using Handler = Flow (*)(Game& game, Event* event, const ax::ValueMap& action);

    // ---- Framework ----
    // -[Game interpretEvent:]: runs `event`'s script from its actionIndex.
    static void interpretEvent(Game& game, Event* event);
    // -[Game interpretCondition:]: the "Conditions" array of an action.
    static bool interpretCondition(Game& game, const ax::ValueVector& conditions);
    // Handler for an action "Type" (nullptr: the original ignores unknown types).
    static Handler handlerForType(const std::string& type);

    // ---- Game methods whose generated signature in Game.h is wrong (real versions) ----
    static void changeActionButtonState(Game& game, const std::string& state);  // -[Game changeActionButtonState:]
    static void executeQuestSignalChange(Game& game,
                                         const ax::ValueVector& change);  // -[Game executeQuestSignalChange:]
    static void createEventIcon(Game& game,
                                const std::string& icon,
                                const ax::Vec2& at);  // -[Game createEventIcon:at:]
    static void interpretAction(Game& game,
                                const ax::ValueVector& action,
                                const ax::ValueMap& event);  // -[Game interpretAction:fromEvent:]

    // Game::bubblexes (NSMutableDictionary of Bubblex keyed by "%p" of the target node).
    static ax::Map<std::string, mm::Bubblex*>& bubblexes(Game& game);

    // ---- Helpers ----
    // [[[event eventData] objectForKey:@"_actions"] lowercaseString]
    static std::string lowerActionsName(Event* event);
    // [NSString boolValue] / [NSNumber boolValue]
    static bool boolValue(const ax::Value& v);
    // NotificationManager addNotificationWithLines:andIcon:andSound:andDuration:andBackground:andHeader:
    static void addNotification(Game& game,
                                const ax::ValueVector& lines,
                                const std::string& icon,
                                const std::string& sound,
                                float duration,
                                const std::string& background,
                                const std::string& header);

    // ---- Action handlers (one per "Type") ----
    // EventActions.cpp
    static Flow Dialog(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Wait(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Bubblex(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Movie(Game& game, Event* event, const ax::ValueMap& action);
    static Flow PlayerAnimation(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Switch(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Item(Game& game, Event* event, const ax::ValueMap& action);
    static Flow PlayerDirection(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ExecuteMeAfterDialog(Game& game, Event* event, const ax::ValueMap& action);
    static Flow IgnoreMeAfterDialog(Game& game, Event* event, const ax::ValueMap& action);
    static Flow DisableTalkBubble(Game& game, Event* event, const ax::ValueMap& action);
    static Flow EnableTalkBubble(Game& game, Event* event, const ax::ValueMap& action);
    static Flow KillEventsNamed(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ModifyPlayerPosition(Game& game, Event* event, const ax::ValueMap& action);
    static Flow EventDirection(Game& game, Event* event, const ax::ValueMap& action);
    static Flow EventAnimation(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SetEventPosition(Game& game, Event* event, const ax::ValueMap& action);
    static Flow KillMeForever(Game& game, Event* event, const ax::ValueMap& action);
    static Flow PlaySoundEffect(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Movement.cpp
    static Flow JumpBy(Game& game, Event* event, const ax::ValueMap& action);
    static Flow NinjaUp(Game& game, Event* event, const ax::ValueMap& action);
    static Flow NinjaDown(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SetEventCollision(Game& game, Event* event, const ax::ValueMap& action);
    static Flow AdjustCamera(Game& game, Event* event, const ax::ValueMap& action);
    static Flow LockCamera(Game& game, Event* event, const ax::ValueMap& action);
    static Flow UnlockCamera(Game& game, Event* event, const ax::ValueMap& action);
    static Flow CameraOffset(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ModifyEventPosition(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Direction(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Transfer(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FastTravel(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Seaman(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Balance(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Puzzle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow PuzzleComplete(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FrenzyRun(Game& game, Event* event, const ax::ValueMap& action);
    static Flow StopFrenzy(Game& game, Event* event, const ax::ValueMap& action);
    static Flow BlinkingEvent(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FadeOutEvent(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FadeInEvent(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ScaleVaithe(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Effects.cpp
    static Flow EnterBlack(Game& game, Event* event, const ax::ValueMap& action);
    static Flow EnterWhite(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ExitBlack(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Flash(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ShakeScreen(Game& game, Event* event, const ax::ValueMap& action);
    static Flow StartInfiniteShake(Game& game, Event* event, const ax::ValueMap& action);
    static Flow StopInfiniteShake(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Vibrate(Game& game, Event* event, const ax::ValueMap& action);
    static Flow StopEmergencyRedLight(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Chaos(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ReduceSandstorm(Game& game, Event* event, const ax::ValueMap& action);
    static Flow PlayBGM(Game& game, Event* event, const ax::ValueMap& action);
    static Flow StopMusic(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SE(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Animations.cpp
    static Flow RockExplosion(Game& game, Event* event, const ax::ValueMap& action);
    static Flow GreenParticles(Game& game, Event* event, const ax::ValueMap& action);
    static Flow GreenParticlesAt(Game& game, Event* event, const ax::ValueMap& action);
    static Flow TopGreenParticlesAt(Game& game, Event* event, const ax::ValueMap& action);
    static Flow DestroyParticle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ParticleVisibility(Game& game, Event* event, const ax::ValueMap& action);
    static Flow BadgeExplosion(Game& game, Event* event, const ax::ValueMap& action);
    static Flow WhiteBallExplosion(Game& game, Event* event, const ax::ValueMap& action);
    static Flow HitAnimation(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SpawnAnimation(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SpawnAnimationEvil(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RecallAnimation(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RecallAnimationPlayer(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RecallAnimationPlayerRed(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RecallAnimationEvent(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Emotion(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Bubble(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Battles.cpp
    static Flow SetEventAfterBattle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ExecuteMeAfterBattle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow IgnoreMeAfterBattle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow HealParty(Game& game, Event* event, const ax::ValueMap& action);
    static Flow TrainerBattle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ReVaitheBattle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Battle(Game& game, Event* event, const ax::ValueMap& action);
    static Flow WildCheckpoint(Game& game, Event* event, const ax::ValueMap& action);
    static Flow CaptureVaithe(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FoughtVaithe(Game& game, Event* event, const ax::ValueMap& action);
    static Flow InitialMicromonSelection(Game& game, Event* event, const ax::ValueMap& action);
    static Flow GetMicromon(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RemoveMicromonWithNameFromParty(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Kill(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Items.cpp
    static Flow ShowItem(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ReceiveGold(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ReceiveDiamonds(Game& game, Event* event, const ax::ValueMap& action);
    static Flow LoseItem(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Quest(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Abort(Game& game, Event* event, const ax::ValueMap& action);
    static Flow QuestSignal(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Notification(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Badge(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FinalMedal(Game& game, Event* event, const ax::ValueMap& action);
    static Flow CheckInventoryCapacity(Game& game, Event* event, const ax::ValueMap& action);
    static Flow QuestSystem(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Variable(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Confirmation(Game& game, Event* event, const ax::ValueMap& action);
    // EventActions_Misc.cpp
    static Flow ForceCurrencyView(Game& game, Event* event, const ax::ValueMap& action);
    static Flow CheckForCPAd(Game& game, Event* event, const ax::ValueMap& action);
    static Flow UnforceCurrencyView(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RequestReview(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RewardBoard(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Popup(Game& game, Event* event, const ax::ValueMap& action);
    static Flow OpenManual(Game& game, Event* event, const ax::ValueMap& action);
    static Flow OpenSilverMicroWheel(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Hatchery(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Credits(Game& game, Event* event, const ax::ValueMap& action);
    static Flow KeepInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action);
    static Flow RemoveInterfaceOnDialog(Game& game, Event* event, const ax::ValueMap& action);
    static Flow SaveGame(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Custom(Game& game, Event* event, const ax::ValueMap& action);
    static Flow FlurryEvent(Game& game, Event* event, const ax::ValueMap& action);
    static Flow YesDialogBackground(Game& game, Event* event, const ax::ValueMap& action);
    static Flow NoDialogBackground(Game& game, Event* event, const ax::ValueMap& action);
    static Flow UITutorial(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ForceToPressShop(Game& game, Event* event, const ax::ValueMap& action);
    static Flow ShoppingTutorial(Game& game, Event* event, const ax::ValueMap& action);
    static Flow Shop(Game& game, Event* event, const ax::ValueMap& action);
};
}  // namespace mm
