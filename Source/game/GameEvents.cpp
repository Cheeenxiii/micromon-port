#include "game/Game.h"

#include "core/Audio.h"
#include "core/Input.h"
#include "game/Bubble.h"
#include "game/Bubblex.h"
#include "game/CurrencyView.h"
#include "game/EagleView.h"
#include "game/EagleViewController.h"
#include "game/Event.h"
#include "game/EventActions.h"
#include "game/GameData.h"
#include "game/KeyItems.h"
#include "game/OMap.h"
#include "game/Pet.h"
#include "game/Player.h"
#include "game/SpriteCharacter.h"

#include <cstdio>

// Game methods of the event system: script interpreter, conditions, action button,
// event triggers. Split from Game.cpp so the event system can be translated separately.
// The script interpreter itself lives in EventActions*.cpp.

using namespace ax;

namespace mm
{
namespace
{
// [NSString stringWithFormat:@"%p", node]: key of Game::bubblexes.
std::string pointerKey(const void* p)
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%p", p);
    return buf;
}
}  // namespace

// PORT: -[Game interpretEvent:]  @ 0x00079ddc
// Translated in EventActions (Source/game/EventActions.cpp).
void Game::interpretEvent(Event* event0)
{
    EventActions::interpretEvent(*this, event0);
}

// PORT: -[Game interpretCondition:]  @ 0x000793bc
// Translated in EventActions (Source/game/EventActions.cpp).
bool Game::interpretCondition(const ax::ValueVector& condition0)
{
    return EventActions::interpretCondition(*this, condition0);
}

// PORT: -[Game interpretEvents]  @ 0x000972d0
void Game::interpretEvents()
{
    // Legacy trigger system (OVERLAP events from the old event dictionaries).
    if (_dayTransitionActive || _questSceneActive || _shopSceneActive)
        return;
    const Vec2 playerPos = _player ? _player->getPosition() : Vec2::ZERO;
    Vec2 tile            = tileCoordForPosition(playerPos);
    tile.y               = tile.y + -1.0f;
    const ax::ValueVector events(_events);
    for (const auto& value : events)
    {
        const ax::ValueMap& ev = asMap(value);
        if (at(ev, "_trigger").asString() != "OVERLAP")
            continue;
        // Axmol gives object coordinates in points; the original read 64 px tile pixels (x2).
        const float ex     = at(ev, "x").asFloat() * AX_CONTENT_SCALE_FACTOR() * 0.015625f;
        const float ey     = at(ev, "y").asFloat() * AX_CONTENT_SCALE_FACTOR() * 0.015625f;
        const Size mapSize = (_map && _map->map()) ? _map->map()->getMapSize() : Size::ZERO;
        const float row    = (mapSize.height - ey) + -2.0f;
        // Quirk kept: compares the row with tile.x unless tile.x matches the column.
        float compared = tile.x;
        if (tile.x == ex)
            compared = tile.y;
        if (compared == row)
        {
            // The candidate list didn't have it; the maps' action1 values are comma-separated
            // ("TRANSFER,Navia_Docks,68,25,Left").
            ax::ValueVector parts;
            for (const auto& p : split(at(ev, "action1").asString(), ","))
                parts.push_back(ax::Value(p));
            EventActions::interpretAction(*this, parts, ev);
        }
    }
}

// PORT: -[Game interpretAction:fromEvent:]  @ 0x000975dc
// Translated in EventActions (Source/game/EventActions.cpp).
void Game::interpretActionFromEvent(const ax::ValueVector& action0, const ax::ValueMap& event1)
{
    EventActions::interpretAction(*this, action0, event1);
}

// PORT: -[Game interpretAutomaticEvents]  @ 0x000710ec
void Game::interpretAutomaticEvents()
{
    _automaticEventsInterpreted = true;
    // Iterates a copy: scripts can kill events (the original would throw on mutation).
    const ax::Vector<Event*> events(_eventNodes);
    for (Event* ev : events)
    {
        if (lowercase(at(ev->eventData(), "_trigger").asString()) == "auto")
            EventActions::interpretEvent(*this, ev);
    }
}

