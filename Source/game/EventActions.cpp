// Event-script interpreter: framework of -[Game interpretEvent:] and the handlers of the most
// used action types. See EventActions.h for the layout and the control-flow legend.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/Bubblex.h"
#include "game/CurrencyView.h"
#include "game/DialogManager.h"
#include "game/EagleView.h"
#include "game/EagleViewController.h"
#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/KeyItems.h"
#include "game/NotificationManager.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"

#include <unordered_map>

using namespace ax;

namespace mm
{
namespace
{
// Holder for state the original kept in Game ivars that Game.h can't hold (see bubblexes()).
// Added as a child of Game so it lives and dies with it.
class EventActionsState : public ax::Node
{
public:
    ax::Map<std::string, mm::Bubblex*> bubblexes;
};
constexpr std::string_view kStateName = "mm.EventActionsState";

// Port: keeps the running event alive while its script runs (KillMeForever / KillEventsNamed
// remove it from its parent and from Game's event list; the original returned right after).
struct RetainGuard
{
    ax::Object* obj;
    explicit RetainGuard(ax::Object* o) : obj(o) { obj->retain(); }
    ~RetainGuard() { obj->release(); }
    RetainGuard(const RetainGuard&)            = delete;
    RetainGuard& operator=(const RetainGuard&) = delete;
};
}  // namespace

// ---------------------------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------------------------

ax::Map<std::string, mm::Bubblex*>& EventActions::bubblexes(Game& game)
{
    auto* state = static_cast<EventActionsState*>(game.getChildByName(kStateName));
    if (!state)
    {
        state = new EventActionsState();
        state->init();
        state->autorelease();
        state->setName(kStateName);
        game.addChild(state);
    }
    return state->bubblexes;
}

std::string EventActions::lowerActionsName(Event* event)
{
    if (!event)
        return {};
    return lowercase(at(event->eventData(), "_actions").asString());
}

bool EventActions::boolValue(const ax::Value& v)
{
    switch (v.getType())
    {
    case ax::Value::Type::NONE:
        return false;
    case ax::Value::Type::STRING:
    {
        // -[NSString boolValue]: YES on a leading Y/y/T/t or a non-zero digit (after spaces, +/-, zeros).
        const std::string& s = v.asString();
        size_t i             = 0;
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n'))
            ++i;
        if (i < s.size() && (s[i] == '+' || s[i] == '-'))
            ++i;
        while (i < s.size() && s[i] == '0')
            ++i;
        if (i >= s.size())
            return false;
        const char c = s[i];
        return c == 'Y' || c == 'y' || c == 'T' || c == 't' || (c >= '1' && c <= '9');
    }
    default:
        return v.asBool();
    }
}

void EventActions::addNotification(Game& game, const ax::ValueVector& lines, const std::string& icon,
                                   const std::string& sound, float duration, const std::string& background,
                                   const std::string& header)
{
    if (!game._notificationManager)
        return;
    game._notificationManager->addNotificationWithLinesAndIconAndSoundAndDurationAndBackgroundAndHeader(
        lines, icon, sound, duration, background, header);
}

// ---------------------------------------------------------------------------------------------
// Framework
// ---------------------------------------------------------------------------------------------

EventActions::Handler EventActions::handlerForType(const std::string& type)
{
    // The original is one if/else chain of isEqualToString: on "Type" (types are distinct, so a
    // table lookup is equivalent). Unknown types fall through to the next action.
    static const std::unordered_map<std::string, Handler> table = {
        {"Dialog", &EventActions::Dialog},
        {"Wait", &EventActions::Wait},
        {"Bubblex", &EventActions::Bubblex},
        {"Movie", &EventActions::Movie},
        {"PlayerAnimation", &EventActions::PlayerAnimation},
        {"Switch", &EventActions::Switch},
        {"Item", &EventActions::Item},
        {"PlayerDirection", &EventActions::PlayerDirection},
        {"ExecuteMeAfterDialog", &EventActions::ExecuteMeAfterDialog},
        {"IgnoreMeAfterDialog", &EventActions::IgnoreMeAfterDialog},
        {"DisableTalkBubble", &EventActions::DisableTalkBubble},
        {"EnableTalkBubble", &EventActions::EnableTalkBubble},
        {"KillEventsNamed", &EventActions::KillEventsNamed},
        {"ModifyPlayerPosition", &EventActions::ModifyPlayerPosition},
        {"EventDirection", &EventActions::EventDirection},
        {"EventAnimation", &EventActions::EventAnimation},
        {"SetEventPosition", &EventActions::SetEventPosition},
        {"KillMeForever", &EventActions::KillMeForever},
        {"PlaySoundEffect", &EventActions::PlaySoundEffect},
        // EventActions_Movement.cpp
        {"JumpBy", &EventActions::JumpBy},
        {"NinjaUp", &EventActions::NinjaUp},
        {"NinjaDown", &EventActions::NinjaDown},
        {"SetEventCollision", &EventActions::SetEventCollision},
        {"AdjustCamera", &EventActions::AdjustCamera},
        {"LockCamera", &EventActions::LockCamera},
        {"UnlockCamera", &EventActions::UnlockCamera},
        {"CameraOffset", &EventActions::CameraOffset},
        {"ModifyEventPosition", &EventActions::ModifyEventPosition},
        {"Direction", &EventActions::Direction},
        {"Transfer", &EventActions::Transfer},
        {"FastTravel", &EventActions::FastTravel},
        {"Seaman", &EventActions::Seaman},
        {"Balance", &EventActions::Balance},
        {"Puzzle", &EventActions::Puzzle},
        {"PuzzleComplete", &EventActions::PuzzleComplete},
        {"FrenzyRun", &EventActions::FrenzyRun},
        {"StopFrenzy", &EventActions::StopFrenzy},
        {"BlinkingEvent", &EventActions::BlinkingEvent},
        {"FadeOutEvent", &EventActions::FadeOutEvent},
        {"FadeInEvent", &EventActions::FadeInEvent},
        {"ScaleVaithe", &EventActions::ScaleVaithe},
        // EventActions_Effects.cpp
        {"EnterBlack", &EventActions::EnterBlack},
        {"EnterWhite", &EventActions::EnterWhite},
        {"ExitBlack", &EventActions::ExitBlack},
        {"Flash", &EventActions::Flash},
        {"ShakeScreen", &EventActions::ShakeScreen},
        {"StartInfiniteShake", &EventActions::StartInfiniteShake},
        {"StopInfiniteShake", &EventActions::StopInfiniteShake},
        {"Vibrate", &EventActions::Vibrate},
        {"StopEmergencyRedLight", &EventActions::StopEmergencyRedLight},
        {"Chaos", &EventActions::Chaos},
        {"ReduceSandstorm", &EventActions::ReduceSandstorm},
        {"PlayBGM", &EventActions::PlayBGM},
        {"StopMusic", &EventActions::StopMusic},
        {"SE", &EventActions::SE},
        // EventActions_Animations.cpp
        {"RockExplosion", &EventActions::RockExplosion},
        {"GreenParticles", &EventActions::GreenParticles},
        {"GreenParticlesAt", &EventActions::GreenParticlesAt},
        {"TopGreenParticlesAt", &EventActions::TopGreenParticlesAt},
        {"DestroyParticle", &EventActions::DestroyParticle},
        {"ParticleVisibility", &EventActions::ParticleVisibility},
        {"BadgeExplosion", &EventActions::BadgeExplosion},
        {"WhiteBallExplosion", &EventActions::WhiteBallExplosion},
        {"HitAnimation", &EventActions::HitAnimation},
        {"SpawnAnimation", &EventActions::SpawnAnimation},
        {"SpawnAnimationEvil", &EventActions::SpawnAnimationEvil},
        {"RecallAnimation", &EventActions::RecallAnimation},
        {"RecallAnimationPlayer", &EventActions::RecallAnimationPlayer},
        {"RecallAnimationPlayerRed", &EventActions::RecallAnimationPlayerRed},
        {"RecallAnimationEvent", &EventActions::RecallAnimationEvent},
        {"Emotion", &EventActions::Emotion},
        {"Bubble", &EventActions::Bubble},
        // EventActions_Battles.cpp
        {"SetEventAfterBattle", &EventActions::SetEventAfterBattle},
        {"ExecuteMeAfterBattle", &EventActions::ExecuteMeAfterBattle},
        {"IgnoreMeAfterBattle", &EventActions::IgnoreMeAfterBattle},
        {"HealParty", &EventActions::HealParty},
        {"TrainerBattle", &EventActions::TrainerBattle},
        {"ReVaitheBattle", &EventActions::ReVaitheBattle},
        {"Battle", &EventActions::Battle},
        {"WildCheckpoint", &EventActions::WildCheckpoint},
        {"CaptureVaithe", &EventActions::CaptureVaithe},
        {"FoughtVaithe", &EventActions::FoughtVaithe},
        {"InitialMicromonSelection", &EventActions::InitialMicromonSelection},
        {"GetMicromon", &EventActions::GetMicromon},
        {"RemoveMicromonWithNameFromParty", &EventActions::RemoveMicromonWithNameFromParty},
        {"Kill", &EventActions::Kill},
        // EventActions_Items.cpp
        {"ShowItem", &EventActions::ShowItem},
        {"ReceiveGold", &EventActions::ReceiveGold},
        {"ReceiveDiamonds", &EventActions::ReceiveDiamonds},
        {"LoseItem", &EventActions::LoseItem},
        {"Quest", &EventActions::Quest},
        {"Abort", &EventActions::Abort},
        {"QuestSignal", &EventActions::QuestSignal},
        {"Notification", &EventActions::Notification},
        {"Badge", &EventActions::Badge},
        {"FinalMedal", &EventActions::FinalMedal},
        {"CheckInventoryCapacity", &EventActions::CheckInventoryCapacity},
        {"QuestSystem", &EventActions::QuestSystem},
        {"Variable", &EventActions::Variable},
        {"Confirmation", &EventActions::Confirmation},
        // EventActions_Misc.cpp
        {"ForceCurrencyView", &EventActions::ForceCurrencyView},
        {"CheckForCPAd", &EventActions::CheckForCPAd},
        {"UnforceCurrencyView", &EventActions::UnforceCurrencyView},
        {"RequestReview", &EventActions::RequestReview},
        {"RewardBoard", &EventActions::RewardBoard},
        {"Popup", &EventActions::Popup},
        {"OpenManual", &EventActions::OpenManual},
        {"OpenSilverMicroWheel", &EventActions::OpenSilverMicroWheel},
        {"Hatchery", &EventActions::Hatchery},
        {"Credits", &EventActions::Credits},
        {"KeepInterfaceOnDialog", &EventActions::KeepInterfaceOnDialog},
        {"RemoveInterfaceOnDialog", &EventActions::RemoveInterfaceOnDialog},
        {"SaveGame", &EventActions::SaveGame},
        {"Custom", &EventActions::Custom},
        {"FlurryEvent", &EventActions::FlurryEvent},
        {"YesDialogBackground", &EventActions::YesDialogBackground},
        {"NoDialogBackground", &EventActions::NoDialogBackground},
        {"UITutorial", &EventActions::UITutorial},
        {"ForceToPressShop", &EventActions::ForceToPressShop},
        {"ShoppingTutorial", &EventActions::ShoppingTutorial},
        {"Shop", &EventActions::Shop},
    };
    // Not handled by the original interpreter at all (no such string in the binary): the
    // "StartEmergencyRedLight" and "Arrow" types used by AutoLeah / MiddlewayCaveAuto, and
    // "ResetActionButton" used as a Type (it only exists as a "Custom" Value). They are skipped.
    auto it = table.find(type);
    return it == table.end() ? nullptr : it->second;
}

// PORT: -[Game interpretEvent:]  @ 0x00079ddc  (framework; ie.m lines 1-560 and 6561-6573)
void EventActions::interpretEvent(Game& game, Event* event)
{
    if (game._dashing)
    {
        game._dashing   = false;
        game._mightDash = false;
        game.unschedule("spawnPlayerShadow");
        if (game._player)
            game._player->stopAllActions();
    }
    if (!event)
        return;  // port: the original raises on [NSString stringWithString:nil] here
    RetainGuard keepAlive(event);

    const std::string name = at(event->eventData(), "_actions").asString();
    // Copied: handlers may change GameData while the script runs.
    const ax::ValueVector actions = asList(at(GameData::sharedData()->actionsData(), name));
    if (game._runningEventLabel)
        game._runningEventLabel->setString(name);

    int index = event->actionIndex();
    if (static_cast<int>(actions.size()) <= index)
    {
        // LAB_00087694
        event->setActionIndex(0);
        game._shownTalkingBubble = false;
        return;
    }

    for (;;)
    {
        // LAB_000871cc. Quirk kept: the loop walks its own index and only bumps the event's
        // actionIndex, so a handler that changes actionIndex doesn't change which action runs next.
        event->setActionIndex(event->actionIndex() + 1);
        const ax::ValueMap& action = asMap(at(actions, index));

        bool run                = true;
        const ax::Value& conds  = at(action, "Conditions");
        if (!conds.isNull())
        {
            const ax::ValueVector& list = asList(conds);
            if (!list.empty() && !interpretCondition(game, list))
                run = false;  // goto LAB_0008766e
        }

        if (run)
        {
            // LAB_0008728a
            if (index == 0 && game._dialogManager)
                game._dialogManager->setNewDialogIncoming(true);

            const std::string type = at(action, "Type").asString();
            if (type != "Dialog")
            {
                // Any non-dialog action closes the communicator and removes the "talk" bubblexes.
                if (game._dialogManager)
                {
                    game._dialogManager->clearCommunicator();
                    game._dialogManager->setNewDialogIncoming(true);
                }
                auto& bx = bubblexes(game);
                std::vector<std::string> toRemove;
                for (const auto& key : bx.keys())
                {
                    mm::Bubblex* b = bx.at(key);
                    if (b && lowercase(b->type()) == "talk")
                        toRemove.push_back(key);
                }
                for (const auto& key : toRemove)
                {
                    if (mm::Bubblex* b = bx.at(key))
                        b->removeFromParentAndCleanup(true);
                    bx.erase(key);
                }
                game._shownTalkingBubble = false;
            }

            if (Handler handler = handlerForType(type))
            {
                if (handler(game, event, action) == Flow::Stop)
                    return;  // LAB_00087d0c
            }
        }

        // LAB_0008766e
        ++index;
        if (static_cast<int>(actions.size()) <= index)
        {
            // LAB_00087694
            event->setActionIndex(0);
            game._shownTalkingBubble = false;
            return;
        }
    }
}

// PORT: -[Game interpretCondition:]  @ 0x000793bc
bool EventActions::interpretCondition(Game& game, const ax::ValueVector& conditions)
{
    GameData* gd = GameData::sharedData();
    for (size_t i = 0; i < conditions.size(); ++i)
    {
        const ax::ValueMap& cond = asMap(conditions[i]);
        const std::string type   = at(cond, "Type").asString();
        if (type == "Switch")
        {
            // [[switches objectForKey:Name] isEqualToString:Value] (nil on either side -> NO)
            const ax::Value& sw    = at(gd->switches(), at(cond, "Name").asString());
            const ax::Value& value = at(cond, "Value");
            if (sw.isNull() || value.isNull() || sw.asString() != value.asString())
                return false;
        }
        else if (type == "HasItem")
        {
            const ax::Value& item = at(gd->itemsData(), at(cond, "Name").asString());
            if (at(asMap(item), "Amount").asInt() < 1)
                return false;
        }
        else if (type == "HasMicromonInParty")
        {
            // Quirk kept: this condition decides the whole result, later conditions are ignored.
            const std::string name = lowercase(at(cond, "Name").asString());
            bool found             = false;
            for (const auto& mob : asList(at(gd->playerData(), "PlayerMobimon")))
            {
                if (lowercase(at(asMap(mob), "Name").asString()) == name)
                {
                    found = true;
                    break;
                }
            }
            return found == boolValue(at(cond, "Value"));
        }
        else if (type == "HasMicromonWithMinimumLevel")
        {
            bool ok = false;
            for (const auto& mob : asList(at(gd->playerData(), "PlayerMobimon")))
            {
                const ax::ValueMap& m = asMap(mob);
                if (lowercase(at(m, "Name").asString()) == lowercase(at(cond, "Name").asString()))
                {
                    const int level = at(asMap(at(m, "Stats")), "LEVEL").asInt();
                    if (at(cond, "MinLevel").asInt() <= level)
                    {
                        ok = true;
                        break;
                    }
                }
            }
            if (!ok)
                return false;
        }
        else if (type == "LacksItem")
        {
            const ax::Value& item = at(gd->itemsData(), at(cond, "Name").asString());
            if (0 < at(asMap(item), "Amount").asInt())
                return false;
        }
        else if (type == "Confirmation")
        {
            if (static_cast<int>(game._lastConfirmationBoxAnswer) != at(cond, "Value").asInt())
                return false;
        }
        else if (type == "Variable" || type == "Quest")
        {
            int current = 0;
            if (type == "Variable")
                current = at(gd->variables(), at(cond, "Name").asString()).asInt();
            else
                current = at(asMap(at(gd->questData(), at(cond, "Name").asString())), "Index").asInt();
            const int value       = at(cond, "Value").asInt();
            const std::string cmp = at(cond, "Comparision").asString();  // sic
            if (cmp == "Equal")
            {
                if (current != value)
                    return false;
            }
            else if (cmp == "Greater")
            {
                if (current <= value)
                    return false;
            }
            else if (cmp == "Lesser")
            {
                if (value <= current)
                    return false;
            }
        }
        else if (type == "GotUltras")
        {
            // Quirk kept: decides the whole result (YES when all five are captured).
            static const char* const kUltras[] = {"Quartoise", "Eldergust", "Vigaras", "Finzealon", "Plasmeon"};
            const ax::ValueVector& captured   = asList(at(gd->playerData(), "CapturedMicromon"));
            for (const char* ultra : kUltras)
            {
                bool has = false;
                for (const auto& c : captured)
                {
                    if (c.getType() == ax::Value::Type::STRING && c.asString() == ultra)
                    {
                        has = true;
                        break;
                    }
                }
                if (!has)
                    return false;
            }
            return true;
        }
        // Unknown condition types are ignored.
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// Fully translated handlers
// ---------------------------------------------------------------------------------------------

// PORT-ACTION: Dialog
// Original branch: ie.m lines 643-846 (ends at LAB_00087d06: setNewDialogIncoming:NO, return).
EventActions::Flow EventActions::Dialog(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // Remove every bubblex that isn't a "talk" one.
    auto& bx = bubblexes(game);
    std::vector<std::string> toRemove;
    for (const auto& key : bx.keys())
    {
        mm::Bubblex* b = bx.at(key);
        if (b && lowercase(b->type()) != "talk")
            toRemove.push_back(key);
    }
    for (const auto& key : toRemove)
    {
        if (mm::Bubblex* b = bx.at(key))
            b->removeFromParentAndCleanup(true);
        bx.erase(key);
    }
    if (game._notificationManager)
        game._notificationManager->clearAllNotifications();

    GameData* gd     = GameData::sharedData();
    std::string text = at(action, "Text").asString();
    std::string name = at(action, "Name").asString();
    if (gd->currentLanguage() == 1)
    {
        if (!at(action, "Text_Japanese").isNull())
            text = at(action, "Text_Japanese").asString();
        if (!at(action, "Name_Japanese").isNull())
            name = at(action, "Name_Japanese").asString();
    }
    if (game._dialogManager)
    {
        game._dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(
            text, at(action, "Position").asString(), at(action, "Portrait").asString(), name,
            at(action, "PortraitDirection").asString());
    }

    if (!game._keepInterfaceOnDialog)
    {
        if (game._actionButton)
            game._actionButton->setVisible(false);
        if (game._keyItems)
            game._keyItems->setVisible(false);
        if (game._backpackButton)
            game._backpackButton->setVisible(false);
        if (game._microDexButton)
            game._microDexButton->setVisible(false);
        if (game._questButtonMenu)
            game._questButtonMenu->setVisible(false);
        if (game._newQuestButton)
            game._newQuestButton->setVisible(false);
        if (game._eagleMap)
            game._eagleMap->setVisible(false);
        const int stage = gd->shoppingTutorialStage();
        if (stage != 1 && stage != 2 && stage != 3 && stage != 20 && !game._forcingCurrencyView)
        {
            if (game._currencyView)
                game._currencyView->setVisible(false);
        }
        if (game._vehicleMenu)
            game._vehicleMenu->setVisible(false);
    }
    game.hideStaminaBar();
    if (game._displayTalkBubble && game._bubble == nullptr)
        game.displayBubbleOfType("Talk");
    if (!game._frenzyMode)
    {
        if (game._player && game._player->sprite())
            game._player->sprite()->playAnimationAndForced("Idle", true);
        if (game.pet() && game.pet()->sprite())
            game.pet()->sprite()->playAnimationAndForced("Idle", true);
    }
    if (game._dialogManager)
        game._dialogManager->setNewDialogIncoming(false);
    return Flow::Stop;
}

// PORT-ACTION: Wait
// Original branch: ie.m lines 3135-3146 (waits; resumeWaitingEvent runs the script again).
EventActions::Flow EventActions::Wait(Game& game, Event* event, const ax::ValueMap& action)
{
    const float value  = at(action, "Value").asFloat();
    game._waitingEvent = event;  // not retained, as in the original
    Game* g            = &game;
    game.schedule([g](float) { g->resumeWaitingEvent(); }, value, "resumeWaitingEvent");
    return Flow::Stop;
}

// PORT-ACTION: Bubblex
// Original branch: ie.m lines 2574-2583.
EventActions::Flow EventActions::Bubblex(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game.createBubblexOnTargetOfType(at(action, "Target").asString(), at(action, "Value").asString());
    return Flow::Continue;
}

// PORT-ACTION: Movie
// Original branch: ie.m lines 2680-2770.
EventActions::Flow EventActions::Movie(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const bool yes = lowercase(at(action, "Value").asString()) == "yes";
    if (game._dialogManager)
        game._dialogManager->clearCommunicator();
    GameData* gd = GameData::sharedData();
    if (!yes)
    {
        if (game._player && game._eagleMap && game._eagleMap->map())
            game._eagleMap->map()->updateWithPlayerPosition(game._player->getPosition());
        game.showInterface();
        game.setMovieMode(false);
        gd->setMovieMode(false);
        // The original also reads [[playerData objectForKey:@"CurrentPet"] length] here and
        // ignores the result (checked in the disassembly, 0x7fb6c): nothing to do.
        return Flow::Continue;
    }
    // (TFLog "EOEOEOEOEOEOE" dropped)
    game.hideInterface();
    game.setMovieMode(true);
    gd->setMovieMode(true);
    if (gd->usingVehicle())
    {
        gd->playerData()["UsingVehicle"] = ax::Value(0);
        if (game._player)
            game._player->loadSprite();
    }
    if (game.pet())
    {
        game.pet()->removeFromParentAndCleanup(true);
        game.setPet(nullptr);
    }
    return Flow::Continue;
}

// PORT-ACTION: PlayerAnimation
// Original branch: ie.m lines 2605-2628.
EventActions::Flow EventActions::PlayerAnimation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string anim = at(action, "Value").asString();
    if (game._player && game._player->sprite())
        game._player->sprite()->playAnimationAndForced(anim, true);
    if (game.pet() && game.pet()->sprite())
        game.pet()->sprite()->playAnimationAndForced(anim, true);
    return Flow::Continue;
}

// PORT-ACTION: Switch
// Original branch: ie.m lines 4922-4938.
EventActions::Flow EventActions::Switch(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData::sharedData()->switches()[at(action, "Name").asString()] = at(action, "Value");
    game.createIcons();
    return Flow::Continue;
}

// PORT-ACTION: Item
// Original branch: ie.m Type check at line 4827 (negated if); branch body lines 5441-5531.
EventActions::Flow EventActions::Item(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string name = at(action, "Name").asString();
    if (name.empty())
        return Flow::Continue;

    const int amount = at(action, "Amount").asInt();
    GameData* gd     = GameData::sharedData();
    auto& items      = gd->itemsData();
    auto it          = items.find(name);
    if (it != items.end() && it->second.getType() == ax::Value::Type::MAP)
    {
        ax::ValueMap& item = it->second.asValueMap();
        item["Amount"]     = ax::Value(at(item, "Amount").asInt() + amount);
    }
    // (messaging nil in the original: an unknown item name changes nothing)

    if (isYes(at(action, "Notify")))
    {
        // Padding loop kept as in the original (2 - name length times; never runs for real names).
        const int pad = 2 - static_cast<int>(name.size());
        std::string padding;
        for (int i = 0; i < pad; ++i)
            padding += "                                      ";
        const std::string line = nsformat("Received %@ %@ x %d     ", name, padding, amount);
        const std::string icon = at(asMap(at(gd->itemsData(), name)), "Icon").asString();
        addNotification(game, ax::ValueVector{ax::Value(line)}, icon, "ItemFound.wav", 2.5f, "Notification.png",
                        "NotificationHeader_ItemReceived.png");
    }
    // (TFLog "Obtained %d of %@" dropped)
    return Flow::Continue;
}

// PORT-ACTION: PlayerDirection
// Original branch: ie.m lines 5051-5059.
EventActions::Flow EventActions::PlayerDirection(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (game._player)
        game._player->changeDirection(at(action, "Value").asString());
    return Flow::Continue;
}

// PORT-ACTION: ExecuteMeAfterDialog
// Original branch: ie.m lines 4686-4691.
EventActions::Flow EventActions::ExecuteMeAfterDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)action;
    game._tempEventToRunAfterDialog = event;  // not retained, as in the original
    return Flow::Continue;
}

