// Event-script action handlers, group "Effects".
// Each handler is one branch of -[Game interpretEvent:] (work/re/ie.m). See EventActions.h
// for the control-flow legend (continue / return labels, shared tails) and conventions.

#include "game/EventActions.h"

#include "core/Audio.h"
#include "game/ChaosLayer.h"
#include "game/Event.h"
#include "game/FallingRocks.h"
#include "game/Game.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT-ACTION: EnterBlack
// Original branch: ie.m lines 882-923.
// Catalogue: 112 uses; keys: Conditions (13), Duration (5).
EventActions::Flow EventActions::EnterBlack(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    // Remove the previous overlay, if any.
    if (game._blackOverlay)
    {
        game._blackOverlay->removeFromParentAndCleanup(true);
        game._blackOverlay = nullptr;
    }
    float duration = 0.25f;  // 0x3e800000
    if (!at(action, "Duration").isNull())
        duration = at(action, "Duration").asFloat();
    Sprite* overlay = fullScreenSprite("BlackScreen.png");
    game._blackOverlay = overlay;  // kept alive by addChild below
    overlay->setAnchorPoint(Vec2(0.0f, 0.0f));
    overlay->setPosition(Vec2(0.0f, 0.0f));
    overlay->setOpacity(0);
    overlay->runAction(FadeTo::create(duration, 255));
    game.addChild(overlay, 99999);
    return Flow::Continue;
}

// PORT-ACTION: EnterWhite
// Original branch: ie.m lines 927-948.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::EnterWhite(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    Sprite* white = Sprite::create("WhitePixel.png");
    white->setAnchorPoint(Vec2(0.0f, 0.0f));
    white->setPosition(Vec2(0.0f, 0.0f));
    white->setOpacity(0);
    white->setScale(2000.0f);
    white->runAction(FadeTo::create(10.0f, 255));
    game.addChild(white, 0x1869f);  // [self addChild:z:99999]
    return Flow::Continue;
}

// PORT-ACTION: ExitBlack
// Original branch: ie.m lines 2428-2458.
// Catalogue: 105 uses; keys: Conditions (10), Duration (7).
EventActions::Flow EventActions::ExitBlack(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    if (game._blackOverlay)
    {
        float duration = 0.25f;  // 0x3e800000
        if (!at(action, "Duration").isNull())
            duration = at(action, "Duration").asFloat();
        Sprite* overlay = game._blackOverlay;
        overlay->runAction(Sequence::create(FadeTo::create(duration, 0),
                                            CallFuncN::create([&game](Node* n) { game.killSprite(n); }), nullptr));
        game._blackOverlay = nullptr;
    }
    return Flow::Continue;
}

// PORT-ACTION: Flash
// Original branch: ie.m lines 3006-3081.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: 102 uses; keys: End (102), Start (102), Tint (102), Conditions (1).
EventActions::Flow EventActions::Flash(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    Sprite* flash = Sprite::create("WhitePixel.png");
    flash->setAnchorPoint(Vec2(0.0f, 0.0f));
    flash->setPosition(Vec2(0.0f, 0.0f));
    flash->setScaleX(1136.0f);
    flash->setScaleY(640.0f);
    flash->setOpacity(0);
    game.addChild(flash, 999999999);
    flash->runAction(Sequence::create(FadeTo::create(at(action, "Start").asFloat(), 255),
                                      FadeTo::create(at(action, "End").asFloat(), 0),
                                      CallFuncN::create([&game](Node* n) { game.killSprite(n); }), nullptr));
    // "Tint" is "r,g,b" (the original's components separator candidate list is truncated).
    const auto rgb = split(at(action, "Tint").asString(), ",");
    const int r = rgb.size() > 0 ? Value(rgb[0]).asInt() : 0;
    const int g = rgb.size() > 1 ? Value(rgb[1]).asInt() : 0;
    const int b = rgb.size() > 2 ? Value(rgb[2]).asInt() : 0;
    flash->setColor(Color3B((uint8_t)r, (uint8_t)g, (uint8_t)b));
    if (r == 0xff && g == 0xff && b == 0xff)
        Audio::shared().playEffect("FlashReverb.wav");
    return Flow::Continue;
}

