#include "game/FogScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[FogScreen init]
// PORT-AUTO
bool FogScreen::init()
{
    if (!ax::Layer::init())
        return false;
    {
        auto IVar2 = GameData::sharedData();
        auto cVar1 = (IVar2)->ipad();
        _usingIPad = cVar1;
        this->loadFog();
        this->schedule([this](float dt) {
            (void)dt;
            updateFog();
        }, 0.03f, "updateFog");
    }
    return true;
}

// PORT: -[FogScreen loadFog]  @ 0x001af3f4
void FogScreen::loadFog()
{
    _fog = Sprite::create("FogScreen.png");
    _fog->setAnchorPoint(Vec2::ZERO);
    _fog->setPosition(Vec2::ZERO);
    addChild(_fog, 0);
    const bool gotGoggles = at(GameData::sharedData()->switches(), "GotGoggles").asString() == "YES";
    _fog->setOpacity(gotGoggles ? 0x50 : 0xbe);
    if (_usingIPad)
        _fog->setScale(1.3f);
}

// PORT: -[FogScreen updateFog]  @ 0x001af524
void FogScreen::updateFog()
{
    // Scroll left by 35 (70 on iPad); once the right edge is within 20 (40) of the screen edge, jump back to x = 0.
    Vec2 p = _fog->getPosition();
    _fog->setPosition(Vec2(p.x - (_usingIPad ? 70.0f : 35.0f), p.y));
    const float right = _fog->getPositionX() + _fog->getContentSize().width;
    if (right <= winSize().width + (_usingIPad ? 40.0f : 20.0f))
        _fog->setPosition(Vec2(0.0f, _fog->getPositionY()));
}

// PORT: -[FogScreen reduceFog]  @ 0x001af6c8
void FogScreen::reduceFog()
{
    _fog->runAction(FadeTo::create(2.0f, 0x50));
}

}  // namespace mm
