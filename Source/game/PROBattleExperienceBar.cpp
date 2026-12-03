#include "game/PROBattleExperienceBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleExperienceBar init]
// PORT-AUTO
bool PROBattleExperienceBar::init()
{
    if (!ax::Node::init())
        return false;
    {
        this->loadSprites();
        this->loadBar();
    }
    return true;
}

// PORT: -[PROBattleExperienceBar loadSprites]  @ 0x00119098
void PROBattleExperienceBar::loadSprites()
{
    _backgroundSprite = Sprite::create("BattleExperienceBarBG.png");
    _topSprite        = Sprite::create("BattleExperienceBarTOP.png");
    _backgroundSprite->setPosition(Vec2(240.0f, _backgroundSprite->getContentSize().height * 0.5f));
    _topSprite->setPosition(Vec2(240.0f, _topSprite->getContentSize().height * 0.5f));
    addChild(_backgroundSprite, 0);
    addChild(_topSprite, 2);
}

// PORT: -[PROBattleExperienceBar loadBar]  @ 0x001191c0
void PROBattleExperienceBar::loadBar()
{
    _bar = mm::create<PROBar>(
        [&](PROBar* o) { return o->initWithFileAndMaxAndCurrent("BattleExperienceBar.png", 100.0f, 0.0f); });
    _bar->setPosition(Vec2(0.0f, 3.0f));
    addChild(_bar, 1);
    _bar->bar()->setOpacity(0x96);
}

// PORT: -[PROBattleExperienceBar refreshBarWithCurrent:andMax:]  @ 0x00119270
void PROBattleExperienceBar::refreshBarWithCurrentAndMax(float current0, float max1)
{
    _bar->setMax(max1);
    _bar->setCurrent(0.0f);
    _bar->setCurrentTarget(current0);
}

}  // namespace mm