// PORT-ACTION: ShakeScreen
// Original branch: ie.m lines 2540-2554.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: 34 uses; keys: Duration (34), Intensity (34).
EventActions::Flow EventActions::ShakeScreen(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    const float duration  = at(action, "Duration").asFloat();
    const float intensity = at(action, "Intensity").asFloat();
    game.shakeScreenWithDurationAndIntensity(duration, intensity);
    return Flow::Continue;
}

// PORT-ACTION: StartInfiniteShake
// Original branch: ie.m lines 1645-1663.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: 3 uses; keys: none.
EventActions::Flow EventActions::StartInfiniteShake(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.startInfiniteShake();
    FallingRocks* rocks = mm::create<FallingRocks>();
    game._fallingRocks = rocks;  // the original alloc/init'ed it (+1 retain); the parent keeps it alive here
    rocks->setPosition(Vec2::ZERO);
    game.addChild(rocks, 100);
    return Flow::Continue;
}

// PORT-ACTION: StopInfiniteShake
// Original branch: ie.m lines 1667-1673.
// Shared tails jumped to: LAB_00087666 (line 6561).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::StopInfiniteShake(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.stopInfiniteShake();
    return Flow::Continue;
}

// PORT-ACTION: Vibrate
// Original branch: ie.m lines 1629-1641.
// Catalogue: 20 uses; keys: none.
EventActions::Flow EventActions::Vibrate(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
    if (GameData::sharedData()->canVibrate())
        Device::vibrate(0.4f);
    return Flow::Continue;
}

// PORT-ACTION: StopEmergencyRedLight
// Original branch: ie.m lines 3085-3089.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::StopEmergencyRedLight(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.stopEmergencyRedLight();
    return Flow::Continue;
}

// PORT-ACTION: Chaos
// Original branch: ie.m lines 1610-1620.
// Shared tails jumped to: LAB_0007b8c0 (line 2336).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::Chaos(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    ChaosLayer* chaos = mm::create<ChaosLayer>();
    chaos->setPosition(Vec2::ZERO);
    game.addChild(chaos, 1000000);
    return Flow::Continue;
}

// PORT-ACTION: ReduceSandstorm
// Original branch: ie.m lines 1602-1606.
// Shared tails jumped to: LAB_00086ff0 (line 1670).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::ReduceSandstorm(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)event;
    (void)action;
    game.reduceSandstorm();
    return Flow::Continue;
}

// PORT-ACTION: PlayBGM
// Original branch: ie.m lines 2844-2872.
// Catalogue: 12 uses; keys: File (12), Conditions (1).
EventActions::Flow EventActions::PlayBGM(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    const std::string file = at(action, "File").asString();
    if (GameData::sharedData()->tempBGMBeingPlayed() != file)
    {
        Audio::shared().playBackgroundMusic(file, true);
        Audio::shared().resumeBackgroundMusic();
        GameData::sharedData()->setTempBGMBeingPlayed(file);
    }
    return Flow::Continue;
}

// PORT-ACTION: StopMusic
// Original branch: ie.m lines 2558-2570.
// Shared tails jumped to: LAB_0007bf2e (line 1543).
// Catalogue: 1 uses; keys: none.
EventActions::Flow EventActions::StopMusic(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    (void)action;
    Audio::shared().stopBackgroundMusic();
    GameData::sharedData()->setTempBGMBeingPlayed("");
    return Flow::Continue;
}

// PORT-ACTION: SE
// Original branch: ie.m lines 4884-4894.
// Shared tails jumped to: LAB_0007be76 (line 1973).
// Catalogue: not used by EventActionsData_SYSTEM.plist.
EventActions::Flow EventActions::SE(Game& game, Event* event, const ax::ValueMap& action)
{
    (void)game;
    (void)event;
    Audio::shared().playEffect(at(action, "File").asString());
    return Flow::Continue;
}

}  // namespace mm
