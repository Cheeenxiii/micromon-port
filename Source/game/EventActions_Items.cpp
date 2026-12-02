// Event-script action handlers, group "Items" .
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/ConfirmationBox.h"
#include "game/CurrencyView.h"
#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/Sunburst.h"

using namespace ax;

namespace mm
{
// PORT-ACTION: ShowItem
// Original branch: ie.m lines 1177-1368.
EventActions::Flow EventActions::ShowItem(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string item = at(action, "Item").asString();
    GameData* gd           = GameData::sharedData();
    const ax::Value& data  = at(gd->itemsData(), item);
    if (data.isNull())
        return Flow::Continue;
    const ax::Value& iconV = at(asMap(data), "Icon");
    if (iconV.isNull())
        return Flow::Continue;
    const std::string icon = iconV.asString();
    const std::string who  = lowercase(at(action, "Event").asString());

    Node* node     = Node::create();
    Sprite* sprite = Sprite::create(icon);
    node->addChild(sprite, 10);

    // Position: only the "player" case is set (screen position = map position + player position);
    // any other event name leaves the node at CGPointZero, as in the original.
    Vec2 pos = Vec2::ZERO;
    if (who == "player")
    {
        const Vec2 mapPos    = game._map ? game._map->getPosition() : Vec2::ZERO;
        const Vec2 playerPos = game._player ? game._player->getPosition() : Vec2::ZERO;
        pos                  = mapPos + playerPos;
    }
    node->setPosition(pos);
    game.addChild(node, 3000);
    sprite->setOpacity(0);

    const float rise = game._usingIPad ? 110.0f : 55.0f;
    node->runAction(Sequence::create(MoveBy::create(0.45f, Vec2(0, rise)), DelayTime::create(2.0f),
                                     MoveBy::create(0.45f, Vec2(0, -rise)),
                                     CallFuncN::create([&game](Node* n) { game.killNode(n); }), nullptr));
    sprite->runAction(Sequence::create(FadeIn::create(0.45f), DelayTime::create(2.0f), FadeOut::create(0.45f), nullptr));

    Sunburst* sun = mm::create<Sunburst>([](Sunburst* o) { return o->initWithScaling(0.3f); });
    sun->setPosition(Vec2::ZERO);
    node->addChild(sun, 5);
    if (Node* base = static_cast<Node*>(sun->getBase()))
    {
        for (Node* child : base->getChildren())
            child->runAction(Sequence::create(DelayTime::create(2.45f), FadeOut::create(0.45f), nullptr));
    }
    return Flow::Continue;
}

// PORT-ACTION: ReceiveGold
// Original branch: ie.m lines 1426-1459.
EventActions::Flow EventActions::ReceiveGold(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData::sharedData()->addGold(at(action, "Amount").asInt());
    if (boolValue(at(action, "Notify")))
    {
        const std::string line = nsformat("Received %d coins!", at(action, "Amount").asInt());
        addNotification(game, ax::ValueVector{ax::Value(line)}, "General_Gold.png", "ItemSound.mp3", 2.5f,
                        "Notification.png", "NotificationHeader_ItemReceived.png");
    }
    return Flow::Continue;
}

// PORT-ACTION: ReceiveDiamonds
// Original branch: ie.m lines 1463-1498.
EventActions::Flow EventActions::ReceiveDiamonds(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    GameData::sharedData()->addDiamonds(at(action, "Amount").asInt());
    if (boolValue(at(action, "Notify")))
    {
        const std::string line = nsformat("Received %d Diamonds!", at(action, "Amount").asInt());
        addNotification(game, ax::ValueVector{ax::Value(line)}, "General_Diamond.png", "ItemSound.mp3", 2.5f,
                        "Notification.png", "NotificationHeader_ItemReceived.png");
    }
    // LAB_000831b0: [currencyView setVisible:YES]
    if (game._currencyView)
        game._currencyView->setVisible(true);
    return Flow::Continue;
}

// PORT-ACTION: LoseItem
// Original branch: ie.m lines 4833-4867.
EventActions::Flow EventActions::LoseItem(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    const std::string name = at(action, "Name").asString();
    const int amount       = at(action, "Amount").asInt();
    GameData* gd           = GameData::sharedData();
    auto& items            = gd->itemsData();
    int remaining          = at(asMap(at(items, name)), "Amount").asInt() - amount;
    if (remaining < 1)
        remaining = 0;  // clamped (the lifted `if (iVar39 < 1) {}` lost its assignment)
    auto it = items.find(name);
    if (it != items.end() && it->second.getType() == ax::Value::Type::MAP)
        it->second.asValueMap()["Amount"] = ax::Value(remaining);
    return Flow::Continue;
}

// PORT-ACTION: Quest
// Original branch: ie.m Type check at line 5110 (negated if); branch body lines 5389-5440.
EventActions::Flow EventActions::Quest(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (at(action, "Operation").asString() == "SET")
    {
        GameData* gd    = GameData::sharedData();
        const int which = at(action, "Which").asInt();
        auto qit        = gd->questData().find("Quests");
        if (qit != gd->questData().end() && qit->second.getType() == ax::Value::Type::VECTOR)
        {
            ax::ValueVector& quests = qit->second.asValueVector();
            if (which >= 0 && which < static_cast<int>(quests.size()) &&
                quests[which].getType() == ax::Value::Type::MAP)
            {
                ax::ValueMap& q = quests[which].asValueMap();
                const int from  = at(q, "Status").asInt();
                const int to    = at(action, "Value").asInt();
                q["Status"]     = ax::Value(to);
                game.questProgressNotificationFromToAndQuest(from, to, which);
            }
        }
    }
    return Flow::Continue;
}

// PORT-ACTION: Abort
// Original branch: ie.m lines 5115-5119.
EventActions::Flow EventActions::Abort(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)action;
    event->setActionIndex(0);  // LAB_00088c78 then return
    return Flow::Stop;
}

