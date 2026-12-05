#include "game/CCScrollLayer.h"

#include <algorithm>
#include <cmath>

#include "core/Audio.h"

using namespace ax;

namespace mm
{
namespace
{
// A swipe that lasted at most this long (first sample to release) keeps sliding after the finger lifts.
constexpr double kSlideTimeLimit = 0.2;
// Tag of the momentum action; the out-of-bounds check only looks at layers that are sliding.
constexpr int kSlideActionTag = 0x19;

// FPToFixed(..., 3): the original rounds toward zero before comparing or positioning.
float truncated(float v)
{
    return static_cast<float>(static_cast<int>(v));
}
}  // namespace

CCScrollLayer::~CCScrollLayer()
{
    if (_touchListener)
        _eventDispatcher->removeEventListener(_touchListener);
    if (_pageDots)
        _pageDots->release();
}

// PORT: +[CCScrollLayer nodeWithLayers:widthOffset:]  @ 0x000e8d64
CCScrollLayer* CCScrollLayer::nodeWithLayersWidthOffset(const std::vector<ax::Node*>& layers, int widthOffset)
{
    return mm::create<CCScrollLayer>(
        [&](CCScrollLayer* o) { return o->initWithLayersWidthOffset(layers, widthOffset); });
}

// PORT: -[CCScrollLayer initWithLayers:widthOffset:]  @ 0x000e8da4
bool CCScrollLayer::initWithLayersWidthOffset(const std::vector<ax::Node*>& layers, int widthOffset)
{
    if (!Layer::init())
        return false;
    setIsTouchEnabled(true);
    setMinimumTouchLengthToSlide(30.0f);
    setMinimumTouchLengthToChangePage(100.0f);
    setShowPagesIndicator(true);
    _currentScreen  = 1;
    _scrollDistance = winSize().width - static_cast<float>(widthOffset);
    int index       = 0;
    for (Node* layer : layers)
    {
        layer->setAnchorPoint(Vec2(0.0f, 0.0f));
        layer->setPosition(Vec2(static_cast<float>(index) * _scrollDistance, 0.0f));
        addChild(layer);
        index++;
    }
    _totalScreens = static_cast<int>(layers.size());
    _isHorizontal = true;
    return true;
}

// PORT: +[CCScrollLayer nodeWithLayers:heightOffset:]  @ 0x000e8fe8
// The original sends -initWithLayers:heightOffset:, which the class does not implement, so nothing calls this.
// The bottom limit of the vertical variant is taken as 0 here.
CCScrollLayer* CCScrollLayer::nodeWithLayersHeightOffset(const std::vector<ax::Node*>& layers, int heightOffset)
{
    return mm::create<CCScrollLayer>(
        [&](CCScrollLayer* o) { return o->initWithLayersHeightOffsetAndBottomY(layers, heightOffset, 0.0f); });
}

// PORT: -[CCScrollLayer initWithLayers:heightOffset:andBottomY:]  @ 0x000e9028
bool CCScrollLayer::initWithLayersHeightOffsetAndBottomY(const std::vector<ax::Node*>& layers,
                                                         int heightOffset,
                                                         float bottomY)
{
    if (!Layer::init())
        return false;
    setIsTouchEnabled(true);
    setMinimumTouchLengthToSlide(30.0f);
    setMinimumTouchLengthToChangePage(100.0f);
    setShowPagesIndicator(false);
    _currentScreen  = 1;
    _scrollDistance = winSize().height - static_cast<float>(heightOffset);
    int index       = 0;
    for (Node* layer : layers)
    {
        layer->setAnchorPoint(Vec2(0.0f, 0.0f));
        layer->setPosition(Vec2(0.0f, -(static_cast<float>(index) * _scrollDistance)));
        addChild(layer);
        index++;
    }
    _totalScreens = static_cast<int>(layers.size());
    _isHorizontal = false;
    _bottomY      = bottomY;
    // The scrollable height is the summed height of the first layer's children.
    _layerHeight = 0.0f;
    for (Node* child : layers.at(0)->getChildren())
        _layerHeight += child->getContentSize().height;
    _registeredPoints.clear();
    _slideTimer = 0.0f;
    schedule([this](float) { updateSlideTimer(); }, 0.01f, "updateSlideTimer");
    schedule([this](float) { checkIfOutOfBoundsWhileSliding(); }, 0.03f, "checkIfOutOfBoundsWhileSliding");
    return true;
}

// PORT: -[CCScrollLayer updateSlideTimer]  @ 0x000e9408
void CCScrollLayer::updateSlideTimer()
{
    // The sum is done in double precision and the timer wraps to 0 at 10000 seconds.
    const float next = static_cast<float>(static_cast<double>(_slideTimer) + 0.01);
    _slideTimer      = next < 10000.0f ? next : 0.0f;
}

// PORT: -[CCScrollLayer onEnter]  @ 0x000e9454
void CCScrollLayer::onEnter()
{
    Layer::onEnter();
    registerWithTouchDispatcher();
    // The resting position of the list: the scroll limit at the top is wherever the layer was placed.
    _topY = getPositionY();
}

void CCScrollLayer::onExit()
{
    if (_touchListener)
    {
        _eventDispatcher->removeEventListener(_touchListener);
        _touchListener = nullptr;
    }
    Layer::onExit();
}

// CCLayer registers its touch delegate when it enters the scene while touches are enabled.
void CCScrollLayer::setIsTouchEnabled(bool enabled)
{
    _touchEnabled = enabled;
    if (_touchListener)
        _touchListener->setEnabled(enabled);
}

// PORT: -[CCScrollLayer registerWithTouchDispatcher]  @ 0x000e94c0
// The original adds a targeted delegate with priority -129 that does not swallow touches, so it sees touches
// before CCMenu (-128) and still lets the menu items take them.
void CCScrollLayer::registerWithTouchDispatcher()
{
    if (_touchListener)
        return;
    _touchListener = ax::EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(false);
    _touchListener->onTouchBegan     = [this](ax::Touch* t, ax::Event* e) { return ccTouchBegan(t, e); };
    _touchListener->onTouchMoved     = [this](ax::Touch* t, ax::Event* e) { ccTouchMoved(t, e); };
    _touchListener->onTouchEnded     = [this](ax::Touch* t, ax::Event* e) { ccTouchEnded(t, e); };
    _touchListener->onTouchCancelled = [this](ax::Touch*, ax::Event*) {};
    _touchListener->setEnabled(_touchEnabled);
    _eventDispatcher->addEventListenerWithFixedPriority(_touchListener, -129);
}

// PORT: -[CCScrollLayer visit]  @ 0x000e9504
// The original has no scissor test: the layer draws unclipped, followed by the page dots. The dots are drawn
// after the layer's own transform is popped, so they stay in place while the pages move.
void CCScrollLayer::visit(ax::Renderer* renderer, const ax::Mat4& parentTransform, uint32_t parentFlags)
{
    Layer::visit(renderer, parentTransform, parentFlags);
    if (!showPagesIndicator())
        return;

    const int total = _totalScreens;
    std::vector<Vec2> points;
    const Size size = getContentSize();
    if (_isHorizontal)
    {
        const float y = std::ceil(size.height * 0.125f);
        for (int i = 0; i < total; i++)
        {
            const float x =
                (static_cast<float>(i) - (static_cast<float>(total) - 1.0f) * 0.5f) * 16.0f + size.width * 0.5f;
            points.emplace_back(x, y);
        }
    }
    else
    {
        const float x = size.width - std::ceil(size.width * 0.125f);
        for (int i = 0; i < total; i++)
        {
            const float y =
                size.height * 0.5f + (static_cast<float>(i) - (static_cast<float>(total) - 1.0f) * 0.5f) * -16.0f;
            points.emplace_back(x, y);
        }
    }

    if (!_pageDots)
    {
        _pageDots = DrawNode::create();
        _pageDots->retain();
    }
    // GL points of 6 * contentScaleFactor pixels are 6 points wide: dots of radius 3.
    _pageDots->clear();
    for (const Vec2& p : points)
        _pageDots->drawDot(p, 3.0f, Color4F(150.0f / 255.0f, 150.0f / 255.0f, 150.0f / 255.0f, 1.0f));
    if (_currentScreen >= 1 && _currentScreen <= total)
        _pageDots->drawDot(points[_currentScreen - 1], 3.0f, Color4F::WHITE);
    _pageDots->visit(renderer, parentTransform, parentFlags);
}

// PORT: -[CCScrollLayer moveToPage:]  @ 0x000e981c
void CCScrollLayer::moveToPage(int page)
{
    const float offset = static_cast<float>(page - 1) * _scrollDistance;
    Vec2 target;
    if (_isHorizontal)
        target = Vec2(truncated(-offset), 0.0f);
    else
        target = Vec2(0.0f, truncated(offset));
    runAction(MoveTo::create(0.3f, target));
    _currentScreen = page;
}

// PORT: -[CCScrollLayer claimTouch:]  @ 0x000e98c8
// The original puts the touch back into this delegate's claimed list after the dispatcher cancelled it for every
// handler. The Axmol dispatcher keeps cancelAndStoleTouch from cancelling this listener, so the claim stays.
void CCScrollLayer::claimTouch(ax::Touch* touch) {}

// PORT: -[CCScrollLayer cancelAndStoleTouch:withEvent:]  @ 0x000e99fc
// Cancels the touch for every other handler (a CCMenu item under the finger deselects) and keeps it for this layer.
void CCScrollLayer::cancelAndStoleTouch(ax::Touch* touch, ax::Event* event)
{
    ax::EventTouch cancel;
    cancel.setEventCode(ax::EventTouch::EventCode::CANCELLED);
    cancel.setTouches({touch});
    if (_touchListener)
        _touchListener->setEnabled(false);
    _eventDispatcher->dispatchEvent(&cancel);
    if (_touchListener)
        _touchListener->setEnabled(_touchEnabled);
    claimTouch(touch);
}

// PORT: -[CCScrollLayer ccTouchBegan:withEvent:]  @ 0x000e9a78
bool CCScrollLayer::ccTouchBegan(ax::Touch* touch, ax::Event* event)
{
    stopAllActions();
    _initialPositionY   = getPositionY();
    _movedSteps         = 0;
    const Vec2 location = touch->getLocation();
    _startSwipe         = _isHorizontal ? location.x : location.y;
    _state              = 0;
    return true;
}

// PORT: -[CCScrollLayer ccTouchMoved:withEvent:]  @ 0x000e9ba0
void CCScrollLayer::ccTouchMoved(ax::Touch* touch, ax::Event* event)
{
    const Vec2 location = touch->getLocation();
    _currentPoint       = location;
    const float delta   = (_isHorizontal ? location.x : location.y) - _startSwipe;

    if (_state != 1)
    {
        if (std::fabs(truncated(delta)) >= minimumTouchLengthToSlide())
        {
            _state      = 1;
            _startSwipe = _isHorizontal ? location.x : location.y;
            cancelAndStoleTouch(touch, event);
        }
    }

    if (_state == 1)
    {
        float x;
        if (_isHorizontal)
            x = truncated(static_cast<float>(1 - _currentScreen) * _scrollDistance + (location.x - _startSwipe));
        else
            x = 0.0f;
        // In horizontal mode the start value is an x coordinate, yet y is offset by it too; the original does so.
        float y = _initialPositionY + (location.y - _startSwipe);
        setPosition(Vec2(x, y));
        if (location.y - _startSwipe > 0.0f)
            _movedSteps++;
        float sampleY = y;
        if (_movedSteps > 0x15)
        {
            _movedSteps -= 0x15;
            Audio::shared().playEffect("DialogClick.wav");
            sampleY = location.y;
        }
        _registeredPoints.emplace_back(sampleY, _slideTimer);
        // Only the first two samples are kept: the third one is dropped again as soon as it is added.
        if (_registeredPoints.size() >= 3)
            _registeredPoints.pop_back();
    }
}

// PORT: -[CCScrollLayer ccTouchEnded:withEvent:]  @ 0x000e9f00
void CCScrollLayer::ccTouchEnded(ax::Touch* touch, ax::Event* event)
{
    const Vec2 location = touch->getLocation();
    float swipe;
    if (_isHorizontal)
        swipe = location.x - _startSwipe;
    else
        swipe = -(location.y - _startSwipe);
    swipe = truncated(swipe);

    if (swipe < -minimumTouchLengthToChangePage() && _currentScreen < _totalScreens)
    {
        moveToPage(_currentScreen + 1);
    }
    else if (swipe > minimumTouchLengthToChangePage() && _currentScreen - 1 >= 1)
    {
        moveToPage(_currentScreen - 1);
    }

    bool settle = true;
    if (_registeredPoints.size() >= 2)
    {
        const auto& second  = _registeredPoints[1];
        const auto& first   = _registeredPoints[0];
        const float elapsed = _slideTimer - first.second;
        if (!(static_cast<double>(elapsed) > kSlideTimeLimit))
        {
            // A quick flick: the layer keeps sliding by three times the sampled distance (plus 35 points of kick).
            float distance = second.first - first.first;
            if (distance > 0.0f)
                distance += 35.0f;
            else if (distance < 0.0f)
                distance += -35.0f;
            stopAllActions();
            auto* slide = Sequence::create(EaseOut::create(MoveBy::create(0.5f, Vec2(0.0f, distance * 3.0f)), 3.0f),
                                           CallFunc::create([this]() { fixPosition(); }), nullptr);
            slide->setTag(kSlideActionTag);
            runAction(slide);
            settle = false;
        }
    }
    if (settle)
        fixPosition();
    _registeredPoints.clear();
}

// PORT: -[CCScrollLayer fixPosition]  @ 0x000ea288
// Springs the layer back into the range it may rest in: a short list returns to the top, a long one stops
// between the top and (layer height + bottomY).
void CCScrollLayer::fixPosition()
{
    float y;
    if (_layerHeight < 320.0f)
    {
        stopAllActions();
        y = _topY;
    }
    else if (getPositionY() < _topY)
    {
        stopAllActions();
        y = _topY;
    }
    else if (getPositionY() - _layerHeight > _bottomY)
    {
        stopAllActions();
        y = _bottomY + _layerHeight;
    }
    else
    {
        return;
    }
    runAction(MoveTo::create(0.18f, Vec2(0.0f, y)));
}

// PORT: -[CCScrollLayer checkIfOutOfBoundsWhileSliding]  @ 0x000ea400
// While a flick is still sliding, a layer that has gone more than 80 points past either limit is pulled back.
void CCScrollLayer::checkIfOutOfBoundsWhileSliding()
{
    if (!getActionByTag(kSlideActionTag))
        return;
    const float y = getPositionY();
    if (y >= _topY + -80.0f && y - _layerHeight <= _bottomY + 80.0f)
        return;
    stopAllActions();
    runAction(Sequence::create(DelayTime::create(0.15f), CallFunc::create([this]() { fixPosition(); }), nullptr));
}

// PORT: -[CCScrollLayer getLayerHeight]  @ 0x000ea578
int CCScrollLayer::getLayerHeight()
{
    return static_cast<int>(_layerHeight);
}

// PORT: -[CCScrollLayer minimumTouchLengthToSlide]  @ 0x000ea5e0
float CCScrollLayer::minimumTouchLengthToSlide()
{
    return _minimumTouchLengthToSlide;
}

// PORT: -[CCScrollLayer setMinimumTouchLengthToSlide:]  @ 0x000ea5f4
void CCScrollLayer::setMinimumTouchLengthToSlide(float value)
{
    _minimumTouchLengthToSlide = value;
}

// PORT: -[CCScrollLayer minimumTouchLengthToChangePage]  @ 0x000ea60c
float CCScrollLayer::minimumTouchLengthToChangePage()
{
    return _minimumTouchLengthToChangePage;
}

// PORT: -[CCScrollLayer setMinimumTouchLengthToChangePage:]  @ 0x000ea620
void CCScrollLayer::setMinimumTouchLengthToChangePage(float value)
{
    _minimumTouchLengthToChangePage = value;
}

// PORT: -[CCScrollLayer totalScreens]  @ 0x000ea638
int CCScrollLayer::totalScreens()
{
    return _totalScreens;
}

// PORT: -[CCScrollLayer currentScreen]  @ 0x000ea64c
int CCScrollLayer::currentScreen()
{
    return _currentScreen;
}

// PORT: -[CCScrollLayer showPagesIndicator]  @ 0x000ea660
bool CCScrollLayer::showPagesIndicator()
{
    return _showPagesIndicator;
}

// PORT: -[CCScrollLayer setShowPagesIndicator:]  @ 0x000ea678
void CCScrollLayer::setShowPagesIndicator(bool value)
{
    _showPagesIndicator = value;
}

// PORT: -[CCScrollLayer isHorizontal]  @ 0x000ea690
bool CCScrollLayer::isHorizontal()
{
    return _isHorizontal;
}

}  // namespace mm
