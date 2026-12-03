#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AnimationEngine : public ax::Layer
{
public:
    AnimationEngine()           = default;
    ~AnimationEngine() override = default;

    bool initWithTypeAndTarget(int type0, int target1);  // -[AnimationEngine initWithType:andTarget:]
    void start();                                        // -[AnimationEngine start]
    void updateSounds();                                 // -[AnimationEngine updateSounds]
    void finish();                                       // -[AnimationEngine finish]
    ax::Sprite* frameByFrameAnimationWithNameAndFramesAndDelayAt(
        const std::string& name0,
        int frames1,
        float delay2,
        const ax::Vec2& at3);  // -[AnimationEngine frameByFrameAnimationWithName:andFrames:andDelay:at:]
    ax::Animate* animateActionWithNameAndFramesAndDelay(
        const std::string& name0,
        int frames1,
        float delay2);  // -[AnimationEngine animateActionWithName:andFrames:andDelay:]
    void scheduleSoundWithFileWithDelay(const std::string& file0,
                                        float delay1);  // -[AnimationEngine scheduleSoundWithFile:withDelay:]
    void generalHitAtFlipXFlipYAndScale(const ax::Vec2& at0,
                                        bool x1,
                                        bool y2,
                                        float scale3);  // -[AnimationEngine generalHitAt:flipX:flipY:andScale:]
    void animation_scratch();                           // -[AnimationEngine animation_scratch]
    void animation_bite();                              // -[AnimationEngine animation_bite]
    void animation_splash();                            // -[AnimationEngine animation_splash]
    void animation_flame();                             // -[AnimationEngine animation_flame]
    void animation_waterdrill();                        // -[AnimationEngine animation_waterdrill]
    void animation_firecolumn();                        // -[AnimationEngine animation_firecolumn]
    void animation_retribution();                       // -[AnimationEngine animation_retribution]
    void animation_greed();                             // -[AnimationEngine animation_greed]
    void animation_lullaby();                           // -[AnimationEngine animation_lullaby]
    void helper_lullaby(ax::Node* lullaby0);            // -[AnimationEngine helper_lullaby:]
    void animation_leech();                             // -[AnimationEngine animation_leech]
    void animation_berserker();                         // -[AnimationEngine animation_berserker]
    void animation_safebet();                           // -[AnimationEngine animation_safebet]
    void animation_intimidate();                        // -[AnimationEngine animation_intimidate]
    void helper_intimidate(ax::Node* intimidate0);      // -[AnimationEngine helper_intimidate:]
    void animation_turtle();                            // -[AnimationEngine animation_turtle]
    void animation_heal();                              // -[AnimationEngine animation_heal]
    void animation_powerray();                          // -[AnimationEngine animation_powerray]
    void animation_fighterflight();                     // -[AnimationEngine animation_fighterflight]
    void animation_tsunami();                           // -[AnimationEngine animation_tsunami]
    void animation_smokescreen();                       // -[AnimationEngine animation_smokescreen]
    void animation_poisongas();                         // -[AnimationEngine animation_poisongas]
    void animation_avalanche();                         // -[AnimationEngine animation_avalanche]
    void animation_iceicle();                           // -[AnimationEngine animation_iceicle]
    void helper_iceicle(ax::Sprite* iceicle0);          // -[AnimationEngine helper_iceicle:]
    void animation_fissure();                           // -[AnimationEngine animation_fissure]
    void animation_rockwall();                          // -[AnimationEngine animation_rockwall]
    void animation_tornado();                           // -[AnimationEngine animation_tornado]
    void animation_windtunnel();                        // -[AnimationEngine animation_windtunnel]
    void animation_snakeeyes();                         // -[AnimationEngine animation_snakeeyes]
    void helper_snakeeyes(ax::Node* snakeeyes0);        // -[AnimationEngine helper_snakeeyes:]
    void animation_piercingdrill();                     // -[AnimationEngine animation_piercingdrill]
    void animation_heavyfeet();                         // -[AnimationEngine animation_heavyfeet]
    void animation_slash();                             // -[AnimationEngine animation_slash]
    void animation_volcano();                           // -[AnimationEngine animation_volcano]
    void animation_meteor();                            // -[AnimationEngine animation_meteor]
    void animation_battleroar();                        // -[AnimationEngine animation_battleroar]
    void helper_battleroar(ax::Node* battleroar0);      // -[AnimationEngine helper_battleroar:]
    void animation_sacrifice();                         // -[AnimationEngine animation_sacrifice]
    void animation_instantkill();                       // -[AnimationEngine animation_instantkill]
    void animation_bullseye();                          // -[AnimationEngine animation_bullseye]
    void animation_megaslash();                         // -[AnimationEngine animation_megaslash]
    void animation_poisonsting();                       // -[AnimationEngine animation_poisonsting]
    void animation_focusattack();                       // -[AnimationEngine animation_focusattack]
    void animation_excessiveforce();                    // -[AnimationEngine animation_excessiveforce]
    void animation_stimpack();                          // -[AnimationEngine animation_stimpack]
    void animation_lifeguard();                         // -[AnimationEngine animation_lifeguard]
    void animation_acceleration();                      // -[AnimationEngine animation_acceleration]
    void animation_distract();                          // -[AnimationEngine animation_distract]
    void animation_taunt();                             // -[AnimationEngine animation_taunt]
    void animation_heavysleep();                        // -[AnimationEngine animation_heavysleep]
    void animation_knockout();                          // -[AnimationEngine animation_knockout]
    void animation_screech();                           // -[AnimationEngine animation_screech]
    void animation_rocksmash();                         // -[AnimationEngine animation_rocksmash]
    void animation_meditate();                          // -[AnimationEngine animation_meditate]
    void animation_sworddance();                        // -[AnimationEngine animation_sworddance]
    void animation_laser();                             // -[AnimationEngine animation_laser]
    void animation_waterslash();                        // -[AnimationEngine animation_waterslash]
    void animation_clamp();                             // -[AnimationEngine animation_clamp]
    void animation_dirt();                              // -[AnimationEngine animation_dirt]
    void animation_blizzard();                          // -[AnimationEngine animation_blizzard]
    void animation_airpellet();                         // -[AnimationEngine animation_airpellet]
    void animation_windcutter();                        // -[AnimationEngine animation_windcutter]
    void animation_headbutt();                          // -[AnimationEngine animation_headbutt]
    void animation_punch();                             // -[AnimationEngine animation_punch]
    void animation_tackle();                            // -[AnimationEngine animation_tackle]
    void animation_slam();                              // -[AnimationEngine animation_slam]
    void animation_doublescratch();                     // -[AnimationEngine animation_doublescratch]
    void animation_headsmash();                         // -[AnimationEngine animation_headsmash]
    void animation_drunkfist();                         // -[AnimationEngine animation_drunkfist]
    void animation_dumbattack();                        // -[AnimationEngine animation_dumbattack]
    void animation_blindinglight();                     // -[AnimationEngine animation_blindinglight]
    void animation_sharpshooter();                      // -[AnimationEngine animation_sharpshooter]
    void animation_pummel();                            // -[AnimationEngine animation_pummel]
    void animation_incinerate();                        // -[AnimationEngine animation_incinerate]
    void animation_firerage();                          // -[AnimationEngine animation_firerage]
    void animation_doublesmash();                       // -[AnimationEngine animation_doublesmash]
    void animation_statusfreeze();                      // -[AnimationEngine animation_statusfreeze]
    void animation_statusconfused();                    // -[AnimationEngine animation_statusconfused]
    void animation_statusparalyze();                    // -[AnimationEngine animation_statusparalyze]
    void cleanCache();                                  // -[AnimationEngine cleanCache]

protected:
    // Loads a frame sheet once per engine; cleanCache() unloads what was loaded here.
    void cacheFrames(const std::string& plist);
    // [self schedule:@selector(finish) interval:t]
    void scheduleFinish(float interval);

    int _type{};                                 // 0xec
    int _targetDirection{};                      // 0xf0
    ax::ValueVector _cachedFiles{};              // 0xf4
    ax::ValueVector _cachedSounds{};             // 0xf8
    ax::ValueVector _scheduledSounds{};          // 0xfc
    ax::ValueVector _scheduledSoundsToDelete{};  // 0x100
    float _timer{};                              // 0x104
    bool _usingIPad{};                           // 0x108
};
}  // namespace mm
