#include "game/DebugRoute.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>

#include "axmol.h"
#include "core/Compat.h"
#include "core/Input.h"
#include "game/DialogManager.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/Grass.h"
#include "game/NameSelection.h"
#include "game/PROBattleItemSelector.h"
#include "game/PROBattleMenu.h"
#include "game/PROBattlePartySelector.h"
#include "game/PROBattlePostScreen.h"
#include "game/PROBattleScene.h"
#include "game/PROVerticalScroller.h"
#include "game/PROBattleTutorial.h"
#include "game/Player.h"

using namespace ax;

namespace mm::debugroute
{
namespace
{
const char* env(const char* name)
{
    const char* v = std::getenv(name);
    return (v && *v) ? v : nullptr;
}

Game* runningGame()
{
    auto* scene = Director::getInstance()->getRunningScene();
    if (!scene)
        return nullptr;
    for (auto* child : scene->getChildren())
        if (auto* g = dynamic_cast<Game*>(child))
            return g;
    return nullptr;
}

bool busy(Game* g)
{
    return g->movieMode() || (g->dialogManager() && g->dialogManager()->isActive());
}

void tapCenter()
{
    auto* view    = Director::getInstance()->getRenderView();
    const Size fs = view->getFrameSize();
    intptr_t id   = 0;
    float x = fs.width * 0.5f, y = fs.height * 0.5f;
    view->handleTouchesBegin(1, &id, &x, &y);
    view->handleTouchesEnd(1, &id, &x, &y);
}

// Taps a point given in world (design) coordinates, through the same path as a real finger.
void tapWorld(const Vec2& world)
{
    auto* view    = Director::getInstance()->getRenderView();
    const Vec2 ui = Director::getInstance()->convertToUI(world);
    const Rect vp = view->getViewPortRect();
    intptr_t id   = 0;
    float x = ui.x * view->getScaleX() + vp.origin.x, y = ui.y * view->getScaleY() + vp.origin.y;
    view->handleTouchesBegin(1, &id, &x, &y);
    view->handleTouchesEnd(1, &id, &x, &y);
}

PROBattleScene* runningBattle()
{
    auto* scene = Director::getInstance()->getRunningScene();
    if (!scene)
        return nullptr;
    for (auto* child : scene->getChildren())
        if (auto* b = dynamic_cast<PROBattleScene*>(child))
            return b;
    return nullptr;
}

bool shown(Node* n)
{
    for (; n; n = n->getParent())
        if (!n->isVisible())
            return false;
    return true;
}

// Menu items a player could press right now: visible, enabled, in an enabled menu.
void pressable(Node* n, std::vector<MenuItem*>& out)
{
    for (auto* child : n->getChildren())
    {
        if (auto* item = dynamic_cast<MenuItem*>(child))
        {
            auto* menu = dynamic_cast<Menu*>(item->getParent());
            if (item->isEnabled() && menu && menu->isEnabled() && shown(item))
                out.push_back(item);
        }
        pressable(child, out);
    }
}

struct Runner
{
    std::vector<std::string> steps;
    size_t index      = 0;
    float stepTime    = 0.0f;  // time spent in the current step
    float idleTime    = 0.0f;  // dialogs: time with nothing running; goto: time without progress
    float stoodTime   = 0.0f;  // grass: time spent at the target without an encounter
    float tapCooldown = 0.0f;
    float bestDist    = 1e9f;     // goto/walk: closest the player got to the target
    int leg           = 0;        // encounter: which end it is walking to
    Game* gotoGame    = nullptr;  // goto: the Game the walk started in (a transfer replaces it)
    bool started      = false;

    void next(const std::string& why)
    {
        AXLOGW("ROUTE [{}] {} -> {}", index, steps[index], why);
        Input::shared().setTouchStick(false, 0);
        ++index;
        stepTime = idleTime = stoodTime = tapCooldown = 0.0f;
        started                                       = false;
    }

    void abort(const std::string& why)
    {
        AXLOGW("ROUTE [{}] {} ABORTED: {}", index, steps[index], why);
        Input::shared().setTouchStick(false, 0);
        index = steps.size();
        // Live steps added later start fresh.
        started  = false;
        stepTime = idleTime = stoodTime = tapCooldown = 0.0f;
        if (liveFile.empty())
            Director::getInstance()->end();  // don't leave an unattended run idling
    }