// PORT-ACTION: IgnoreMeAfterDialog
// Original branch: ie.m lines 4695-4699.
EventActions::Flow EventActions::IgnoreMeAfterDialog(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._tempEventToRunAfterDialog = nullptr;
    return Flow::Continue;
}

// PORT-ACTION: DisableTalkBubble
// Original branch: ie.m lines 3990-3994.
EventActions::Flow EventActions::DisableTalkBubble(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._displayTalkBubble = false;
    return Flow::Continue;
}

// PORT-ACTION: EnableTalkBubble
// Original branch: ie.m lines 3980-3986.
EventActions::Flow EventActions::EnableTalkBubble(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game._displayTalkBubble = true;
    return Flow::Continue;
}

// PORT-ACTION: KillEventsNamed
// Original branch: ie.m lines 2886-2966 (returns if the running event was among the killed).
EventActions::Flow EventActions::KillEventsNamed(Game& game, Event* event, const ax::ValueMap& action)
{
    const std::string name = lowercase(at(action, "Name").asString());
    ax::Vector<Event*> toKill;
    for (Event* e : game._eventNodes)
    {
        if (lowerActionsName(e) == name)
            toKill.pushBack(e);
    }
    bool killedSelf = false;
    for (Event* e : toKill)
    {
        // PORT: [[[eagleMap map] getEvents] removeObject:e] skipped: EagleView::getEvents()
        // returns a ValueVector copy and can't hold events.
        e->removeFromParentAndCleanup(true);
        game._eventNodes.eraseObject(e, true);
        killedSelf = killedSelf || e == event;
    }
    toKill.clear();
    return killedSelf ? Flow::Stop : Flow::Continue;
}