// PORT-ACTION: QuestSignal
// Original branch: ie.m lines 5123-5131.
EventActions::Flow EventActions::QuestSignal(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    executeQuestSignalChange(game, asList(at(action, "Values")));
    return Flow::Continue;
}

// PORT-ACTION: Notification
// Original branch: ie.m lines 4703-4737.
EventActions::Flow EventActions::Notification(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    std::string header = "NotificationHeader_Normal.png";
    if (action.find("Header") != action.end())
        header = at(action, "Header").asString();
    addNotification(game, asList(at(action, "Lines")), at(action, "Icon").asString(),
                    at(action, "Sound").asString(), at(action, "Duration").asFloat(),
                    at(action, "Background").asString(), header);
    return Flow::Continue;
}

// PORT-ACTION: Badge
// Original branch: ie.m lines 2524-2536.
EventActions::Flow EventActions::Badge(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    // [[playerData objectForKey:@"Badges"] addObject:File]
    auto& pd = GameData::sharedData()->playerData();
    auto it  = pd.find("Badges");
    if (it != pd.end() && it->second.getType() == ax::Value::Type::VECTOR)
        it->second.asValueVector().push_back(at(action, "File"));
    return Flow::Continue;
}

// PORT-ACTION: FinalMedal
// Original branch: ie.m lines 952-1085.
EventActions::Flow EventActions::FinalMedal(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    const Size ws = winSize();
    Sprite* medal = Sprite::create("scene_medalcomplete.png");
    medal->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    medal->setScale(0.01f);
    medal->runAction(Sequence::create(ScaleTo::create(0.3f, 1.0f), DelayTime::create(5.0f),
                                      FadeOut::create(0.5f),
                                      CallFuncN::create([&game](Node* n) { game.killSprite(n); }), nullptr));

    Sunburst* sun = mm::create<Sunburst>([](Sunburst* o) { return o->initWithScaling(2.2f); });
    sun->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    game.addChild(sun, 99);
    game.addChild(medal, 100);
    if (Node* base = static_cast<Node*>(sun->getBase()))
    {
        for (Node* child : base->getChildren())
            child->runAction(Sequence::create(DelayTime::create(5.3f), FadeOut::create(0.5f), nullptr));
    }
    sun->runAction(Sequence::create(DelayTime::create(5.8f),
                                    CallFuncN::create([&game](Node* n) { game.killNode(n); }), nullptr));
    Audio::shared().playEffect("FinalBadgeAchievement.mp3");
    return Flow::Continue;
}

// PORT-ACTION: CheckInventoryCapacity
// Original branch: ie.m Type check at line 4816 (negated if); branch body lines 5533-5533.
// The original branch body is empty: it only falls through to the next action.
EventActions::Flow EventActions::CheckInventoryCapacity(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;
}

// PORT-ACTION: QuestSystem
// Original branch: ie.m Type check at line 4821 (negated if); branch body lines 5532-5532.
// The original branch body is empty: it only falls through to the next action.
EventActions::Flow EventActions::QuestSystem(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    return Flow::Continue;
}

// PORT-ACTION: Variable
// Original branch: ie.m lines 4942-5024.
EventActions::Flow EventActions::Variable(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    auto& vars             = GameData::sharedData()->variables();
    const std::string op   = at(action, "Operation").asString();
    const std::string name = at(action, "Name").asString();
    if (op == "SET")
    {
        vars[name] = at(action, "Value");
    }
    else if (op == "ADD")
    {
        vars[name] = ax::Value(at(vars, name).asInt() + at(action, "Value").asInt());
    }
    else if (op == "SUB")
    {
        vars[name] = ax::Value(at(vars, name).asInt() - at(action, "Value").asInt());
    }
    return Flow::Continue;
}

// PORT-ACTION: Confirmation
// Original branch: ie.m lines 4898-4918.
EventActions::Flow EventActions::Confirmation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)action;
    GameData::sharedData()->setLastConfirmationBoxAnswer(false);
    game._eventAfterConfirmation = event;  // not retained, as in the original
    if (game._actionButton)
        game._actionButton->setVisible(false);
    game._usingConfirmationBox = true;
    ConfirmationBox* box       = mm::create<ConfirmationBox>();
    box->setPosition(Vec2::ZERO);
    game.addChild(box, 0x4e21);
    return Flow::Continue;
}

}  // namespace mm