    // MICROMON_ROUTE_LIVE: a file the runner keeps reading once the route is used up, so steps can be
    // sent to a running game (one or more ';'-separated steps per line).
    std::string liveFile;
    size_t liveLines = 0;
    float livePoll   = 0.0f;

    void readLive()
    {
        std::ifstream in(liveFile);
        std::string line;
        size_t n = 0;
        while (std::getline(in, line))
        {
            if (n++ < liveLines || line.empty())
                continue;
            for (auto& step : split(line, ";"))
                if (!step.empty())
                    steps.push_back(step);
            AXLOGW("ROUTE live: {}", line);
        }
        liveLines = std::max(liveLines, n);
    }

    void tick(float dt)
    {
        if (index >= steps.size() && !liveFile.empty() && (livePoll -= dt) <= 0.0f)
        {
            livePoll = 0.5f;
            readLive();
        }
        if (index >= steps.size())
            return;
        stepTime += dt;
        const std::string& step = steps[index];
        const auto colon        = step.find(':');
        const std::string op    = step.substr(0, colon);
        const std::string arg   = colon == std::string::npos ? "" : step.substr(colon + 1);
        Game* g                 = runningGame();
        Player* p               = g ? g->player() : nullptr;
        if ((op == "goto" || op == "walk" || op == "encounter" || op == "grass") && started && g != gotoGame)
        {
            next("map changed");  // walked into a transfer
            return;
        }

        if (op == "wait")
        {
            if (stepTime >= ax::Value(arg).asFloat())
                next("done");
            return;
        }
        if (op == "quit")
        {
            AXLOGW("ROUTE quit");
            Director::getInstance()->end();
            index = steps.size();
            return;
        }
        if (op == "tapat")
        {
            const auto xy = split(arg, ",");
            if (xy.size() == 2)
                tapWorld(Vec2(ax::Value(xy[0]).asFloat(), ax::Value(xy[1]).asFloat()));
            next("tapped");
            return;
        }
        if (op == "tap")
        {
            tapCenter();
            next("tapped");
            return;
        }
        if (op == "shot")
        {
            std::string dir        = env("MICROMON_SHOTS") ? env("MICROMON_SHOTS") : ".";
            const std::string file = dir + "/" + arg + ".png";
            utils::captureScreen(
                [file](bool ok, std::string_view) { AXLOGW("ROUTE shot {} {}", file, ok ? "saved" : "FAILED"); }, file);
            next("capturing");
            return;
        }
        if (op == "battle")
        {
            // Plays a battle: taps through the tutorial pages and, when the tutorial (or the battle)
            // waits for a button, presses the first one that can be pressed.
            tapCooldown -= dt;
            if (stepTime > 900.0f)
            {
                abort("battle still running after 900 s");
                return;
            }
            PROBattleScene* bs = runningBattle();
            if (!bs)
            {
                if (started && g)  // the map is back (its post-battle dialog is the next step's job)
                    next("back on the map");
                return;
            }
            started = true;
            if (tapCooldown > 0.0f)
                return;
            tapCooldown = 1.0f;
            // After the battle: the post screen moves on with taps; the naming box is confirmed with the
            // name it was given.
            for (auto* child : bs->getChildren())
                if (auto* post = dynamic_cast<PROBattlePostScreen*>(child))
                {
                    for (auto* node : post->getChildren())
                        if (auto* naming = dynamic_cast<NameSelection*>(node))
                        {
                            std::vector<MenuItem*> confirm;
                            pressable(naming, confirm);
                            if (!confirm.empty())
                            {
                                const Rect box = confirm.front()->getBoundingBox();
                                AXLOGW("ROUTE battle: confirm the name \"{}\"", naming->textField()->text());
                                tapWorld(confirm.front()->getParent()->convertToWorldSpace(
                                    Vec2(box.getMidX(), box.getMidY())));
                                return;
                            }
                        }
                    AXLOGW("ROUTE battle: post screen, tap");
                    tapCenter();
                    return;
                }
            PROBattleTutorial* tutorial = nullptr;
            for (auto* child : bs->getChildren())
                if ((tutorial = dynamic_cast<PROBattleTutorial*>(child)))
                    break;
            constexpr unsigned kWaitingSteps = 0x8cdc9000u;  // as PROBattleTutorial::ccTouchesEnded
            const int ts                     = tutorial ? tutorial->step() : -1;
            if (tutorial && !(ts < 32 && ((1u << ts) & kWaitingSteps)))
            {
                AXLOGW("ROUTE battle: tutorial step {}, tap", ts);
                tapCenter();
                return;
            }
            std::vector<MenuItem*> items;
            pressable(bs, items);
            if (items.empty())
            {
                AXLOGW("ROUTE battle: tutorial step {}, nothing to press", ts);
                return;
            }
            // What to press, from what the battle code accepts: in an open item selector, the item the
            // tutorial explains (potion at step 19, standard chip at step 23); in an open party selector,
            // the monster to use the item on (or, when switching, another monster), except at step 27 where the
            // tutorial ignores the slots and wants Team again;
            // otherwise the one button the tutorial left enabled.
            PROBattleMenu* menu          = bs->getBattleMenu();
            PROBattleItemSelector* isel  = menu ? menu->getItemSelector() : nullptr;
            PROBattlePartySelector* psel = menu ? menu->getPartySelector() : nullptr;
            MenuItem* pick               = nullptr;
            if (isel)
            {
                const std::string want = ts == 19 ? "potion" : ts == 23 ? "standard chip" : "";
                for (auto* item : items)
                {
                    const auto& list = isel->itemsToDisplay();
                    const int tag    = item->getTag();
                    if (item->getParent() != isel->slotsMenu() || tag < 0 || tag >= static_cast<int>(list.size()))
                        continue;
                    if (want.empty() || lowercase(list[static_cast<size_t>(tag)].asString()) == want)
                    {
                        pick = item;
                        break;
                    }
                }
            }
            else if (psel && ts != 27)
            {
                for (auto* item : items)
                    if (item->getParent() == psel->getMenu() &&
                        (psel->mode() != "Freedom" || item->getTag() != bs->getPartyMonsterIndex()))
                    {
                        pick = item;
                        break;
                    }
            }
            if (!pick)
                for (auto* item : items)
                {
                    Node* parent = item->getParent();
                    if ((isel && parent == isel->slotsMenu()) || (psel && parent == psel->getMenu()))
                        continue;
                    if (dynamic_cast<PROVerticalScroller*>(parent->getParent()))
                        continue;  // scroll arrows
                    pick = item;
                    break;
                }
            if (!pick)
            {
                AXLOGW("ROUTE battle: tutorial step {}, no useful button among {}", ts, items.size());
                return;
            }
            const Rect box = pick->getBoundingBox();  // the centre, whatever the anchor
            const Vec2 at  = pick->getParent()->convertToWorldSpace(Vec2(box.getMidX(), box.getMidY()));
            AXLOGW("ROUTE battle: tutorial step {}, press item tag {} at ({:.0f},{:.0f}) of {}", ts, pick->getTag(),
                   at.x, at.y, items.size());
            tapWorld(at);
            return;
        }
        if (op == "dialogs")
        {
            if (!g)
                return;  // between scenes
            tapCooldown -= dt;
            if (busy(g))
            {
                idleTime = 0.0f;
                if (g->dialogManager() && g->dialogManager()->isActive() && tapCooldown <= 0.0f)
                {
                    tapCenter();
                    tapCooldown = 0.6f;
                }
            }
            else if ((idleTime += dt) >= 1.5f)
                next("no dialog for 1.5 s");
            if (stepTime > 600.0f)
                abort("still running after 600 s");
            return;
        }
        // The rest need the player in a running Game that isn't in a cutscene.
        if (stepTime > 90.0f)
        {
            abort(nsformat("no progress in 90 s (game %s, movie %d, dialog %d, player at (%.0f,%.0f))",
                           g ? "running" : "not running", g ? g->movieMode() : 0,
                           (g && g->dialogManager()) ? g->dialogManager()->isActive() : 0,
                           p ? p->getPosition().x : 0.0f, p ? p->getPosition().y : 0.0f));
            return;
        }
        if (op == "walk" && started && (!p || busy(g)))
        {
            next("interrupted (cutscene, dialog or scene change)");
            return;
        }
        if (!p || busy(g))
        {
            Input::shared().setTouchStick(false, 0);
            return;
        }
        if (op == "face")
        {
            // A short push of the stick, so the turn goes through the real movement code
            // (Player::changeDirection alone doesn't update what talking checks).
            const int deg = arg == "Right" ? 0 : arg == "Up" ? 90 : arg == "Left" ? 180 : 270;
            Input::shared().setTouchStick(true, deg);
            if (stepTime >= 0.15f)
                next("facing " + arg);
        }
        else if (op == "action")
        {
            // Press and release Space like a player, so the button's held state (which the game
            // checks every frame before allowing a talk) goes through the real path.
            auto* dispatcher = Director::getInstance()->getEventDispatcher();
            if (!started)
            {
                started = true;
                EventKeyboard down(EventKeyboard::KeyCode::KEY_SPACE, true);
                dispatcher->dispatchEvent(&down);
            }
            else if (stepTime >= 0.15f)
            {
                EventKeyboard up(EventKeyboard::KeyCode::KEY_SPACE, false);
                dispatcher->dispatchEvent(&up);
                next("pressed");
            }
        }
        else if (op == "goto" || op == "walk" || op == "encounter" || op == "grass")
        {
            // encounter:x1,y1,x2,y2 paces between two points until a battle starts.
            const auto parts = split(arg, ",");
            auto num         = [&](size_t i) { return ax::Value(parts.size() > i ? parts[i] : "0").asFloat(); };
            const bool pace  = op == "encounter";
            const bool tuft  = op == "grass";
            if ((pace || tuft) && g->enteringBattle())
            {
                next("battle started");
                return;
            }
            if (pace && stepTime > 120.0f)
            {
                abort("no encounter in 120 s");
                return;
            }
            const Vec2 pos = p->getPosition();
            if (!started)
            {
                started  = true;
                gotoGame = g;
                leg      = 0;
                bestDist = 1e9f;
            }
            Vec2 target = (pace && leg % 2) ? Vec2(num(2), num(3)) : Vec2(num(0), num(1));
            if (tuft)
            {
                // The shaking grass that holds a monster (which tuft is random, as in the original).
                Grass* found = nullptr;
                for (Grass* gr : g->grasses())
                    if (gr->vibrating() && !gr->getMonsterName().empty())
                    {
                        found = gr;
                        break;
                    }
                if (!found)
                {
                    // Every 5 s the map stills all grass and shakes new tufts a second later: wait that out.
                    if (stepTime < 10.0f)
                        return;
                    abort("no shaking grass with a monster on this map");
                    return;
                }
                // The encounter check (Game::checkPlayerCollisionWithGrass) tests the player's feet box, 15 to 35
                // points below the position, against a 4-point box on the tuft: it fires when the player stands
                // 13 to 37 points above the tuft. Stop inside that band, which the walk crosses from either side.
                target = found->getPosition() + Vec2(0.0f, 20.0f);
            }
            const float dist = pos.distance(target);
            if (dist <= 3.0f)
            {
                if (pace)
                {
                    ++leg;
                    bestDist = 1e9f;
                    idleTime = 0.0f;
                    return;
                }
                if (tuft)
                {
                    // The check runs every 0.05 s, so an encounter is due within moments of standing still.
                    stoodTime += dt;
                    Input::shared().setTouchStick(false, 0);
                    if (stoodTime > 2.0f)
                        abort(nsformat("no encounter at (%.0f,%.0f), above the monster's tuft", pos.x, pos.y));
                    return;
                }
                next(nsformat("arrived at (%.0f,%.0f)", pos.x, pos.y));
                return;
            }
            Vec2 d = target - pos;
            if (tuft && std::fabs(d.x) > 2.0f)
                d.y = 0.0f;  // line up first, then walk straight into the grass
            const float deg = std::atan2(d.y, d.x) * 180.0f / static_cast<float>(M_PI);
            Input::shared().setTouchStick(true, snapDegrees8(deg));
            // Stuck = no real progress toward the target (sliding along a wall doesn't count).
            if (dist < bestDist - 1.0f)
            {
                bestDist = dist;
                idleTime = 0.0f;
            }
            else if ((idleTime += dt) > 1.5f)
            {
                if ((pace || tuft) && g->enteringBattle())
                    next("battle started");
                else if (op == "walk")
                    next(nsformat("stopped at (%.0f,%.0f)", pos.x, pos.y));
                else
                    abort(nsformat("stuck at (%.0f,%.0f), target (%.0f,%.0f)", pos.x, pos.y, target.x, target.y));
            }
        }
        else
            abort("unknown step");
    }
};
}  // namespace

bool requested()
{
    return env("MICROMON_ROUTE") || env("MICROMON_ROUTE_LIVE") || env("MICROMON_LOAD") || env("MICROMON_START") ||
           env("MICROMON_SWITCHES") || env("MICROMON_HURT") || env("MICROMON_ITEMS");
}

void applyStartState()
{
    auto* gd = GameData::sharedData();
    // A copy of a save (the DATA file the game writes) to start from, as the title screen's Continue does.
    if (const char* save = env("MICROMON_LOAD"))
    {
        auto* fu        = FileUtils::getInstance();
        const auto data = fu->getDataFromFile(save);
        if (!data.isNull() && fu->writeDataToFile(data, gd->dataFilePath()))
        {
            gd->loadGame();
            AXLOGW("ROUTE loaded {} (map {})", save, gd->mapName());
        }
        else
            AXLOGW("ROUTE could not load {}", save);
    }
    if (const char* sw = env("MICROMON_SWITCHES"))
    {
        for (const auto& pair : split(sw, ","))
        {
            const auto kv = split(pair, "=");
            if (kv.size() == 2)
                gd->switches()[kv[0]] = ax::Value(kv[1]);
        }
        AXLOGW("ROUTE switches {}", sw);
    }
    if (const char* hurt = env("MICROMON_HURT"))
    {
        // Lowers every party monster's HP, to test healing items outside a battle.
        auto it = gd->playerData().find("PlayerMobimon");
        if (it != gd->playerData().end() && it->second.getType() == ax::Value::Type::VECTOR)
            for (auto& monster : it->second.asValueVector())
            {
                if (monster.getType() != ax::Value::Type::MAP)
                    continue;
                auto stats = monster.asValueMap().find("Stats");
                if (stats == monster.asValueMap().end() || stats->second.getType() != ax::Value::Type::MAP)
                    continue;
                auto& map       = stats->second.asValueMap();
                const int maxHP = map["MAXHP"].asInt();
                map["HP"]       = ax::Value(std::max(0, std::min(ax::Value(hurt).asInt(), maxHP - 1)));
            }
        AXLOGW("ROUTE hurt {}", hurt);
    }
    if (const char* items = env("MICROMON_ITEMS"))
    {
        // Sets backpack amounts, e.g. to catch monsters for a save state with the best chips.
        for (const auto& pair : split(items, ","))
        {
            const auto kv = split(pair, "=");
            auto it       = gd->itemsData().find(kv[0]);
            if (kv.size() == 2 && it != gd->itemsData().end() && it->second.getType() == ax::Value::Type::MAP)
                it->second.asValueMap()["Amount"] = ax::Value(ax::Value(kv[1]).asInt());
            else
                AXLOGW("ROUTE no item {}", pair);
        }
        AXLOGW("ROUTE items {}", items);
    }
    if (const char* start = env("MICROMON_START"))
    {
        const auto parts = split(start, ",");
        if (parts.size() == 3)
        {
            gd->setMapName(parts[0]);
            gd->setPlayerPosition(Vec2(ax::Value(parts[1]).asFloat(), ax::Value(parts[2]).asFloat()));
            gd->setPlayerDirection("Down");
            // A loaded save stores the position in points, so Game would not convert the tile.
            gd->setSaveDataWasLoaded(false);
            AXLOGW("ROUTE start {}", start);
        }
    }
}

void startRoute()
{
    const char* route = env("MICROMON_ROUTE");
    const char* live  = env("MICROMON_ROUTE_LIVE");
    if (!route && !live)
        return;
    static Runner runner;
    if (route)
        runner.steps = split(route, ";");
    if (live)
    {
        runner.liveFile = live;
        std::ifstream in(live);  // lines already in the file are old commands
        for (std::string line; std::getline(in, line);)
            ++runner.liveLines;
    }
    AXLOGW("ROUTE {} steps", runner.steps.size());
    Director::getInstance()->getScheduler()->schedule([](float dt) { runner.tick(dt); }, &runner, 0.0f, false,
                                                      "debugroute");
}
}  // namespace mm::debugroute
