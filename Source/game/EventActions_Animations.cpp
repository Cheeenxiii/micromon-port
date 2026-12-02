// Event-script action handlers, group "Animations" .
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/Event.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/OMap.h"
#include "game/Player.h"
#include "game/SpawnAnimation.h"
#include "game/SpriteCharacter.h"

using namespace ax;

namespace mm
{
namespace
{
// ccColor3B 0xffffff passed to -[Game doFlash:] when ultraLowQualityMode replaces the animation.
const Color3B kFlashWhite(255, 255, 255);
// 0x694bff in the lifted code: r = 0xff, g = 0x4b, b = 0x69 (red tint / red flash).
const Color3B kRed(255, 75, 105);

// "[[action objectForKey:key] intValue]"
int intAt(const ax::ValueMap& action, const char* key) { return at(action, key).asInt(); }

// DAT_000827a4 / DAT_000827a8 = 1.0 / 2.0: the iPad multiplier of coordinates and scales.
float padScale(bool usingIPad) { return usingIPad ? 2.0f : 1.0f; }

// [CCSprite spriteWithSpriteFrameName:@"TeleportAnimation1.png"] + its recall animation
// (getRecallAnimationFrames, delay 0.045, then killSprite:), added to the interactive layer at z 10000.
// Returns the sprite (position and scale are set by the caller, in the original's order).
ax::Sprite* spawnRecallSprite(Game& game)
{
    ax::Sprite* sprite = ax::Sprite::createWithSpriteFrameName("TeleportAnimation1.png");
    game.interactiveLayer()->addChild(sprite, 10000);
    ax::Animate* animate =
        ax::Animate::create(ax::Animation::createWithSpriteFrames(GameData::sharedData()->getRecallAnimationFrames(), 0.045f));
    sprite->runAction(ax::Sequence::create(
        animate, ax::CallFuncN::create([&game](ax::Node* n) { game.killSprite(n); }), nullptr));
    return sprite;
}

// FPToFixed(.., rounding 3, ..) then FixedToFP: the position truncated to whole numbers.
ax::Vec2 truncatedPlayerPosition(Game& game)
{
    if (!game.player())
        return Vec2::ZERO;
    const ax::Vec2 p = game.player()->getPosition();
    return ax::Vec2(static_cast<float>(static_cast<int>(p.x)), static_cast<float>(static_cast<int>(p.y)));
}
}  // namespace

// PORT-ACTION: RockExplosion
// Original branch: ie.m lines 2254-2282.
// Shared tails jumped to: LAB_0007ea5c (line 2360).
// Catalogue: 2 uses; keys: X (2), Y (2).
EventActions::Flow EventActions::RockExplosion(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const float k = padScale(game._usingIPad);
    game.rockExplosionAt(ax::Vec2(static_cast<float>(intAt(action, "X")) * k, static_cast<float>(intAt(action, "Y")) * k));
    return Flow::Continue;
}

// PORT-ACTION: GreenParticles
// Original branch: ie.m lines 2315-2340.
// Shared tails jumped to: LAB_0007e98a (line 2320).
// Catalogue: 6 uses; keys: Conditions (2).
EventActions::Flow EventActions::GreenParticles(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    // [self spawnGreenParticlesAt:[player position]] (zero when there is no player)
    game.spawnGreenParticlesAt(game._player ? game._player->getPosition() : Vec2::ZERO);
    return Flow::Continue;
}

// PORT-ACTION: GreenParticlesAt
// Original branch: ie.m lines 2344-2362.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: 1 uses; keys: Conditions (1), X (1), Y (1).
EventActions::Flow EventActions::GreenParticlesAt(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // No iPad multiplier here (unlike RockExplosion).
    game.spawnGreenParticlesAt(ax::Vec2(static_cast<float>(intAt(action, "X")), static_cast<float>(intAt(action, "Y"))));
    return Flow::Continue;
}

// PORT-ACTION: TopGreenParticlesAt
// Original branch: ie.m lines 2366-2383.
// Shared tails jumped to: LAB_0007ea5c (line 2360).
// Catalogue: 1 uses; keys: Conditions (1), X (1), Y (1).
EventActions::Flow EventActions::TopGreenParticlesAt(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game.spawnTopGreenParticlesAt(ax::Vec2(static_cast<float>(intAt(action, "X")), static_cast<float>(intAt(action, "Y"))));
    return Flow::Continue;
}

// PORT-ACTION: DestroyParticle
// Original branch: ie.m Type check at line 1624 (negated if); branch body lines 6522-6552.
// Catalogue: 5 uses; keys: Tag (5).
EventActions::Flow EventActions::DestroyParticle(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const int tag = intAt(action, "Tag");
    // The original removes every child with this tag from the TMX map (bounded at 50 iterations through
    // a counter shared with the second loop), then from the interactive layer.
    // Port: the "particles" array (Game::_particles, a ValueVector) cannot hold nodes, so the
    // [particles removeObject:] calls are left out; the nodes are removed from their parent as in the original.
    int counter = 0;  // iVar39 (its initial value was lost by the decompiler; 0 assumed)
    int bound   = 0;  // iVar19
    for (;;)
    {
        ax::Node* child = (game._map && game._map->map()) ? game._map->map()->getChildByTag(tag) : nullptr;
        bound           = counter;
        if (!child)
            break;
        child->removeFromParentAndCleanup(true);
        bound          = counter + 1;
        const bool more = counter < 0x31;
        counter         = bound;
        if (!more)
            break;
    }
    bound -= 1;
    do
    {
        ax::Node* child = game._interactiveLayer ? game._interactiveLayer->getChildByTag(tag) : nullptr;
        if (!child)
            break;
        child->removeFromParentAndCleanup(true);
        bound += 1;
    } while (bound < 0x31);
    return Flow::Continue;
}

// PORT-ACTION: ParticleVisibility
// Original branch: ie.m lines 1099-1121.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 1 uses; keys: Conditions (1), Tag (1), Value (1).
EventActions::Flow EventActions::ParticleVisibility(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const int tag      = intAt(action, "Tag");
    const bool visible = boolValue(at(action, "Value"));
    ax::Node* node     = game._interactiveLayer ? game._interactiveLayer->getChildByTag(tag) : nullptr;
    if (node)
        node->setVisible(visible);
    return Flow::Continue;
}

// PORT-ACTION: BadgeExplosion
// Original branch: ie.m lines 1785-1867.
// Catalogue: 4 uses; keys: Target (4).
EventActions::Flow EventActions::BadgeExplosion(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // Not lowercased here (unlike WhiteBallExplosion): exact compare with the event's "_actions".
    const std::string target = at(action, "Target").asString();
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (at(e->eventData(), "_actions").asString() != target)
            continue;
        // The sequence arguments are (scale 2s -> 2.5, badgeExplosionSound, scale 0.3s -> 40, nil).
        e->sprite()->runAction(ax::Sequence::create(
            ax::ScaleTo::create(2.0f, 2.5f), ax::CallFunc::create([&game] { game.badgeExplosionSound(); }),
            ax::ScaleTo::create(0.3f, 40.0f), nullptr));
        e->sprite()->runAction(ax::Sequence::create(ax::FadeIn::create(1.3f), ax::DelayTime::create(0.8f),
                                                    ax::FadeOut::create(0.2f), nullptr));
        const ax::Vec2 p = e->getPosition();
        game._badgeExplosionPosition =
            ax::Vec2(static_cast<float>(static_cast<int>(p.x)), static_cast<float>(static_cast<int>(p.y)));
        return Flow::Continue;  // first match only
    }
    return Flow::Continue;
}