// PORT: -[Game actionButtonPressed]  @ 0x00078d88
void Game::actionButtonPressed()
{
    if (_movingToMap || _movieMode || _interfaceTutorial || popupManagerActive())
        return;
    const int tag = _actionButton ? _actionButton->getTag() : 0;
    if (tag == 3 && (_canInteract || !_playerRunning) && _canTalkToEvent)
    {
        for (Aguja* a : _agujas)
        {
            if (a->number() == _tempAguja && !a->moving() && !a->lifted())
            {
                a->rise();
                _actionButton->setTag(1);
                changeActionButtonState("Run");
            }
        }
        return;
    }
    if (_puzzleModeActive || _dayTransitionActive || _questSceneActive || _shopSceneActive || _usingConfirmationBox)
        return;

    const Rect front = _player ? _player->getFrontRect() : Rect::ZERO;
    auto* ev         = static_cast<Event*>(eventCollidesWith(front));
    Event* trigger   = nullptr;
    if (ev == nullptr)
    {
        auto* sign = dynamic_cast<Event*>(signCollidesWith(front));
        if (sign && at(sign->eventData(), "_trigger").asString() == "ACTION" && (_canInteract || !_playerRunning) &&
            _canTalkToEvent)
        {
            const std::string dir = (_player && _player->sprite()) ? _player->sprite()->direction() : std::string();
            if (sign->canTriggerWithDirection(dir))
                trigger = sign;  // (TFLog "BANG! (SIGN)" dropped)
        }
    }
    else if (at(ev->eventData(), "_trigger").asString() == "ACTION" && (_canInteract || !_playerRunning) &&
             _canTalkToEvent)
    {
        const std::string dir = (_player && _player->sprite()) ? _player->sprite()->direction() : std::string();
        if (ev->canTriggerWithDirection(dir))
            trigger = ev;  // (TFLog "BANG!" dropped)
    }
    if (trigger)
        EventActions::interpretEvent(*this, trigger);

    _canInteract = true;
    if (!_dashing)
    {
        GameData* gd = GameData::sharedData();
        if (!gd->usingVehicle() && gd->boolForSwitch("HaveRunningShoes") && Input::shared().joystickActive())
        {
            if (!_mightDash)
            {
                _mightDash = true;
                schedule([this](float) { mightNotDash(); }, 0.6f, "mightNotDash");
            }
            else if (_player && 20.0f <= _player->stamina())
            {
                dash();
            }
        }
    }
}

// PORT: -[Game checkForPressedActionButton]  @ 0x000a45d4
void Game::checkForPressedActionButton()
{
    const bool selected = _actionButton && _actionButton->isSelected();
    if (!_actionButtonDowned && selected)
    {
        _actionButtonDowned = true;
        _canTalkToEvent     = true;
    }
    if (!(_actionButton && _actionButton->isSelected()))
    {
        _actionButtonDowned = false;
        _canTalkToEvent     = true;
    }
}

// PORT: -[Game resumeWaitingEvent]  @ 0x000aa2b8
void Game::resumeWaitingEvent()
{
    unschedule("resumeWaitingEvent");
    Event* ev     = _waitingEvent;
    _waitingEvent = nullptr;
    EventActions::interpretEvent(*this, ev);
}

// PORT: -[Game eventCollidesWith:]  @ 0x00092688
Event* Game::eventCollidesWith(const ax::Rect& with0)
{
    // Returns the first event with "_collision?" = YES whose collision rect intersects.
    for (Event* ev : _eventNodes)
    {
        if (at(ev->eventData(), "_collision?").asString() == "YES" && with0.intersectsRect(ev->getCollisionRect()))
            return ev;
    }
    return nullptr;
}

// PORT: -[Game eventOverlapsWith:]  @ 0x00092928
Event* Game::eventOverlapsWith(const ax::Rect& with0)
{
    for (Event* ev : _eventNodes)
    {
        if (at(ev->eventData(), "_collision?").asString() == "NO" && with0.intersectsRect(ev->getCollisionRect()))
            return ev;
    }
    return nullptr;
}

