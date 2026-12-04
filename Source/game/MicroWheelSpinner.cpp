#include "game/MicroWheelSpinner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelSpinner initWithRewards:]  @ 0x001c5028
bool MicroWheelSpinner::initWithRewards(const ax::ValueVector& rewards0)
{
    if (!Layer::init())
        return false;
    _rewards      = rewards0;
    _displayIndex = 0;
    loadTextures();
    loadDisplay();
    spin();
    _spinDelay = 0.08f;
    schedule([this](float) { spin(); }, _spinDelay, "spin");
    return true;
}

// PORT: -[MicroWheelSpinner onEnter]  @ 0x001c510c
void MicroWheelSpinner::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelSpinner loadTextures]  @ 0x001c5138
void MicroWheelSpinner::loadTextures()
{
    // One portrait per monster the wheel can give; the display cycles through them while spinning.
    _textures.clear();
    for (const auto& reward : _rewards)
        _textures.pushBack(
            Director::getInstance()->getTextureCache()->addImage(nsformat("WheelPortrait_%@.png", objc::str(reward))));
}

// PORT: -[MicroWheelSpinner loadDisplay]  @ 0x001c52a8
void MicroWheelSpinner::loadDisplay()
{
    _display = Sprite::createWithTexture(_textures.at(0));
    _display->setPosition(Vec2(-8.0f, 0.0f));
    addChild(_display, 0);
    _display->setScale(1.0f);
}

// PORT: -[MicroWheelSpinner spin]  @ 0x001c5348
void MicroWheelSpinner::spin()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _displayIndex++;
    if (_displayIndex >= static_cast<int>(_textures.size()))
        _displayIndex = 0;
    Texture2D* texture = _textures.at(_displayIndex);
    _display->setTexture(texture);
    Size size = texture ? texture->getContentSize() : Size::ZERO;
    _display->setTextureRect(Rect(0.0f, 0.0f, size.width, size.height));
    if (_slowingDown)
    {
        // Once a reward is chosen, each step waits 1/7 s longer until the delay reaches one second.
        if (_spinDelay >= 1.0f)
        {
            stop();
        }
        else
        {
            _spinDelay += 0.14285715f;
            unschedule("spin");
            schedule([this](float) { spin(); }, _spinDelay, "spin");
        }
    }
}

// PORT: -[MicroWheelSpinner slowDownWithReward:]  @ 0x001c5500
void MicroWheelSpinner::slowDownWithReward(const std::string& reward0)
{
    _slowingDown  = true;
    _chosenReward = reward0;
}

// PORT: -[MicroWheelSpinner stop]  @ 0x001c5554
void MicroWheelSpinner::stop()
{
    unschedule("spin");
    Texture2D* texture =
        Director::getInstance()->getTextureCache()->addImage(nsformat("WheelPortrait_%@.png", _chosenReward));
    _display->setTexture(texture);
    Size size = texture ? texture->getContentSize() : Size::ZERO;
    _display->setTextureRect(Rect(0.0f, 0.0f, size.width, size.height));
}

// PORT: -[MicroWheelSpinner getChosenReward]  @ 0x001c5660
std::string MicroWheelSpinner::getChosenReward()
{
    return _chosenReward;
}

}  // namespace mm