// PORT-ACTION: WhiteBallExplosion
// Original branch: ie.m lines 3222-3292.
// Catalogue: 1 uses; keys: Target (1).
EventActions::Flow EventActions::WhiteBallExplosion(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = lowercase(at(action, "Target").asString());
    const ax::Vector<Event*> events(game._eventNodes);
    for (Event* e : events)
    {
        if (lowerActionsName(e) != target)
            continue;
        e->sprite()->runAction(ax::Sequence::create(ax::ScaleTo::create(0.8f, 100.0f), ax::DelayTime::create(0.1f),
                                                    ax::FadeOut::create(0.9f), nullptr));
        if (ax::Node* parent = e->getParent())
        {
            parent->reorderChild(e, 1000);
            if (ax::Node* grand = parent->getParent())
                grand->reorderChild(parent, 1000);
        }
        Audio::shared().playEffect("Explosion1.wav");
    }
    return Flow::Continue;
}

// PORT-ACTION: HitAnimation
// Original branch: ie.m lines 3528-3716.
// Shared tails jumped to: LAB_0007be76 (line 1973), LAB_00082af2 (line 3579).
// Catalogue: 37 uses; keys: Scale (37), X (37), Y (37), FlipX (35), FlipY (35), Top (35).
EventActions::Flow EventActions::HitAnimation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        const float k  = padScale(game._usingIPad);
        const float ix = static_cast<float>(intAt(action, "X") * (game._usingIPad ? 2 : 1));
        const float iy = static_cast<float>(intAt(action, "Y") * (game._usingIPad ? 2 : 1));
        const float sc = at(action, "Scale").asFloat() * k;

        ax::Sprite* sprite = ax::Sprite::createWithSpriteFrameName("HitEffect1.png");
        const bool top     = action.find("Top") != action.end() && boolValue(at(action, "Top"));
        if (!top)
        {
            // LAB_00082af2
            game._interactiveLayer->addChild(sprite, 100000);
            sprite->setPosition(ax::Vec2(ix, iy));
        }
        else
        {
            // Added to the Game node itself, offset by the map and interactive layer positions.
            game.addChild(sprite, 100000);
            const ax::Vec2 mp = game._map ? game._map->getPosition() : Vec2::ZERO;
            const ax::Vec2 lp = game._interactiveLayer ? game._interactiveLayer->getPosition() : Vec2::ZERO;
            sprite->setPosition(ax::Vec2(ix + (mp.x + lp.x), iy + (mp.y + lp.y)));
        }
        if (action.find("FlipX") != action.end() && boolValue(at(action, "FlipX")))
            sprite->setFlippedX(true);
        if (action.find("FlipY") != action.end() && boolValue(at(action, "FlipY")))
            sprite->setFlippedY(true);
        sprite->runAction(ax::Sequence::create(
            ax::Animate::create(ax::Animation::createWithSpriteFrames(GameData::sharedData()->getHitAnimationFrames(), 0.04f)),
            ax::CallFuncN::create([&game](ax::Node* n) { game.killSprite(n); }), nullptr));
        sprite->setScale(sc);
    }
    else
    {
        game.doFlash(kFlashWhite);
    }
    if (GameData::sharedData()->canVibrate())
        Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
    Audio::shared().playEffect("Damage.wav");
    return Flow::Continue;
}