// PORT: -[Game createBubblexOnTarget:ofType:]  @ 0x000aa370
void Game::createBubblexOnTargetOfType(const std::string& target0, const std::string& type1)
{
    const std::string target = lowercase(target0);
    std::string key;
    Node* node = nullptr;
    Vec2 pos   = Vec2::ZERO;
    if (target == "player")
    {
        key = pointerKey(_player);
        if (_player)
        {
            pos  = _player->getPosition();
            node = _player;
        }
    }
    else
    {
        // The last event whose "_actions" matches wins.
        for (Event* ev : _eventNodes)
        {
            if (EventActions::lowerActionsName(ev) == target)
            {
                key  = pointerKey(ev);
                pos  = ev->getPosition();
                node = ev;
            }
        }
    }

    auto& bx = EventActions::bubblexes(*this);
    if (mm::Bubblex* old = bx.at(key))
    {
        old->removeFromParentAndCleanup(true);
        bx.erase(key);
    }
    auto* bubblex = mm::create<mm::Bubblex>([&](mm::Bubblex* b) { return b->initWithTypeOnNode(type1, node); });
    if (!bubblex)
        return;
    int offset = 0;  // uninitialised in the original for other targets
    if (target == "lar")
        offset = 20;
    else if (target == "flamax")
        offset = -5;
    if (!GameData::sharedData()->ipad())
        bubblex->setPosition(Vec2(pos.x + -20.0f, pos.y + 55.0f + static_cast<float>(offset)));
    else
        bubblex->setPosition(Vec2(pos.x + -40.0f, pos.y + 110.0f + static_cast<float>(offset) * 2.0f));
    if (_map)
        _map->addChild(bubblex, 1000);
    bx.insert(key, bubblex);

    if (auto* sprite = bubblex->getSprite())
    {
        sprite->setScale(0.1f);
        sprite->runAction(Sequence::create(ScaleTo::create(0.1f, 1.3f), ScaleTo::create(0.05f, 1.0f), nullptr));
    }
    if (lowercase(type1) == "exclamation")
    {
        const float a = _usingIPad ? 8.0f : 4.0f;
        const float b = _usingIPad ? -16.0f : -8.0f;
        const float c = _usingIPad ? 8.0f : 4.0f;
        auto* shake =
            Repeat::create(Sequence::create(MoveBy::create(0.03f, Vec2(a, 0.0f)), MoveBy::create(0.06f, Vec2(b, 0.0f)),
                                            MoveBy::create(0.03f, Vec2(c, 0.0f)), nullptr),
                           5);
        shake->setTag(2000);
        bubblex->runAction(shake);
    }
    updateBubblexes();
    if (!_thereWasAConfirmationBox)
        Audio::shared().playEffect("BubblePop.wav");
}

// PORT: -[Game updateBubblexes]  @ 0x000aa9d8
void Game::updateBubblexes()
{
    // Scheduled every 0.02 s by -[Game init].
    if (_preDealloced)
        return;
    auto& bx = EventActions::bubblexes(*this);
    std::vector<std::string> toRemove;
    for (const auto& key : bx.keys())
    {
        mm::Bubblex* b = bx.at(key);
        if (!b)
            continue;
        b->updateSprite();
        b->setTimer(b->timer() + 0.02f);
        const std::string type = lowercase(b->type());
        float limit            = 2.2f;
        if (type != "tired")
            limit = (type == "sick") ? 2.2f : 1.0f;
        if (!(b->timer() < limit) && type != "talk")
            toRemove.push_back(key);

        if (b->getActionByTag(2000) == nullptr)
        {
            Node* node = b->getNode();
            if (node)
            {
                int xOff = 0;
                int yOff = 0;
                if (node != _player)
                {
                    if (auto* ev = dynamic_cast<Event*>(node))
                    {
                        const std::string actions = at(ev->eventData(), "_actions").asString();
                        if (actions == "Lar")
                        {
                            yOff = 20;
                        }
                        else if (actions == "Tornado1")
                        {
                            xOff = 20;
                            yOff = 15;
                        }
                        // The original also compares with "Tornado2" and ignores the result
                        // (both outcomes give 0,0; checked in the disassembly at 0xaaf2a).
                    }
                }
                const Vec2 p = node->getPosition();
                if (!GameData::sharedData()->ipad())
                    b->setPosition(
                        Vec2(static_cast<float>(xOff) + (p.x + -20.0f), static_cast<float>(yOff) + (p.y + 55.0f)));
                else
                    b->setPosition(Vec2(static_cast<float>(xOff) * 2.0f + (p.x + -40.0f),
                                        static_cast<float>(yOff) * 2.0f + (p.y + 110.0f)));
            }
        }
    }
    for (const auto& key : toRemove)
    {
        if (mm::Bubblex* b = bx.at(key))
            b->removeFromParentAndCleanup(true);
        bx.erase(key);
    }
}

