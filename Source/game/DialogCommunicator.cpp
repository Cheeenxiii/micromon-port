#include "game/DialogCommunicator.h"

#include "core/Audio.h"
#include "game/DialogCommunicatorSprite.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[DialogCommunicator init]  @ 0x001d8728
bool DialogCommunicator::init()
{
    if (!Layer::init())
        return false;
    _currentPortrait = "";
    _usingIPad       = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[DialogCommunicator setPortrait:]  @ 0x001d87bc
void DialogCommunicator::setPortrait(const std::string& portrait0)
{
    // nil in the original is passed as "" here. Both lead to the same state:
    // with "" the non-nil path would also clear the portrait, remove the sprite
    // and skip createSprite (since "" is not a valid portrait).
    if (portrait0.empty())
    {
        _currentPortrait = "";
        removeSprite();
        return;
    }
    if (_currentPortrait == portrait0)
        return;
    _currentPortrait = portrait0;
    removeSprite();
    if (isPortraitValid(_currentPortrait))
        createSprite();
}

// PORT: -[DialogCommunicator isPortraitValid:]  @ 0x001d88b0
bool DialogCommunicator::isPortraitValid(const std::string& valid0)
{
    const std::string lower = lowercase(valid0);
    if (lower == "portrait_comm_b002.png")
        return true;
    return lower == "portrait_comm_malk.png";
}

// PORT: -[DialogCommunicator createSprite]  @ 0x001d890c
void DialogCommunicator::createSprite()
{
    _sprite = mm::create<DialogCommunicatorSprite>();
    // iPhone layout: x = 20, y = winHeight - 70 (iPad: 40 / 140, floats at 0x001d8a64 / 0x001d8a68).
    _sprite->setPosition(Vec2(20.0f, winSize().height - 70.0f));
    addChild(_sprite, 0);
    Audio::shared().playEffect("DialogCommunicatorSound.wav");
    if (GameData::sharedData()->canVibrate())
    {
        // Original: AudioServicesPlaySystemSound(kSystemSoundID_Vibrate), a ~0.4 s
        // buzz on iOS. VIBRATE is declared in AndroidManifest.xml.
        ax::Device::vibrate(0.4f);
    }
}

// PORT: -[DialogCommunicator removeSprite]  @ 0x001d8a6c
void DialogCommunicator::removeSprite()
{
    if (!_sprite)
        return;
    _sprite->removeFromParentAndCleanup(true);
    _sprite = nullptr;
}

}  // namespace mm