// PORT-ACTION: SpawnAnimation
// Original branch: ie.m Type check at line 3312 (negated if); branch body lines 6107-6167.
// Shared tails jumped to: LAB_0007bf2e (line 1543), LAB_00087666 (line 6561).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::SpawnAnimation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (GameData::sharedData()->ultraLowQualityMode())
    {
        game.doFlash(kFlashWhite);
        return Flow::Continue;
    }
    const int pad = game._usingIPad ? 2 : 1;
    const ax::Vec2 pos(static_cast<float>(pad * intAt(action, "X")), static_cast<float>(pad * intAt(action, "Y")));
    mm::SpawnAnimation* anim = mm::create<mm::SpawnAnimation>();
    anim->setPosition(pos);
    anim->setScale(0.4f);
    game._interactiveLayer->addChild(anim, 10000);
    anim->runAction(ax::Sequence::create(ax::DelayTime::create(4.0f),
                                         ax::CallFuncN::create([&game](ax::Node* n) { game.killSprite(n); }), nullptr));
    return Flow::Continue;
}

// PORT-ACTION: SpawnAnimationEvil
// Original branch: ie.m Type check at line 3317 (negated if); branch body lines 6066-6106.
// Shared tails jumped to: LAB_00081298 (line 6114).
// Catalogue: 1 uses; keys: X (1), Y (1).
EventActions::Flow EventActions::SpawnAnimationEvil(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (GameData::sharedData()->ultraLowQualityMode())
    {
        game.doFlash(kFlashWhite);
        return Flow::Continue;
    }
    const int pad = game._usingIPad ? 2 : 1;
    const ax::Vec2 pos(static_cast<float>(pad * intAt(action, "X")), static_cast<float>(pad * intAt(action, "Y")));
    mm::SpawnAnimation* anim = mm::create<mm::SpawnAnimation>();
    anim->setPosition(pos);
    anim->setScale(1.0f);
    // [[anim getBody] setColor:red]; getBody is declared as returning ax::Object* in SpawnAnimation.h.
    if (auto* body = dynamic_cast<ax::Sprite*>(anim->getBody()))
        body->setColor(kRed);
    game._interactiveLayer->addChild(anim, 10000);
    anim->runAction(ax::Sequence::create(ax::DelayTime::create(4.0f),
                                         ax::CallFuncN::create([&game](ax::Node* n) { game.killSprite(n); }), nullptr));
    return Flow::Continue;
}