// PORT: -[Game createActionButton]  @ 0x000780fc
void Game::createActionButton()
{
    _actionButton = MenuItemImage::create("ActionButtonRun1.png", "ActionButtonRun2.png",
                                          [this](ax::Object*) { actionButtonPressed(); });
    _actionButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _actionButton->setPosition(Vec2(winSize().width + 5.0f, 0.0f));
    if (GameData::sharedData()->ipad())
    {
        const Vec2 p = _actionButton->getPosition();
        _actionButton->setPosition(Vec2(p.x + 14.0f, p.y));
    }
    auto* menu = Menu::create(_actionButton, nullptr);
    menu->setPosition(Vec2(16.0f, 0.0f));
    addChild(menu, 2000);
}

// PORT: -[Game enableActionButton]  @ 0x0006d6fc
void Game::enableActionButton()
{
    if (_actionButton)
        _actionButton->setEnabled(true);
    unschedule("enableActionButton");
}

// PORT: -[Game disableActionButton]  @ 0x0006d744
void Game::disableActionButton()
{
    if (_actionButton)
        _actionButton->setEnabled(false);
    unschedule("disableActionButton");
}

// PORT: -[Game changeActionButtonState:]  @ 0x000a40d8
// Translated in EventActions (Source/game/EventActions.cpp).
void Game::changeActionButtonState(const std::string& state0)
{
    EventActions::changeActionButtonState(*this, state0);
}

void EventActions::changeActionButtonState(Game& game, const std::string& state)
{
    if (state == game._actionButtonState)
        return;
    game._actionButtonState = state;
    // (the original reads [actionButton opacity] and, for "Run", boolForSwitch:CanLeaveResearch,
    //  without using the results)
    MenuItemImage* button = game._actionButton;
    std::string normal;
    std::string selected;
    uint8_t opacity = 255;
    if (state == "Run")
    {
        normal   = "31.png";
        selected = "32.png";
        opacity  = GameData::sharedData()->boolForSwitch("CanLeaveResearch") ? 255 : 120;
    }
    else if (state == "Talk")
    {
        normal   = "111.png";
        selected = "112.png";
    }
    else if (state == "Check")
    {
        normal   = "121.png";
        selected = "122.png";
    }
    else if (state == "Door")
    {
        normal   = "131.png";
        selected = "132.png";
    }
    else if (state == "Aguja")
    {
        normal   = "ActionButtonAguja1.png";
        selected = "ActionButtonAguja2.png";
    }
    else if (state == "Puzzle")
    {
        normal   = "ActionButtonPuzzle1.png";
        selected = "ActionButtonPuzzle2.png";
    }
    if (!button)
        return;
    if (!normal.empty())
    {
        button->setNormalImage(Sprite::create(normal));
        button->setSelectedImage(Sprite::create(selected));
    }
    button->setOpacity(opacity);
}

