#include "game/PROBar.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBar initWithFile:andMax:andCurrent:]  @ 0x00114ff8
bool PROBar::initWithFileAndMaxAndCurrent(const std::string& file0, float max1, float current2)
{
    if (!ax::Node::init())
        return false;
    _max           = max1;
    _current       = current2;
    _currentTarget = current2;
    _soundTimer    = 0;
    _echoTimer     = 0;
    _playSound     = GameData::sharedData()->proBarPlaySound();
    _doEcho        = GameData::sharedData()->proBarDoEcho();
    _barFile       = file0;
    loadSpriteWithFile(file0);
    instantBarRefresh();
    schedule([this](float) { updateBar(); }, 0.002f, "updateBar");
    return true;
}

// PORT: -[PROBar echo]  @ 0x00115184
void PROBar::echo()
{
    // A ghost copy of the bar that stretches and fades out behind it.
    auto sprite = Sprite::create(_barFile);
    sprite->setAnchorPoint(Vec2(0.0f, 0.5f));
    sprite->setPosition(Vec2::ZERO);
    addChild(sprite, 0);
    sprite->setTextureRect(_bar ? _bar->getTextureRect() : Rect::ZERO);
    sprite->runAction(
        Sequence::create(FadeOut::create(0.3f), CallFuncN::create([this](Node* n) { killNode(n); }), nullptr));
    sprite->runAction(ScaleTo::create(0.2f, 1.7f, 10.0f));
}

// PORT: -[PROBar killNode:]  @ 0x00115338
void PROBar::killNode(ax::Node* node0)
{
    node0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBar loadSpriteWithFile:]  @ 0x0011534c
void PROBar::loadSpriteWithFile(const std::string& file0)
{
    _bar = Sprite::create(file0);
    _bar->setAnchorPoint(Vec2(0.0f, 0.5f));
    _bar->setPosition(Vec2::ZERO);
    addChild(_bar, 0);
}

// PORT: -[PROBar instantBarRefresh]  @ 0x001153d0
void PROBar::instantBarRefresh()
{
    float width = widthForCurrentAndMax(_current, _max);
    Rect rect   = _bar ? _bar->getTextureRect() : Rect::ZERO;
    _bar->setTextureRect(Rect(0.0f, 0.0f, width, rect.size.height));
}

// PORT: -[PROBar updateBar]  @ 0x00115470
void PROBar::updateBar()
{
    if (_current == _currentTarget)
        return;
    if (_playSound)
    {
        _soundTimer += 0.002f;
        if (_soundTimer >= 0.003f)
        {
            _soundTimer = 0.0f;
            Audio::shared().playEffect("UI Cursor.wav");
        }
    }
    if (_doEcho)
    {
        _echoTimer += 0.002f;
        if (_echoTimer >= 0.03f)
        {
            _echoTimer = 0.0f;
            echo();
        }
    }
    float step = std::fabs(_max) / 90.0f;
    if (_current <= _currentTarget)
    {
        _current += step;
        if (_currentTarget < _current)
            _current = _currentTarget;
    }
    else
    {
        _current -= step;
        if (_current < _currentTarget)
            _current = _currentTarget;
    }
    instantBarRefresh();
}

// PORT: -[PROBar instantBarFinish]  @ 0x00115638
void PROBar::instantBarFinish()
{
    _current = _currentTarget;
    instantBarRefresh();
}

// PORT: -[PROBar widthForCurrent:andMax:]  @ 0x00115670
float PROBar::widthForCurrentAndMax(float current0, float max1)
{
    auto texture = _bar->getTexture();
    float width  = texture ? texture->getContentSize().width : 0.0f;
    return width / max1 * current0;
}

}  // namespace mm