// PORT-ACTION: RecallAnimation
// Original branch: ie.m Type check at line 3322 (negated if); branch body lines 5987-6065.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 45 uses; keys: Scale (45), X (45), Y (45), Conditions (4).
EventActions::Flow EventActions::RecallAnimation(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        const int ix   = intAt(action, "X") * (game._usingIPad ? 2 : 1);
        const int iy   = intAt(action, "Y") * (game._usingIPad ? 2 : 1);
        const float sc = at(action, "Scale").asFloat();
        ax::Sprite* sprite = spawnRecallSprite(game);
        sprite->setScale(sc * padScale(game._usingIPad));
        sprite->setPosition(ax::Vec2(static_cast<float>(ix), static_cast<float>(iy)));
    }
    else
    {
        game.doFlash(kFlashWhite);
    }
    // LAB_00082db6
    Audio::shared().playEffect("SpawningSound.wav");
    return Flow::Continue;
}

// PORT-ACTION: RecallAnimationPlayer
// Original branch: ie.m Type check at line 3327 (negated if); branch body lines 5905-5986.
// Shared tails jumped to: LAB_00081d98 (line 5914), LAB_000825ee (line 5888).
// Catalogue: 5 uses; keys: Conditions (5), Scale (5).
EventActions::Flow EventActions::RecallAnimationPlayer(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    float fadeDelay;
    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        const ax::Vec2 pos = truncatedPlayerPosition(game);
        const float sc     = at(action, "Scale").asFloat();
        ax::Sprite* sprite = spawnRecallSprite(game);
        sprite->setScale(sc * padScale(game._usingIPad));
        sprite->setPosition(pos);
        fadeDelay = 0.3f;
    }
    else
    {
        game.doFlash(kFlashWhite);
        fadeDelay = 0.2f;
    }
    // The player's own sprite vanishes (LAB_000825ee / LAB_00081a7e tail).
    if (game._player && game._player->sprite() && game._player->sprite()->sprite())
        game._player->sprite()->sprite()->runAction(
            ax::Sequence::create(ax::DelayTime::create(fadeDelay), ax::FadeOut::create(0.01f), nullptr));
    return Flow::Continue;
}

