#include "game/HatcheryBars.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[HatcheryBars init]  @ 0x0013f718
bool HatcheryBars::init()
{
    if (!ax::Layer::init())
        return false;
    loadBars();
    loadLabels();
    return true;
}

// PORT: -[HatcheryBars loadBars]  @ 0x0013f770
void HatcheryBars::loadBars()
{
    auto* titleBar = Sprite::create("General_TitleBar.png");
    titleBar->setAnchorPoint(Vec2(0.0f, 1.0f));
    titleBar->setPosition(Vec2(0.0f, 320.0f));
    addChild(titleBar, 0);

    auto* commentBar = Sprite::create("General_CommentBar.png");
    commentBar->setAnchorPoint(Vec2(1.0f, 0.0f));
    commentBar->setPosition(Vec2(winSize().width - 73.0f, 0.0f));
    addChild(commentBar, 0);

    auto* title = Sprite::create("HatcheryTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(5.0f, 318.0f));
    addChild(title, 0);
}

// PORT: -[HatcheryBars loadLabels]  @ 0x0013f8e4
void HatcheryBars::loadLabels()
{
    _bottomBarLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "");
    _bottomBarLabel->setAnchorPoint(Vec2::ZERO);
    _bottomBarLabel->setPosition(Vec2(10.0f, 3.0f));
    addChild(_bottomBarLabel, 1);
}

}  // namespace mm
