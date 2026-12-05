#include "game/EagleView.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// A rect stored in Game's ValueVectors as a ValueMap {x, y, width, height} in points (the original's NSValue CGRect).
Rect rectOf(const Value& v)
{
    const ValueMap& m = asMap(v);
    return Rect(at(m, "x").asFloat(), at(m, "y").asFloat(), at(m, "width").asFloat(), at(m, "height").asFloat());
}
}  // namespace

// PORT: -[EagleView initWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]  @ 0x0012611c
bool EagleView::initWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(
    const ax::ValueVector& rectangles0,
    int width1,
    int height2,
    const std::string& name3,
    const ax::Vector<Event*>& events4,
    const ax::ValueVector& entradas5)
{
    if (!Node::init())
        return false;
    _mapName        = name3;
    _rectangles     = rectangles0;
    _events         = events4;
    _entradas       = entradas5;
    _mapWidth       = width1 << 6;
    _mapHeight      = height2 << 6;
    _playerPosition = Vec2::ZERO;
    _canvasWidth    = 0x546;
    _canvasHeight   = 1000;
    _enabled        = true;
    _hasMap         = false;
    _usingIPad      = GameData::sharedData()->ipad();
    // Axmol: the original draws with ccDrawFilledRect inside -draw; we redraw a DrawNode child each frame instead.
    _canvas = DrawNode::create();
    _canvas->setBlendFunc(BlendFunc::ALPHA_NON_PREMULTIPLIED);  // colours below are straight (glColor4f) alpha
    // The game's ccDrawFilledRect hands its vertices straight to GL, without the content scale factor that
    // cocos2d 1.x applies to points, so the minimap is drawn in pixels: half size in points on a retina screen.
    _canvas->setScale(1.0f / Director::getInstance()->getContentScaleFactor());
    addChild(_canvas, 0);
    checkForMapStatus();
    return true;
}

// PORT: -[EagleView draw]  @ 0x001262e0
void EagleView::draw(ax::Renderer* renderer, const ax::Mat4& transform, uint32_t flags)
{
    Node::draw(renderer, transform, flags);  // [super draw]
    _canvas->clear();
    if (!_usingIPad)
        drawForIPhone();
    else
        drawForIPad();
}

