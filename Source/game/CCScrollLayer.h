#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
// The game's modified copy of the cocos2d CCScrollLayer extension. It pages through its child layers
// horizontally or scrolls one tall layer vertically with a short momentum slide.
class CCScrollLayer : public ax::Layer
{
public:
    CCScrollLayer() = default;
    ~CCScrollLayer() override;

    // -[CCScrollLayer initWithLayers:widthOffset:]
    bool initWithLayersWidthOffset(const std::vector<ax::Node*>& layers, int widthOffset);
    // -[CCScrollLayer initWithLayers:heightOffset:andBottomY:]
    bool initWithLayersHeightOffsetAndBottomY(const std::vector<ax::Node*>& layers, int heightOffset, float bottomY);
    // +[CCScrollLayer nodeWithLayers:widthOffset:]
    static CCScrollLayer* nodeWithLayersWidthOffset(const std::vector<ax::Node*>& layers, int widthOffset);
    // +[CCScrollLayer nodeWithLayers:heightOffset:]
    static CCScrollLayer* nodeWithLayersHeightOffset(const std::vector<ax::Node*>& layers, int heightOffset);

    void updateSlideTimer();  // -[CCScrollLayer updateSlideTimer]
    void onEnter() override;  // -[CCScrollLayer onEnter]
    void onExit() override;
    void registerWithTouchDispatcher();  // -[CCScrollLayer registerWithTouchDispatcher]
    void visit(ax::Renderer* renderer,
               const ax::Mat4& parentTransform,
               uint32_t parentFlags) override;                     // -[CCScrollLayer visit]
    void moveToPage(int page);                                     // -[CCScrollLayer moveToPage:]
    void claimTouch(ax::Touch* touch);                             // -[CCScrollLayer claimTouch:]
    void cancelAndStoleTouch(ax::Touch* touch, ax::Event* event);  // -[CCScrollLayer cancelAndStoleTouch:withEvent:]
    bool ccTouchBegan(ax::Touch* touch, ax::Event* event);         // -[CCScrollLayer ccTouchBegan:withEvent:]
    void ccTouchMoved(ax::Touch* touch, ax::Event* event);         // -[CCScrollLayer ccTouchMoved:withEvent:]
    void ccTouchEnded(ax::Touch* touch, ax::Event* event);         // -[CCScrollLayer ccTouchEnded:withEvent:]
    void fixPosition();                                            // -[CCScrollLayer fixPosition]
    void checkIfOutOfBoundsWhileSliding();                         // -[CCScrollLayer checkIfOutOfBoundsWhileSliding]
    int getLayerHeight();                                          // -[CCScrollLayer getLayerHeight]

    float minimumTouchLengthToSlide();                    // -[CCScrollLayer minimumTouchLengthToSlide]
    void setMinimumTouchLengthToSlide(float value);       // -[CCScrollLayer setMinimumTouchLengthToSlide:]
    float minimumTouchLengthToChangePage();               // -[CCScrollLayer minimumTouchLengthToChangePage]
    void setMinimumTouchLengthToChangePage(float value);  // -[CCScrollLayer setMinimumTouchLengthToChangePage:]
    int totalScreens();                                   // -[CCScrollLayer totalScreens]
    int currentScreen();                                  // -[CCScrollLayer currentScreen]
    bool showPagesIndicator();                            // -[CCScrollLayer showPagesIndicator]
    void setShowPagesIndicator(bool value);               // -[CCScrollLayer setShowPagesIndicator:]
    bool isHorizontal();                                  // -[CCScrollLayer isHorizontal]

    // CCLayer's isTouchEnabled property: while off, the layer is not registered with the touch dispatcher.
    void setIsTouchEnabled(bool enabled);

protected:
    float _scrollDistance{0.0f};                  // 0xec
    int _currentScreen{0};                        // 0xf0
    int _totalScreens{0};                         // 0xf4
    float _startSwipe{0.0f};                      // 0xf8
    float _minimumTouchLengthToSlide{0.0f};       // 0xfc
    float _minimumTouchLengthToChangePage{0.0f};  // 0x100
    bool _showPagesIndicator{false};              // 0x104
    int _state{0};                                // 0x108
    bool _isHorizontal{false};                    // 0x10c
    float _initialPositionY{0.0f};                // 0x110
    float _topY{0.0f};                            // 0x114
    float _bottomY{0.0f};                         // 0x118
    float _layerHeight{0.0f};                     // 0x11c
    int _movedSteps{0};                           // 0x120
    // (y, slideTimer) of the first touch-move samples of the current swipe.
    std::vector<std::pair<float, float>> _registeredPoints;  // 0x124
    ax::Vec2 _currentPoint;                                  // 0x128
    float _slideTimer{0.0f};                                 // 0x130

    bool _touchEnabled{false};
    ax::EventListenerTouchOneByOne* _touchListener{nullptr};
    ax::DrawNode* _pageDots{nullptr};
};
}  // namespace mm
