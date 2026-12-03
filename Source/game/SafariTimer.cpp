#include "game/SafariTimer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[SafariTimer init]  @ 0x001b1390
bool SafariTimer::init()
{
    if (!ax::Layer::init())
        return false;
    auto* gd   = GameData::sharedData();
    _minutes   = at(gd->playerData(), "SafariMinutes").asInt();
    _seconds   = at(gd->playerData(), "SafariSeconds").asInt();
    _usingIPad = gd->ipad();
    loadTimer();
    _finished = false;
    _working  = true;
    return true;
}

// PORT: -[SafariTimer loadTimer]  @ 0x001b14d0
void SafariTimer::loadTimer()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);  // cocos2d format 6
    _sprite = Sprite::create("SafariTimerBG.png");
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);  // cocos2d format 7
    _sprite->setAnchorPoint(Vec2(0.5f, 0.5f));
    _sprite->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 650.0f : 250.0f));
    addChild(_sprite, 0);
    // Arial is an iOS system font (not shipped with the game): use the platform font of that name.
    _label        = Label::createWithSystemFont("-", "Arial", _usingIPad ? 30.0f : 15.0f);
    const Size cs = _sprite->getContentSize();
    _label->setPosition(Vec2(cs.width * 0.5f + (_usingIPad ? 20.0f : 10.0f), cs.height * 0.5f));
    _sprite->addChild(_label, 0);
    updateTimer();
    schedule([this](float) { updateTimer(); }, 1.0f, "updateTimer");
    _sprite->setOpacity(0xff);
}

// PORT: -[SafariTimer updateTimer]  @ 0x001b17f4
void SafariTimer::updateTimer()
{
    if (!_working)
        return;
    int s    = _seconds;
    _seconds = s - 1;
    if (_seconds == 0 || s < 1)
    {
        _seconds = 0x3b;
        _minutes -= 1;
    }
    auto* gd                          = GameData::sharedData();
    gd->playerData()["SafariMinutes"] = Value(_minutes);
    gd->playerData()["SafariSeconds"] = Value(_seconds);
    if (_minutes >= 0)
    {
        // Format string is ambiguous in the lifted code; the "0:0" fallback below shows it is "%d:%d".
        _label->setString(nsformat("%d:%d", _minutes, _seconds));
        return;
    }
    _label->setString("0:0");
    unschedule("updateTimer");
    _finished = true;
}

// PORT: -[SafariTimer pause]  @ 0x001b19c8
void SafariTimer::pause()
{
    _working = false;
}

// PORT: -[SafariTimer resume]
// PORT-AUTO
void SafariTimer::resume()
{
    _working = 1;
    return;
}

}  // namespace mm