// The iPhone branch of -[EagleView draw]. Coordinates here are in "doubled" minimap space: rects and event positions
// are multiplied by 2 and _playerPosition is already doubled (see updateWithPlayerPosition:).
void EagleView::drawForIPhone()
{
    auto fill = [this](float x1, float y1, float x2, float y2, const Color4F& c) {
        if (x1 != x2 && y1 != y2)
            _canvas->drawSolidRect(Vec2(x1, y1), Vec2(x2, y2), c);
    };
    if (!_enabled)
        return;
    fill(0, 0, static_cast<float>(_canvasWidth), static_cast<float>(_canvasHeight), Color4F(0.22f, 0.22f, 0.22f, 0.9f));
    fill(0, 0, static_cast<float>(_canvasWidth), static_cast<float>(_canvasHeight), Color4F(0.08f, 0.08f, 0.08f, 0.2f));
    if (!_hasMap)
        return;

    // Scroll offset: keep the player centred in the canvas, clamped at 0.
    // (The decompiled x-branch lost its conditional; it is assumed symmetrical to the y-branch.)
    const float halfW = static_cast<float>(_canvasWidth / 2);
    const float halfH = static_cast<float>(_canvasHeight / 2);
    const float offX  = (_playerPosition.x <= halfW) ? 0.0f : _playerPosition.x - halfW;
    const float offY  = (_playerPosition.y <= halfH) ? 0.0f : _playerPosition.y - halfH;

    auto drawRects = [&](const ValueVector& list, const Color4F& color) {
        for (const auto& v : list)
        {
            const Rect r = rectOf(v);
            const Rect fr =
                fixRect(Rect(r.origin.x - offX * 0.5f, r.origin.y - offY * 0.5f, r.size.width, r.size.height));
            fill(fr.origin.x * 2, fr.origin.y * 2, (fr.origin.x + fr.size.width) * 2,
                 (fr.origin.y + fr.size.height) * 2, color);
        }
    };
    drawRects(_rectangles, Color4F(0, 0, 0, 1));         // collision rectangles
    drawRects(_entradas, Color4F(1.0f, 1.0f, 0, 1.0f));  // entrances

    // Player marker.
    const float px = _playerPosition.x - offX;
    const float py = _playerPosition.y - offY;
    fill(px - 32.0f, py - 32.0f, px + 32.0f, py + 32.0f, Color4F(1.0f, 0, 0, 1.0f));

    // NPCs.
    for (auto* ev : _events)
    {
        if (at(ev->eventData(), "_npc").isNull())
            continue;
        if (ev->eventData().count("_ignoreMap") && lowercase(at(ev->eventData(), "_ignoreMap").asString()) == "yes")
            continue;
        const Vec2 pos = ev->getPosition();
        const Rect fr  = fixRect(Rect(pos.x * 2 - offX - 32.0f, pos.y * 2 - offY - 32.0f, 64.0f, 64.0f));
        if (!ev->questSignal())
        {
            fill(fr.origin.x, fr.origin.y, fr.origin.x + fr.size.width, fr.origin.y + fr.size.height,
                 Color4F(0.35f, 0.35f, 1.0f, 1.0f));
        }
        else
        {
            auto it = _signals.find(ev->uniqueID());
            if (it != _signals.end())
            {
                Sprite* sig = it->second;
                // The signal sprite is placed in points: half the pixel coordinates the rectangles are drawn in.
                sig->setPosition(Vec2(pos.x - offX * 0.5f, pos.y - offY * 0.5f));
                sig->setVisible(true);
                if (sig->getPositionX() < 0.0f || sig->getPositionY() < 0.0f)
                    sig->setVisible(false);
            }
        }
    }
}

// PORT: -[EagleView drawForIPad]  @ 0x00126b2c
void EagleView::drawForIPad()
{
    auto fill = [this](float x1, float y1, float x2, float y2, const Color4F& c) {
        if (x1 != x2 && y1 != y2)
            _canvas->drawSolidRect(Vec2(x1, y1), Vec2(x2, y2), c);
    };
    if (!_enabled)
        return;
    fill(0, 0, static_cast<float>(_canvasWidth), static_cast<float>(_canvasHeight), Color4F(0.22f, 0.22f, 0.22f, 0.9f));
    fill(0, 0, static_cast<float>(_canvasWidth), static_cast<float>(_canvasHeight), Color4F(0.08f, 0.08f, 0.08f, 0.2f));
    if (!_hasMap)
        return;

    // Unclamped scroll offset on iPad.
    const float offX = _playerPosition.x - static_cast<float>(_canvasWidth / 2);
    const float offY = _playerPosition.y - static_cast<float>(_canvasHeight / 2);

    // Collision rectangles: drawn at 1x with the full offset.
    for (const auto& v : _rectangles)
    {
        const Rect r  = rectOf(v);
        const Rect fr = fixRect(Rect(r.origin.x - offX, r.origin.y - offY, r.size.width, r.size.height));
        fill(fr.origin.x, fr.origin.y, fr.origin.x + fr.size.width, fr.origin.y + fr.size.height, Color4F(0, 0, 0, 1));
    }
    // Entrances: quirk kept, these are drawn doubled with half the offset (unlike the rectangles above).
    for (const auto& v : _entradas)
    {
        const Rect r  = rectOf(v);
        const Rect fr = fixRect(Rect(r.origin.x - offX * 0.5f, r.origin.y - offY * 0.5f, r.size.width, r.size.height));
        fill(fr.origin.x * 2, fr.origin.y * 2, (fr.origin.x + fr.size.width) * 2, (fr.origin.y + fr.size.height) * 2,
             Color4F(1.0f, 1.0f, 0, 1.0f));
    }
    // Player marker.
    const float px = _playerPosition.x - offX;
    const float py = _playerPosition.y - offY;
    fill(px - 32.0f, py - 32.0f, px + 32.0f, py + 32.0f, Color4F(1.0f, 0, 0, 1.0f));

    // NPCs (no _ignoreMap check on iPad).
    for (auto* ev : _events)
    {
        if (at(ev->eventData(), "_npc").isNull())
            continue;
        const Vec2 pos = ev->getPosition();
        const Rect fr  = fixRect(Rect(pos.x - offX - 32.0f, pos.y - offY - 32.0f, 64.0f, 64.0f));
        if (!ev->questSignal())
        {
            fill(fr.origin.x, fr.origin.y, fr.origin.x + fr.size.width, fr.origin.y + fr.size.height,
                 Color4F(0.35f, 0.35f, 1.0f, 1.0f));
        }
        else
        {
            auto it = _signals.find(ev->uniqueID());
            if (it != _signals.end())
            {
                Sprite* sig = it->second;
                sig->setPosition(Vec2(pos.x - offX, pos.y - offY));
                sig->setVisible(true);
                if (sig->getPositionX() < 0.0f || sig->getPositionY() < 0.0f)
                    sig->setVisible(false);
            }
        }
    }
}