// PORT: -[Game buttonPressed:]  @ 0x000782c8
void Game::buttonPressed(ax::Object* pressed0)
{
    // Debug teleport / test-battle menu.
    auto* sender  = dynamic_cast<Node*>(pressed0);
    const int tag = sender ? sender->getTag() : 0;
    std::string map;
    std::string dir;
    float x = 0.0f;
    float y = 0.0f;
    switch (tag)
    {
    case 1:
        map = "town_navia_1";
        dir = "DOWN";
        x   = 12.0f;
        y   = 9.0f;
        break;
    case 2:
        map = "town_magma_1";
        dir = "DOWN";
        x   = 10.0f;
        y   = 8.0f;
        break;
    case 3:
        map = "thundara_seccion_1";
        dir = "DOWN";
        x   = 10.0f;
        y   = 2.0f;
        break;
    case 4:
        map = "town_aera_1";
        dir = "DOWN";
        x   = 15.0f;
        y   = 3.0f;
        break;
    case 5:
        map = "militia_seccion_1";
        dir = "DOWN";
        x   = 11.0f;
        y   = 13.0f;
        break;
    case 6:
        map = "town_mineralia_1";
        dir = "DOWN";
        x   = 11.0f;
        y   = 11.0f;
        break;
    case 7:
        map = "navia_wm_1";
        dir = "DOWN";
        x   = 23.0f;
        y   = 1.0f;
        break;
    case 9:
        map = "minisite_research";
        dir = "DOWN";
        x   = 18.0f;
        y   = 5.0f;
        break;
    case 10:
        map = "route_3";
        dir = "DOWN";
        x   = 3.0f;
        y   = 3.0f;
        break;
    case 11:
        map = "route_5";
        dir = "RIGHT";
        x   = 18.0f;
        y   = 3.0f;
        break;
    case 12:
        map = "CloneWorld";
        dir = "RIGHT";
        x   = 18.0f;
        y   = 3.0f;
        break;
    case 13:
        map = "minisite_hallway";
        dir = "UP";
        x   = 10.0f;
        y   = 3.0f;
        break;
    case 14:
        map = "safari_navia";
        dir = "DOWN";
        x   = 12.0f;
        y   = 5.0f;
        break;
    case 15:
        map = "safari_magma";
        dir = "DOWN";
        x   = 13.0f;
        y   = 8.0f;
        break;
    case 16:
        map = "safari_aera";
        dir = "DOWN";
        x   = 8.0f;
        y   = 3.0f;
        break;
    case 17:
        map = "safari_mineralia";
        dir = "DOWN";
        x   = 2.0f;
        y   = 5.0f;
        break;
    case 18:
        map = "Clone";
        dir = "DOWN";
        x   = 7.0f;
        y   = 7.0f;
        break;
    case 19:
        map = "wtf";
        dir = "DOWN";
        x   = 12.0f;
        y   = 12.0f;
        break;
    case 20:
        map = "temp";
        dir = "DOWN";
        x   = 5.0f;
        y   = 2.0f;
        break;
    case 21:
        map = "route_6_1";
        dir = "DOWN";
        x   = 5.0f;
        y   = 5.0f;
        break;
    case 23:
        GameData::sharedData()->setExtraPostion(Vec2(16.0f, 0.0f));
        map = "minisite_growtown";
        dir = "Up";
        x   = 10.0f;
        y   = 2.0f;
        break;
    case 24:
        GameData::sharedData()->setExtraPostion(Vec2(0.0f, 16.0f));
        map = "minisite_root";
        dir = "Up";
        x   = 8.0f;
        y   = 4.0f;
        break;
    case 25:
        map = "minisite_ending";
        dir = "Down";
        x   = 6.0f;
        y   = 6.0f;
        break;
    case 22:
    {
        auto* gd          = GameData::sharedData();
        ax::ValueMap data = gd->generateDataForMicromonWithLevelAndGrowthRate("Eldergust", 25, 1);
        data["Skills"]    = ax::ValueVector{Value("Focus Attack")};
        gd->tempBattleInformation()["Background"]     = "BattleBackground_Magma.png";
        gd->tempBattleInformation()["TerrainElement"] = "Normal";
        gd->setTemp_mob_data(data);
        transitionToBattle();
        return;
    }
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    {
        // Test battles against a level 15 wild monster on each region's background.
        static const char* const kMonsters[]    = {"Aquarion", "Caterpot", "Nocturna", "Rabsey",
                                                   "Simia",    "Parco",    "Spicus"};
        static const char* const kBackgrounds[] = {"BattleBackground_Navia.png",  "BattleBackground_Magma.png",
                                                   "BattleBackground_Aera.png",   "BattleBackground_Mineralia.png",
                                                   "BattleBackground_Route1.png", "BattleBackground_Route2.png",
                                                   "BattleBackground_Dungeon.png"};
        auto* gd                                = GameData::sharedData();
        ax::ValueMap data = gd->generateDataForMicromonWithLevelAndGrowthRate(kMonsters[tag - 30], 15, 10);
        gd->tempBattleInformation()["Background"] = kBackgrounds[tag - 30];
        gd->setTemp_mob_data(data);
        transitionToBattle();
        return;
    }
    case 37:
        if (getChildByTag(0xaf173))
        {
            for (int i = 5; i != 0; --i)
            {
                if (Node* n = getChildByTag(0xaf173))
                    n->removeFromParentAndCleanup(true);
            }
            _teleportInterfaceOpen = false;
            if (_teleportButton)
            {
                _teleportButton->setEnabled(true);
                _teleportButton->setVisible(true);
            }
            if (_actionButton)
                _actionButton->setVisible(true);
            if (_vehicleMenu)
                _vehicleMenu->setVisible(true);
            if (_newQuestButton)
                _newQuestButton->setVisible(true);
            if (_currencyView)
                _currencyView->setVisible(true);
            if (_eagleMap)
                _eagleMap->setVisible(true);
            if (_keyItems)
                _keyItems->setVisible(true);
            if (_actionButton)
                _actionButton->setVisible(true);
            if (_backpackButton)
                _backpackButton->setVisible(true);
            if (_microDexButton)
                _microDexButton->setVisible(true);
        }
        return;
    default:
        return;
    }
    transferToMapWithPositionAndDirection(map, Vec2(x, y), dir);
}

