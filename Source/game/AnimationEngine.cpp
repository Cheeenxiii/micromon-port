#include "game/AnimationEngine.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[AnimationEngine initWithType:andTarget:]  @ 0x0015ed50
bool AnimationEngine::initWithTypeAndTarget(int type0, int target1)
{
    TODO_PORT();
    return {};
}

// PORT: -[AnimationEngine start]  @ 0x0015ee78
void AnimationEngine::start()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine updateSounds]  @ 0x0015f3b0
void AnimationEngine::updateSounds()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine finish]
// PORT-AUTO
void AnimationEngine::finish()
{
    this->unschedule("finish");
    this->cleanCache();
    this->removeFromParentAndCleanup(1);
    return;
}

// PORT: -[AnimationEngine frameByFrameAnimationWithName:andFrames:andDelay:at:]  @ 0x0015f650
ax::Sprite* AnimationEngine::frameByFrameAnimationWithNameAndFramesAndDelayAt(const std::string& name0,
                                                                              int frames1,
                                                                              float delay2,
                                                                              const ax::Vec2& at3)
{
    TODO_PORT();
    return {};
}

// PORT: -[AnimationEngine animateActionWithName:andFrames:andDelay:]  @ 0x0015f864
ax::Animate* AnimationEngine::animateActionWithNameAndFramesAndDelay(const std::string& name0,
                                                                     int frames1,
                                                                     float delay2)
{
    TODO_PORT();
    return {};
}

// PORT: -[AnimationEngine scheduleSoundWithFile:withDelay:]  @ 0x0015f9f8
void AnimationEngine::scheduleSoundWithFileWithDelay(const std::string& file0, float delay1)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine generalHitAt:flipX:flipY:andScale:]  @ 0x0015faec
void AnimationEngine::generalHitAtFlipXFlipYAndScale(const ax::Vec2& at0, bool x1, bool y2, float scale3)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_bite]  @ 0x0015ff98
void AnimationEngine::animation_bite()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_flame]  @ 0x001605d8
void AnimationEngine::animation_flame()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_firecolumn]  @ 0x001610c8
void AnimationEngine::animation_firecolumn()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_greed]  @ 0x00161758
void AnimationEngine::animation_greed()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_lullaby]  @ 0x00161b78
void AnimationEngine::animation_lullaby()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_lullaby:]  @ 0x00161f48
void AnimationEngine::helper_lullaby(ax::Node* lullaby0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_leech]  @ 0x00162068
void AnimationEngine::animation_leech()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_berserker]  @ 0x00162498
void AnimationEngine::animation_berserker()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_intimidate]  @ 0x00162f38
void AnimationEngine::animation_intimidate()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_intimidate:]  @ 0x00163190
void AnimationEngine::helper_intimidate(ax::Node* intimidate0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_heal]  @ 0x001635c8
void AnimationEngine::animation_heal()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_fighterflight]  @ 0x00163d70
void AnimationEngine::animation_fighterflight()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_avalanche]  @ 0x00164bb0
void AnimationEngine::animation_avalanche()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_iceicle]  @ 0x00165250
void AnimationEngine::animation_iceicle()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_iceicle:]  @ 0x00165658
void AnimationEngine::helper_iceicle(ax::Sprite* iceicle0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_fissure]  @ 0x00165760
void AnimationEngine::animation_fissure()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_snakeeyes:]  @ 0x00166728
void AnimationEngine::helper_snakeeyes(ax::Node* snakeeyes0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_heavyfeet]  @ 0x00166e78
void AnimationEngine::animation_heavyfeet()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_battleroar]  @ 0x00167d00
void AnimationEngine::animation_battleroar()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_battleroar:]  @ 0x00167f3c
void AnimationEngine::helper_battleroar(ax::Node* battleroar0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_instantkill]  @ 0x00168580
void AnimationEngine::animation_instantkill()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_bullseye]  @ 0x00168a88
void AnimationEngine::animation_bullseye()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_focusattack]  @ 0x00169750
void AnimationEngine::animation_focusattack()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_excessiveforce]  @ 0x00169b28
void AnimationEngine::animation_excessiveforce()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_lifeguard]  @ 0x0016a5d0
void AnimationEngine::animation_lifeguard()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_acceleration]  @ 0x0016a848
void AnimationEngine::animation_acceleration()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_distract]  @ 0x0016ab18
void AnimationEngine::animation_distract()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_heavysleep]  @ 0x0016b1d8
void AnimationEngine::animation_heavysleep()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_knockout]  @ 0x0016b568
void AnimationEngine::animation_knockout()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_laser]  @ 0x0016c8e0
void AnimationEngine::animation_laser()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_clamp]  @ 0x0016ce50
void AnimationEngine::animation_clamp()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_dirt]  @ 0x0016d138
void AnimationEngine::animation_dirt()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_blizzard]  @ 0x0016d410
void AnimationEngine::animation_blizzard()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_airpellet]  @ 0x0016d6e8
void AnimationEngine::animation_airpellet()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_headbutt]  @ 0x0016de98
void AnimationEngine::animation_headbutt()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_doublescratch]  @ 0x0016eb40
void AnimationEngine::animation_doublescratch()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_headsmash]  @ 0x0016ee8c
void AnimationEngine::animation_headsmash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_drunkfist]  @ 0x0016f130
void AnimationEngine::animation_drunkfist()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_dumbattack]  @ 0x0016f5b8
void AnimationEngine::animation_dumbattack()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_blindinglight]  @ 0x0016f998
void AnimationEngine::animation_blindinglight()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_incinerate]  @ 0x00170568
void AnimationEngine::animation_incinerate()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_firerage]  @ 0x00170a48
void AnimationEngine::animation_firerage()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_doublesmash]  @ 0x00170ef0
void AnimationEngine::animation_doublesmash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine cleanCache]  @ 0x00171e78
void AnimationEngine::cleanCache()
{
    TODO_PORT();
}

}  // namespace mm
