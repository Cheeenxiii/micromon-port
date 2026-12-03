#include "game/HitRock.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HitRock initWithGameScene:]  @ 0x000d40b0
bool HitRock::initWithGameScene(Game* scene0)
{
    if (!ax::Layer::init())
        return false;
    _scene   = scene0;
    _counter = 0;
    loadButton();
    return true;
}

// PORT: -[HitRock loadButton]  @ 0x000d4114
void HitRock::loadButton()
{
    bool ipad = GameData::sharedData()->ipad();

    _button =
        MenuItemImage::create("HitRockButton1.png", "HitRockButton2.png", [this](ax::Object*) { buttonPressed(); });
    _button->setAnchorPoint(Vec2(1.0f, 0.0f));
    _button->setPosition(Vec2(winSize().width, 0.0f));
    auto* menu = Menu::create(_button, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 0);

    _arrow = Sprite::create("HitRockArrow.png");
    _arrow->setAnchorPoint(Vec2(0.5f, 0.0f));
    _arrow->setPosition(Vec2(winSize().width - (ipad ? 90.0f : 45.0f), 80.0f));
    addChild(_arrow, 1);

    float d = ipad ? 20.0f : 10.0f;
    _arrow->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.15f, Vec2(0.0f, -d)),
                                                             MoveBy::create(0.15f, Vec2(0.0f, d)),
                                                             DelayTime::create(0.1f), nullptr)));
}

// PORT: -[HitRock buttonPressed]  @ 0x000d445c
void HitRock::buttonPressed()
{
    if (_counter >= 15)
        return;
    Audio::shared().playEffect("PickaxeRock.wav");
    bool ipad = GameData::sharedData()->ipad();
    int m     = ipad ? 2 : 1;
    int x     = (ipad ? 0x2ee : 0x177) + m * (int)randomUniform(0x28);
    int y     = (ipad ? 0x208 : 0x104) + m * (int)randomUniform(0x28);
    _scene->hitRockSplashAt(Vec2((float)x, (float)y));
    int c = _counter++;
    if (c > 13)
    {
        _arrow->setVisible(false);
        _button->setVisible(false);
        _scene->finishHitRock();
    }
}

}  // namespace mm