// PORT-ACTION: RecallAnimationPlayerRed
// Original branch: ie.m Type check at line 3332 (negated if); branch body lines 5823-5904.
// Shared tails jumped to: LAB_00081a7e (line 5969), LAB_000823b4 (line 5834).
// Catalogue: 4 uses; keys: Conditions (4), Scale (4).
EventActions::Flow EventActions::RecallAnimationPlayerRed(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    float fadeDelay;
    if (GameData::sharedData()->ultraLowQualityMode())
    {
        game.doFlash(kRed);  // doFlash:0x694bff (shown by the decompiler as the string ":]")
        fadeDelay = 0.2f;
    }
    else
    {
        const ax::Vec2 pos = truncatedPlayerPosition(game);
        const float sc     = at(action, "Scale").asFloat();
        ax::Sprite* sprite = spawnRecallSprite(game);
        sprite->setScale(sc * padScale(game._usingIPad));
        sprite->setColor(kRed);
        sprite->setPosition(pos);
        fadeDelay = 0.3f;
    }
    if (game._player && game._player->sprite() && game._player->sprite()->sprite())
        game._player->sprite()->sprite()->runAction(
            ax::Sequence::create(ax::DelayTime::create(fadeDelay), ax::FadeOut::create(0.01f), nullptr));
    return Flow::Continue;
}

// PORT-ACTION: RecallAnimationEvent
// Original branch: ie.m lines 3337-3524.
// Shared tails jumped to: LAB_00082330 (line 3439), LAB_00082db6 (line 6059).
// Catalogue: 8 uses; keys: Appear (8), Scale (8), Target (8).
EventActions::Flow EventActions::RecallAnimationEvent(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const std::string target = lowercase(at(action, "Target").asString());
    const bool appear        = boolValue(at(action, "Appear"));
    ax::Vec2 pos             = Vec2::ZERO;  // stays zero when no event matches

    // [[CCSequence actions:[CCDelayTime 0.3], [appear ? CCFadeIn : CCFadeOut 0.01], nil]
    auto fadeSequence = [appear]() -> ax::FiniteTimeAction* {
        ax::FiniteTimeAction* fade = appear ? static_cast<ax::FiniteTimeAction*>(ax::FadeIn::create(0.01f))
                                            : static_cast<ax::FiniteTimeAction*>(ax::FadeOut::create(0.01f));
        return ax::Sequence::create(ax::DelayTime::create(0.3f), fade, nullptr);
    };

    if (target != "player")
    {
        const ax::Vector<Event*> events(game._eventNodes);
        for (Event* e : events)
        {
            if (lowerActionsName(e) != target)
                continue;
            pos = e->getPosition();  // the last matching event wins
            if (e->npc() && e->npc()->sprite())
                e->npc()->sprite()->runAction(fadeSequence());
        }
    }
    else
    {
        if (game._player)
            pos = game._player->getPosition();
        if (game._player && game._player->sprite() && game._player->sprite()->sprite())
            game._player->sprite()->sprite()->runAction(fadeSequence());
    }

    if (!GameData::sharedData()->ultraLowQualityMode())
    {
        const float sc     = at(action, "Scale").asFloat();
        ax::Sprite* sprite = spawnRecallSprite(game);
        sprite->setScale(sc * padScale(game._usingIPad));
        sprite->setPosition(pos);
    }
    else
    {
        game.doFlash(kFlashWhite);
    }
    // LAB_00082db6
    Audio::shared().playEffect("SpawningSound.wav");
    return Flow::Continue;
}

// PORT-ACTION: Emotion
// Original branch: ie.m lines 5135-5203.
// Shared tails jumped to: LAB_0007bf2e (line 1543), LAB_00086fa6 (line 2518).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Emotion(Game& game, Event* event, const ax::ValueMap& action)
{
    const std::string target = lowercase(at(action, "Target").asString());
    const std::string value  = at(action, "Value").asString();
    if (target == "self")
    {
        if (event)
            event->displayEmotion(value);
    }
    else if (target == "player")
    {
        if (game._player)
            game._player->displayEmotion(value);
    }
    else
    {
        const ax::Vector<Event*> events(game._eventNodes);
        for (Event* e : events)
        {
            if (lowerActionsName(e) == target)
            {
                e->displayEmotion(value);
                break;  // first match only
            }
        }
    }
    return Flow::Continue;
}

// PORT-ACTION: Bubble
// Original branch: ie.m lines 3998-4005.
// Shared tails jumped to: LAB_00086fa6 (line 2518).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::Bubble(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    game.displayBubbleOfType(at(action, "Value").asString());
    return Flow::Continue;
}

}  // namespace mm
