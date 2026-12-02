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
    TODO_PORT(); return {};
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
// PORT-AUTO: tools/codegen/transpile.py (review)
void AnimationEngine::finish()
{
  this->unschedule("finish");
  this->cleanCache();
  this->removeFromParentAndCleanup(1);
  return;
}

// PORT: -[AnimationEngine frameByFrameAnimationWithName:andFrames:andDelay:at:]  @ 0x0015f650
std::string AnimationEngine::frameByFrameAnimationWithNameAndFramesAndDelayAt(const std::string& name0, int frames1, float delay2, const ax::Vec2& at3)
{
    TODO_PORT(); return {};
}

// PORT: -[AnimationEngine animateActionWithName:andFrames:andDelay:]  @ 0x0015f864
std::string AnimationEngine::animateActionWithNameAndFramesAndDelay(const std::string& name0, int frames1, float delay2)
{
    TODO_PORT(); return {};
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

// PORT: -[AnimationEngine animation_scratch]  @ 0x0015fc70
void AnimationEngine::animation_scratch()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_bite]  @ 0x0015ff98
void AnimationEngine::animation_bite()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_splash]  @ 0x001602e0
void AnimationEngine::animation_splash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_flame]  @ 0x001605d8
void AnimationEngine::animation_flame()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_waterdrill]  @ 0x00160b08
void AnimationEngine::animation_waterdrill()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_firecolumn]  @ 0x001610c8
void AnimationEngine::animation_firecolumn()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_retribution]  @ 0x0016145c
void AnimationEngine::animation_retribution()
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
void AnimationEngine::helper_lullaby(ax::Object* lullaby0)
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

// PORT: -[AnimationEngine animation_safebet]  @ 0x00162ac0
void AnimationEngine::animation_safebet()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_intimidate]  @ 0x00162f38
void AnimationEngine::animation_intimidate()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_intimidate:]  @ 0x00163190
void AnimationEngine::helper_intimidate(ax::Object* intimidate0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_turtle]  @ 0x00163328
void AnimationEngine::animation_turtle()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_heal]  @ 0x001635c8
void AnimationEngine::animation_heal()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_powerray]  @ 0x00163908
void AnimationEngine::animation_powerray()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_fighterflight]  @ 0x00163d70
void AnimationEngine::animation_fighterflight()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_tsunami]  @ 0x00163fb4
void AnimationEngine::animation_tsunami()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_smokescreen]  @ 0x00164218
void AnimationEngine::animation_smokescreen()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_poisongas]  @ 0x00164570
void AnimationEngine::animation_poisongas()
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
void AnimationEngine::helper_iceicle(ax::Object* iceicle0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_fissure]  @ 0x00165760
void AnimationEngine::animation_fissure()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_rockwall]  @ 0x00165b38
void AnimationEngine::animation_rockwall()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_tornado]  @ 0x00165e80
void AnimationEngine::animation_tornado()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_windtunnel]  @ 0x0016621c
void AnimationEngine::animation_windtunnel()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_snakeeyes]  @ 0x001664e8
void AnimationEngine::animation_snakeeyes()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_snakeeyes:]  @ 0x00166728
void AnimationEngine::helper_snakeeyes(ax::Object* snakeeyes0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_piercingdrill]  @ 0x001668c0
void AnimationEngine::animation_piercingdrill()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_heavyfeet]  @ 0x00166e78
void AnimationEngine::animation_heavyfeet()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_slash]  @ 0x00167100
void AnimationEngine::animation_slash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_volcano]  @ 0x001673a8
void AnimationEngine::animation_volcano()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_meteor]  @ 0x00167840
void AnimationEngine::animation_meteor()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_battleroar]  @ 0x00167d00
void AnimationEngine::animation_battleroar()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine helper_battleroar:]  @ 0x00167f3c
void AnimationEngine::helper_battleroar(ax::Object* battleroar0)
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_sacrifice]  @ 0x001680d0
void AnimationEngine::animation_sacrifice()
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

// PORT: -[AnimationEngine animation_megaslash]  @ 0x00168c80
void AnimationEngine::animation_megaslash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_poisonsting]  @ 0x001690a0
void AnimationEngine::animation_poisonsting()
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

// PORT: -[AnimationEngine animation_stimpack]  @ 0x0016a188
void AnimationEngine::animation_stimpack()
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

// PORT: -[AnimationEngine animation_taunt]  @ 0x0016ae88
void AnimationEngine::animation_taunt()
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

// PORT: -[AnimationEngine animation_screech]  @ 0x0016b99c
void AnimationEngine::animation_screech()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_rocksmash]  @ 0x0016bd48
void AnimationEngine::animation_rocksmash()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_meditate]  @ 0x0016c160
void AnimationEngine::animation_meditate()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_sworddance]  @ 0x0016c560
void AnimationEngine::animation_sworddance()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_laser]  @ 0x0016c8e0
void AnimationEngine::animation_laser()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_waterslash]  @ 0x0016cbc8
void AnimationEngine::animation_waterslash()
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

// PORT: -[AnimationEngine animation_windcutter]  @ 0x0016da38
void AnimationEngine::animation_windcutter()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_headbutt]  @ 0x0016de98
void AnimationEngine::animation_headbutt()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_punch]  @ 0x0016e128
void AnimationEngine::animation_punch()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_tackle]  @ 0x0016e5d0
void AnimationEngine::animation_tackle()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_slam]  @ 0x0016e8c4
void AnimationEngine::animation_slam()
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

// PORT: -[AnimationEngine animation_sharpshooter]  @ 0x0016faa0
void AnimationEngine::animation_sharpshooter()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_pummel]  @ 0x0016ff80
void AnimationEngine::animation_pummel()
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

// PORT: -[AnimationEngine animation_statusfreeze]  @ 0x00171560
void AnimationEngine::animation_statusfreeze()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_statusconfused]  @ 0x001717e8
void AnimationEngine::animation_statusconfused()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine animation_statusparalyze]  @ 0x00171aa8
void AnimationEngine::animation_statusparalyze()
{
    TODO_PORT();
}

// PORT: -[AnimationEngine cleanCache]  @ 0x00171e78
void AnimationEngine::cleanCache()
{
    TODO_PORT();
}

}  // namespace mm
