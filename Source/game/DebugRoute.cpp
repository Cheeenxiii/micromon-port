#include "game/DebugRoute.h"

#include <cmath>
#include <cstdlib>

#include "axmol.h"
#include "core/Compat.h"
#include "core/Input.h"
#include "game/DialogManager.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/Grass.h"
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
        Director::getInstance()->end();  // don't leave an unattended run idling
    }

    void tick(float dt)
    {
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

void applyStartState()
{
    auto* gd = GameData::sharedData();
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
    if (const char* start = env("MICROMON_START"))
    {
        const auto parts = split(start, ",");
        if (parts.size() == 3)
        {
            gd->setMapName(parts[0]);
            gd->setPlayerPosition(Vec2(ax::Value(parts[1]).asFloat(), ax::Value(parts[2]).asFloat()));
            gd->setPlayerDirection("Down");
            AXLOGW("ROUTE start {}", start);
        }
    }
}

void startRoute()
{
    const char* route = env("MICROMON_ROUTE");
    if (!route)
        return;
    static Runner runner;
    runner.steps = split(route, ";");
    AXLOGW("ROUTE {} steps", runner.steps.size());
    Director::getInstance()->getScheduler()->schedule([](float dt) { runner.tick(dt); }, &runner, 0.0f, false,
                                                      "debugroute");
}
}  // namespace mm::debugroute
