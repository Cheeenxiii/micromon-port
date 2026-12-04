#include "game/MicroWheelRewarder.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelRewarder initWithReward:andData:]  @ 0x001c5700
bool MicroWheelRewarder::initWithRewardAndData(const std::string& reward0, const ax::ValueMap& data1)
{
    if (!Layer::init())
        return false;
    _reward              = reward0;
    _rewardedMonsterData = data1;
    _usingIPad           = GameData::sharedData()->ipad();
    loadPlatform();
    loadEgg();
    loadMonster();
    schedule([this](float) { show(); }, 1.0f, "show");
    return true;
}

// PORT: -[MicroWheelRewarder onEnter]  @ 0x001c5820
void MicroWheelRewarder::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelRewarder loadPlatform]  @ 0x001c584c
void MicroWheelRewarder::loadPlatform()
{
    // The platform starts one screen height below the bottom edge; show() raises it.
    _platform = Sprite::create("MicroWheelEggPlatform.png");
    _platform->setPosition(Vec2(winSize().width * 0.5f, -winSize().height));
    addChild(_platform, 0);
}

// PORT: -[MicroWheelRewarder loadEgg]  @ 0x001c5950
void MicroWheelRewarder::loadEgg()
{
    // The egg's colour follows the element of the monster it hatches into.
    const ValueMap& monster = asMap(at(GameData::sharedData()->mobimon(), _reward));
    _egg                    = Sprite::create(nsformat("MicroWheelEgg_%@.png", objc::str(at(monster, "Element"))));
    _egg->setAnchorPoint(Vec2(0.5f, 0.0f));
    float x = _platform ? _platform->getContentSize().width * 0.5f : 0.0f;
    _egg->setPosition(Vec2(x, _usingIPad ? 120.0f : 60.0f));
    _platform->addChild(_egg, 1);
    // Wobbles like a capture chip: a jiggle with its sound, then a pause.
    _egg->runAction(RepeatForever::create(Sequence::create(
        CallFunc::create([this] { sound(); }), RotateBy::create(0.04f, 4.0f), RotateBy::create(0.08f, -8.0f),
        RotateBy::create(0.04f, 4.0f), DelayTime::create(1.3f), nullptr)));
}

// PORT: -[MicroWheelRewarder sound]  @ 0x001c5bd0
void MicroWheelRewarder::sound()
{
    Audio::shared().playEffect("CaptureJiggle.wav");
}

// PORT: -[MicroWheelRewarder show]  @ 0x001c5c10
void MicroWheelRewarder::show()
{
    _platform->runAction(MoveBy::create(2.0f, Vec2(0.0f, _usingIPad ? 1000.0f : 400.0f)));
    unschedule("show");
    schedule([this](float) { breakEgg(); }, 4.5f, "breakEgg");
}

// PORT: -[MicroWheelRewarder breakEgg]  @ 0x001c5cc8
void MicroWheelRewarder::breakEgg()
{
    _egg->stopAllActions();
    _egg->runAction(ScaleBy::create(0.15f, 2.2f));
    _egg->runAction(FadeOut::create(0.15f));
    spawnMonster();
    unschedule("breakEgg");
}

// PORT: -[MicroWheelRewarder spawnMonster]  @ 0x001c5d9c
void MicroWheelRewarder::spawnMonster()
{
    _monster->setVisible(true);
    _monster->sprite()->runAction(FadeIn::create(0.15f));
    Audio::shared().playEffect("Ice2.wav");
    // The name plate shows the level and growth the player actually received.
    const ValueMap& stats = asMap(at(_rewardedMonsterData, "Stats"));
    auto* slot            = mm::create<MicroWheelJackpotSlot>([&](MicroWheelJackpotSlot* o) {
        return o->initWithMonsterAndIndexWithLevelAndGrowth(objc::str(at(_monster->getInstanceData(), "Name")), -1,
                                                                       objc::intValue(at(stats, "LEVEL")),
                                                                       objc::intValue(at(stats, "GROWTH")));
    });
    if (!slot)
        return;
    slot->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 550.0f : 205.0f));
    addChild(slot, 1000);
}

// PORT: -[MicroWheelRewarder loadMonster]  @ 0x001c6008
void MicroWheelRewarder::loadMonster()
{
    _displayMonsterData = GameData::sharedData()->generateDataForMicromonWithLevelAndGrowthRate(_reward, 1, 10);
    _monster            = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(_displayMonsterData, "Front"); });
    _monster->setPosition(Vec2::ZERO);
    _monster->sprite()->setPosition(Vec2::ZERO);
    const Value& platformPosition = at(_monster->getCoreData(), "PlatformPosition");
    if (platformPosition.getType() != Value::Type::NONE)
    {
        const std::vector<std::string> parts = split(objc::str(platformPosition), ",");
        const float scale                    = _usingIPad ? 2.0f : 1.0f;
        float x                              = objc::floatValue(parts.at(0)) * scale;
        float y                              = objc::floatValue(parts.at(1)) * scale;
        _monster->setPosition(Vec2(static_cast<float>(static_cast<int>(x)), static_cast<float>(static_cast<int>(y))));
    }
    _platform->addChild(_monster, 0);
    _monster->unloadCache();
    _monster->setVisible(false);
    _monster->sprite()->setOpacity(0);
}

// PORT: -[MicroWheelRewarder getRewardName]  @ 0x001c6244
std::string MicroWheelRewarder::getRewardName()
{
    return _reward;
}

}  // namespace mm