// PORT: -[EagleView getEvents]
// PORT-AUTO
ax::Vector<Event*>& EagleView::getEvents()
{
    return _events;
}

// PORT: -[EagleView fixRect:]  @ 0x00127238
ax::Rect EagleView::fixRect(const ax::Rect& rect0)
{
    // Clips a rect that starts at a negative x/y to 0, shrinking its size by the part that was cut off.
    float x = rect0.origin.x, y = rect0.origin.y, w = rect0.size.width, h = rect0.size.height;
    if (x < 0.0f)
    {
        w = w - std::fabs(x);
        x = 0.0f;
        if (w < 0.0f)
            w = 0.0f;
    }
    if (y < 0.0f)
    {
        h = h - std::fabs(y);
        y = 0.0f;
        if (h < 0.0f)
            h = 0.0f;
    }
    return Rect(x, y, w, h);
}

// PORT: -[EagleView disable]
// PORT-AUTO
void EagleView::disable()
{
    _enabled = 0;
    return;
}

// PORT: -[EagleView updateWithPlayerPosition:]  @ 0x001272c4
void EagleView::updateWithPlayerPosition(const ax::Vec2& position0)
{
    if (!GameData::sharedData()->ipad())
        _playerPosition = Vec2(position0.x + position0.x, position0.y + position0.y);  // doubled minimap space
    else
        _playerPosition = position0;
}

// PORT: -[EagleView updateQuestSignals]  @ 0x00127364
void EagleView::updateQuestSignals()
{
    for (auto& kv : _signals)
        kv.second->removeFromParentAndCleanup(true);
    _signals.clear();
    for (auto* ev : _events)
    {
        if (at(ev->eventData(), "_npc").isNull() || !ev->questSignal())
            continue;
        Sprite* sig = nullptr;
        if (ev->questSignal()->getTag() == 10)
            sig = Sprite::create("Question.png");
        else if (ev->questSignal()->getTag() == 0x14)
            sig = Sprite::create("Exclamation.png");
        if (!sig)
            continue;  // original reuses a stale/uninitialised sprite here (would assert); skipped
        sig->setScale(2.8f);
        addChild(sig, 1000);
        _signals.insert(ev->uniqueID(), sig);
    }
}

// PORT: -[EagleView checkForMapStatus]
// PORT-AUTO
void EagleView::checkForMapStatus()
{
    _hasMap = 1;
    return;
}

}  // namespace mm