// PORT-ACTION: ModifyPlayerPosition
// Original branch: ie.m lines 4324-4430 (doesn't wait: scripts follow it with a Wait).
EventActions::Flow EventActions::ModifyPlayerPosition(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    float x = at(action, "X").asFloat();
    float y = at(action, "Y").asFloat();
    if (GameData::sharedData()->ipad())  // conditional lost by Ghidra, checked in the disassembly (0x83d84)
    {
        y = y + y;
        x = x + x;
    }
    const float duration = at(action, "Duration").asFloat();
    if (game._player)
        game._player->stopAllActions();
    auto* move = ax::MoveBy::create(duration, ax::Vec2(x, y));
    int ay     = static_cast<int>(y);
    int ax_    = static_cast<int>(x);
    if (ay < 0)
        ay = -ay;
    if (ax_ < 0)
        ax_ = -ax_;
    move->setTag(ax_ + ay < 100 ? 100 : 1000);
    if (game._player)
        game._player->runAction(move);

    if (action.count("AutoWalk") && boolValue(at(action, "AutoWalk")))
    {
        if (game._player && game._player->sprite())
            game._player->sprite()->playAnimationAndForced("Walk", true);
    }
    if (action.count("AutoDirection") && boolValue(at(action, "AutoDirection")))
    {
        std::string dir;
        if (ay < ax_)
            dir = x <= 0.0f ? "Left" : "Right";
        else
            dir = y <= 0.0f ? "Down" : "Up";
        if (game._player)
            game._player->changeDirection(dir);
    }
    // "AutoRun" (23 uses) isn't read by this branch.
    return Flow::Continue;
}