// PORT: -[Game checkForEventZPosition]  @ 0x000a3e1c
void Game::checkForEventZPosition()
{
    if (_preDealloced)
        return;
    const Vec2 p  = _player ? _player->getPosition() : Vec2::ZERO;
    const Size ws = winSize();
    // Rect around the player: one screen wide, two screens high.
    const Rect view(p.x - ws.width * 0.5f, p.y - ws.height, ws.width, ws.height + ws.height);
    for (Event* ev : _eventNodes)
    {
        if (view.intersectsRect(ev->getCollisionRect()))
            ev->updateZPosition(static_cast<int>(_player ? _player->getPosition().y : 0.0f));
    }
}

// PORT: -[Game executeQuestSignalChange:]  @ 0x00079c1c
// Translated in EventActions (Source/game/EventActions.cpp).
void Game::executeQuestSignalChange(const ax::ValueVector& change0)
{
    EventActions::executeQuestSignalChange(*this, change0);
}

void EventActions::executeQuestSignalChange(Game& game, const ax::ValueVector& change)
{
    auto& signals = GameData::sharedData()->eventQuestSignalData();
    for (size_t i = 0; i < change.size(); ++i)
    {
        const ax::ValueMap& c               = asMap(change[i]);
        signals[at(c, "Target").asString()] = at(c, "Value");
    }
    for (Event* ev : game._eventNodes)
        ev->refreshQuestSignal();
    if (game._eagleMap && game._eagleMap->map())
        game._eagleMap->map()->updateQuestSignals();
}

// PORT: -[Game interpretDirection:]  @ 0x00097768
int Game::interpretDirection(const std::string& direction0)
{
    if (direction0 == "Down")
        return 2;
    if (direction0 == "Up")
        return 8;
    if (direction0 == "Right")
        return 6;
    if (direction0 == "Left")
        return 4;
    return 0;  // uninitialised register in the original
}

// PORT: -[Game interpretPushWithDirection:matrixPoint:]  @ 0x00090560
void Game::interpretPushWithDirectionMatrixPoint(const std::string& direction0, int point1)
{
    // point1 is the keypad-style cell (1,3,7,9 = corners) the push comes from.
    const float step = _usingIPad ? 3.0f : 1.5f;
    std::string body;  // getBodyRectForDirection: and lastPushDirection
    float dx = 0.0f;
    float dy = 0.0f;
    if (direction0 == "up")
    {
        if (point1 == 9)
        {
            body = "right";
            dx   = step;
        }
        else if (point1 == 7)
        {
            body = "left";
            dx   = -step;
        }
        else
            return;
    }
    else if (direction0 == "down")
    {
        if (point1 == 3)
        {
            body = "right";
            dx   = step;
        }
        else if (point1 == 1)
        {
            body = "left";
            dx   = -step;
        }
        else
            return;
    }
    else if (direction0 == "right")
    {
        // Quirk kept: "up" moves y by -step and "down" by +step.
        if (point1 == 7)
        {
            body = "down";
            dy   = step;
        }
        else if (point1 == 1)
        {
            body = "up";
            dy   = -step;
        }
        else
            return;
    }
    else if (direction0 == "left")
    {
        if (point1 == 9)
        {
            body = "down";
            dy   = step;
        }
        else if (point1 == 3)
        {
            body = "up";
            dy   = -step;
        }
        else
            return;
    }
    else
    {
        return;
    }

    const Rect bodyRect = getBodyRectForDirection(body);
    if (_lastPushDirection.empty())
        _lastPushDirection = lowercase(body);
    if (_lastPushDirection != lowercase(body))
        return;
    if (rectCollidesWithCollision(bodyRect))
        return;
    if (_player)
    {
        const Vec2 p = _player->getPosition();
        _player->setPosition(Vec2(p.x + dx, p.y + dy));
    }
    if (Pet* pet = this->pet())
    {
        const Vec2 p = pet->getPosition();
        pet->setPosition(Vec2(p.x + dx, p.y + dy));
    }
}

