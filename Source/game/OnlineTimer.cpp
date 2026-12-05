#include "game/OnlineTimer.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The countdown font has no zero glyph: "0" is drawn with the letter o.
std::string timerText(float time)
{
    return replaceAll(nsformat("%.0f", static_cast<double>(time)), "0", "o");
}
}  // namespace

// PORT: -[OnlineTimer initWithTime:andSubject:]  @ 0x000b30d8
bool OnlineTimer::initWithTimeAndSubject(float time0, int subject1)
{
    return initWithTimeAndSubjectInstant(time0, subject1, false);
}

// PORT: -[OnlineTimer initWithTime:andSubject:instant:]  @ 0x000b31cc
bool OnlineTimer::initWithTimeAndSubjectInstant(float time0, int subject1, bool instant2)
{
    if (!ax::Layer::init())
        return false;
    _originalTime = time0;
    _time         = time0;
    _subject      = subject1;
    _usingIPad    = GameData::sharedData()->ipad();
    _instant      = instant2;
    loadBar();
    // Subject 0 is the local player: only that timer counts down.
    if (_subject == 0)
        schedule([this](float) { reduce(); }, 1.0f, "reduce");
    return true;
}

// PORT: -[OnlineTimer getSubject]  @ 0x000b32cc
int OnlineTimer::getSubject()
{
    return _subject;
}

// PORT: -[OnlineTimer loadBar]  @ 0x000b32dc
void OnlineTimer::loadBar()
{
    const float k = _usingIPad ? 2.0f : 1.0f;

    _box = ax::Sprite::create(_subject == 0 ? "OnlineTimerSelfBG.png" : "OnlineTimerEnemyBG.png");
    _box->setAnchorPoint(Vec2(1.0f, 0.0f));
    addChild(_box, 0);
    const Size boxSize = _box->getContentSize();
    if (!_instant)
    {
        // The box starts just off the right edge, slides in, then overshoots by 10 points to its resting place.
        _box->setPosition(Vec2(winSize().width + boxSize.width, 80.0f * k));
        _box->runAction(Sequence::create(MoveBy::create(0.2f, Vec2(-boxSize.width, 0.0f)),
                                         MoveBy::create(0.1f, Vec2(10.0f * k, 0.0f)), nullptr));
    }
    else
    {
        _box->setPosition(Vec2(winSize().width + 10.0f * k, 80.0f * k));
    }

    _bar = mm::create<OnlineCircleBar>();
    _bar->setPosition(Vec2(boxSize.width * 0.5f, 50.0f * k));
    _box->addChild(_bar, 0);
    // The circular bar is never shown: only the number is.
    _bar->setVisible(false);

    if (_subject != 1)
    {
        _timerLabel = Label::createWithBMFont("OnlineTimerFont.fnt", timerText(_time));
        _timerLabel->setPosition(Vec2(boxSize.width * 0.5f, boxSize.height * 0.5f + 14.0f * k));
        _box->addChild(_timerLabel, 100);
        return;
    }

    // The opponent's box shows three dots that fill up in turn and a spinning wheel while waiting.
    _bar->setVisible(false);
    _dots.clear();
    for (int x = 63; x != 75; x += 4)
    {
        auto* dot = ax::Sprite::create("ProfileCreationDot.png");
        dot->setPosition(Vec2(k * static_cast<float>(x), k * 8.0f));
        _box->addChild(dot, 0);
        _dots.pushBack(dot);
        dot->setVisible(false);
    }
    schedule([this](float) { updateDots(); }, 0.45f, "updateDots");

    auto* rotator = ax::Sprite::create("OnlinePreBattleRotator.png");
    rotator->setPosition(Vec2(boxSize.width * 0.5f, boxSize.height * 0.5f + 12.0f * k));
    _box->addChild(rotator, 1000);
    rotator->setScale(0.55f);
    rotator->runAction(RepeatForever::create(RotateBy::create(0.5f, 360.0f)));
}

// PORT: -[OnlineTimer updateDots]  @ 0x000b3a04
void OnlineTimer::updateDots()
{
    // Shows the next hidden dot; once the third is showing, the next tick hides them all again.
    int shown = 0;
    for (auto* dot : _dots)
    {
        if (!dot->isVisible())
        {
            dot->setVisible(true);
            return;
        }
        if (shown > 1)
        {
            for (auto* other : _dots)
                other->setVisible(false);
        }
        ++shown;
    }
}

// PORT: -[OnlineTimer reduce]  @ 0x000b3b80
void OnlineTimer::reduce()
{
    _time -= 1.0f;
    _bar->barSprite()->setFill(
        static_cast<int>((360.0 / static_cast<double>(_originalTime)) * static_cast<double>(_time)));
    // The warning sound repeats on every tick of the last three seconds, 0 included.
    if (_time <= 3.0f)
        Audio::shared().playEffect("UI Back.wav");
    if (_time <= 0.0f)
    {
        unschedule("reduce");
        if (auto* scene = dynamic_cast<PROBattleScene*>(getParent()))
            scene->onlineTimerIsOverForSubject(_subject);
    }
    _timerLabel->setString(timerText(_time));
}

// PORT: -[OnlineTimer begoneInstant:]  @ 0x000b3d40
void OnlineTimer::begoneInstant(bool instant0)
{
    if (instant0)
    {
        suicide();
        return;
    }
    // The box slides back out to the right, then the timer removes itself.
    const float k = _usingIPad ? 2.0f : 1.0f;
    _box->runAction(Sequence::create(
        MoveBy::create(0.1f, Vec2(-10.0f * k, 0.0f)), MoveBy::create(0.2f, Vec2(_box->getContentSize().width, 0.0f)),
        CallFunc::create([self = ax::RefPtr<OnlineTimer>(this)] { self->suicide(); }), nullptr));
}

// PORT: -[OnlineTimer suicide]  @ 0x000b3e74
void OnlineTimer::suicide()
{
    if (auto* scene = dynamic_cast<PROBattleScene*>(getParent()))
        scene->killTimer(this);
}

}  // namespace mm