// PORT-ACTION: EventDirection
// Original branch: ie.m lines 5063-5106.
EventActions::Flow EventActions::EventDirection(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = lowercase(at(action, "Target").asString());
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target && e->npc())
            e->npc()->changeDirection(at(action, "Value").asString());
    }
    return Flow::Continue;
}

// PORT-ACTION: EventAnimation
// Original branch: ie.m lines 2632-2676.
EventActions::Flow EventActions::EventAnimation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = lowercase(at(action, "Target").asString());
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target && e->npc())
            e->npc()->playAnimationAndForced(at(action, "Value").asString(), true);
    }
    return Flow::Continue;
}

// PORT-ACTION: SetEventPosition
// Original branch: ie.m lines 3150-3218.
EventActions::Flow EventActions::SetEventPosition(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = lowercase(at(action, "Target").asString());
    // x2 on iPad (vmovne at 0x807c0 in the disassembly; Ghidra lost the conditional).
    const float scale = game._usingIPad ? 2.0f : 1.0f;
    const ax::Vec2 pos(at(action, "X").asFloat() * scale, at(action, "Y").asFloat() * scale);
    if (target == "player")
    {
        if (game._player)
            game._player->setPosition(pos);
        return Flow::Continue;
    }
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) == target)
            e->setPosition(pos);
    }
    return Flow::Continue;
}

// PORT-ACTION: KillMeForever
// Original branch: ie.m lines 2970-3002 (returns).
EventActions::Flow EventActions::KillMeForever(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)action;
    const std::string name = lowerActionsName(event);
    // PORT: [[[eagleMap map] getEvents] removeObject:event] skipped: EagleView::getEvents()
    // returns a ValueVector copy and can't hold events.
    event->removeFromParentAndCleanup(true);
    game._eventNodes.eraseObject(event, true);
    auto& pd = GameData::sharedData()->playerData();
    auto it  = pd.find("KilledEvents");
    if (it != pd.end() && it->second.getType() == ax::Value::Type::VECTOR)
        it->second.asValueVector().push_back(ax::Value(name));
    changeActionButtonState(game, "Run");
    return Flow::Stop;
}

// PORT-ACTION: PlaySoundEffect
// Original branch: ie.m lines 2824-2840.
EventActions::Flow EventActions::PlaySoundEffect(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    const std::string file = at(action, "File").asString();
    if (!file.empty())
        Audio::shared().playEffect(file);
    return Flow::Continue;
}

}  // namespace mm