// PORT: -[Game createEventIcon:at:]  @ 0x0008ffb8
// Translated in EventActions (Source/game/EventActions.cpp).
void Game::createEventIconAt(const std::string& icon0, const ax::Vec2& at1)
{
    EventActions::createEventIcon(*this, icon0, at1);
}

void EventActions::createEventIcon(Game& game, const std::string& icon, const ax::Vec2& at)
{
    auto* sprite = Sprite::create(icon);
    if (!sprite)
        return;
    sprite->setPosition(at);
    game.addChild(sprite, 100);
}

// PORT: -[Game interpretAction:fromEvent:] (real version, see Game::interpretActionFromEvent)
void EventActions::interpretAction(Game& game, const ax::ValueVector& action, const ax::ValueMap& event)
{
    (void)event;
    if (at(action, 0).asString() != "TRANSFER")
        return;
    game.unschedule("checkJoystick");
    game.unschedule("interpretEvents");
    const float x = at(action, 2).asFloat();
    const float y = at(action, 3).asFloat();
    GameData::sharedData()->setMapName(at(action, 1).asString());
    GameData::sharedData()->setPlayerPosition(Vec2(x, y));
    Director::getInstance()->replaceScene(TransitionFade::create(1.5f, Game::scene()));
}

// PORT: -[Game displayBubbleOfType:]  @ 0x000a50c4
void Game::displayBubbleOfType(const std::string& type0)
{
    if (_bubble != nullptr)
        return;
    _bubble = mm::create<Bubble>([&](Bubble* b) { return b->initWithType(type0); });
    if (!_bubble)
        return;
    _bubble->retain();  // alloc/init in the original, released by removeBubble
    const Vec2 mapPos    = _map ? _map->getPosition() : Vec2::ZERO;
    const Vec2 playerPos = _player ? _player->getPosition() : Vec2::ZERO;
    if (!_usingIPad)
        _bubble->setPosition(Vec2(mapPos.x + playerPos.x + -10.0f, mapPos.y + playerPos.y + 50.0f));
    else
        _bubble->setPosition(Vec2(mapPos.x + playerPos.x + -30.0f, mapPos.y + playerPos.y + 90.0f));
    addChild(_bubble, 2000);
    if (lowercase(type0) == "talk")
    {
        if (_shownTalkingBubble)
            return;
        _shownTalkingBubble = true;
    }
    if (auto* sprite = dynamic_cast<Node*>(_bubble->getSprite()))
    {
        sprite->setScale(0.1f);
        sprite->runAction(Sequence::create(ScaleTo::create(0.1f, 1.3f), ScaleTo::create(0.05f, 1.0f), nullptr));
    }
    Audio::shared().playEffect("BubblePop.wav");
}

// PORT: -[Game removeBubble]  @ 0x000a5488
void Game::removeBubble()
{
    unschedule("removeBubble");
    if (_bubble == nullptr)
        return;
    _bubble->kill();
    removeChild(_bubble, true);
    _bubble->release();
    _bubble = nullptr;
}

// PORT: -[Game removeBubble:]  @ 0x000a8b20
void Game::removeBubble(ax::Object* bubble0)
{
    (void)bubble0;
    if (_monsterBubble)
        _monsterBubble->removeFromParentAndCleanup(true);
    _monsterBubble = nullptr;
    unschedule("updateMonsterYellBubble");
}

}  // namespace mm
