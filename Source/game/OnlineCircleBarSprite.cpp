#include "game/OnlineCircleBarSprite.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[OnlineCircleBarSprite init]  @ 0x001c64a8
bool OnlineCircleBarSprite::init()
{
    if (!ax::Sprite::init())
        return false;
    setUpBar();
    return true;
}

// The game creates the bar with spriteWithFile:. In cocos2d 1.x that runs -init through
// initWithTexture:rect:, which Axmol's initWithFile does not, so the setup is applied here too.
bool OnlineCircleBarSprite::initWithFile(std::string_view filename)
{
    if (!ax::Sprite::initWithFile(filename))
        return false;
    setUpBar();
    return true;
}

void OnlineCircleBarSprite::setUpBar()
{
    _usingIPad = GameData::sharedData()->ipad();
    _fill      = 275;
    _radius    = _usingIPad ? 50 : 25;
}

// PORT: -[OnlineCircleBarSprite draw]  @ 0x001c6540
void OnlineCircleBarSprite::draw(ax::Renderer* renderer, const ax::Mat4& transform, uint32_t flags)
{
    Sprite::draw(renderer, transform, flags);  // [super draw]
    if (!_pie)
    {
        // The original draws the pie with raw GL inside -draw; a child DrawNode, refilled every frame, does it here.
        _pie = DrawNode::create();
        _pie->setBlendFunc(BlendFunc::ALPHA_NON_PREMULTIPLIED);
        addChild(_pie, 0);
    }
    _pie->clear();

    // Timer colour: green when full, through yellow and orange, to red when nearly empty. Below 0 the
    // original sets no colour and keeps whatever GL colour was current; white stands in for it.
    Color4F color(1.0f, 1.0f, 1.0f, 1.0f);
    if (_fill > 314)
        color = Color4F(0.0f, 1.0f, 0.0f, 1.0f);
    else if (_fill >= 270)
        color = Color4F(0.3f, 1.0f, 0.0f, 1.0f);
    else if (_fill >= 225)
        color = Color4F(0.6f, 1.0f, 0.0f, 1.0f);
    else if (_fill >= 180)
        color = Color4F(0.9f, 1.0f, 0.0f, 1.0f);
    else if (_fill >= 135)
        color = Color4F(1.0f, 0.8f, 0.0f, 1.0f);
    else if (_fill >= 90)
        color = Color4F(1.0f, 0.5f, 0.0f, 1.0f);
    else if (_fill >= 45)
        color = Color4F(1.0f, 0.25f, 0.0f, 1.0f);
    else if (_fill >= 0)
        color = Color4F(1.0f, 0.0f, 0.0f, 1.0f);

    // ccDrawFilledCircle(center, radius, start, sweep, segments): a triangle fan from the centre through
    // rim points every 2*pi/segments, starting at the top (pi/2) and covering `fill` degrees.
    const int k        = _usingIPad ? 2 : 1;
    const Vec2 center  = Vec2(static_cast<float>(31 * k), static_cast<float>(30 * k));
    const float radius = static_cast<float>(_radius);
    const float start  = 1.5707964f;
    const float sweep  = static_cast<float>((_fill / 180.0) * 3.141592653589793);
    const float step   = 6.2831855f / 360.0f;
    if (sweep == 0.0f)
        return;
    const unsigned int n = static_cast<unsigned int>(sweep / step);
    std::vector<Vec2> rim;
    rim.reserve(n + 2);
    for (unsigned int i = 0; i <= n + 1; ++i)
    {
        const float theta = step * static_cast<float>(i) + start;
        rim.emplace_back(center.x + cosf(theta) * radius, center.y + sinf(theta) * radius);
    }
    for (size_t i = 0; i + 1 < rim.size(); ++i)
        _pie->drawTriangle(center, rim[i], rim[i + 1], color);
}

}  // namespace mm
