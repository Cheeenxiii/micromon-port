#include "game/StoryTellerDialog.h"

using namespace ax;

namespace mm
{
// PORT: -[StoryTellerDialog init]  @ 0x0019c36c
bool StoryTellerDialog::init()
{
    if (!ax::Layer::init())
        return false;
    _linesToWrite = ValueVector();
    loadBox();
    loadLabels();
    return true;
}

// PORT: -[StoryTellerDialog loadBox]  @ 0x0019c3f4
void StoryTellerDialog::loadBox()
{
    _box = Sprite::create("StoryBox.png");
    _box->setPosition(Vec2(winSize().width * 0.5f, 50.0f));
    addChild(_box, 0);
}

// PORT: -[StoryTellerDialog loadLabels]  @ 0x0019c4b0
void StoryTellerDialog::loadLabels()
{
    _labels.clear();
    for (int i = 0; i < 4; ++i)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", "");
        label->setAnchorPoint(Vec2::ZERO);
        // Each line sits one label height below the previous one, starting at y = 60.
        label->setPosition(Vec2(5.0f, 60.0f - (float)i * (label->getContentSize().height * label->getScaleY())));
        _box->addChild(label, 0);
        _labels.pushBack(label);
    }
}

// PORT: -[StoryTellerDialog write:]  @ 0x0019c63c
void StoryTellerDialog::write(const ax::ValueVector& lines0)
{
    for (auto* label : _labels)
        label->setString("");
    _linesToWrite = lines0;
}

}  // namespace mm
