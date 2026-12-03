#pragma once

#include "core/Compat.h"
#include "game/Forward.h"
#include "game/Event.h"

namespace mm
{
class EagleView : public ax::Node
{
public:
    EagleView()           = default;
    ~EagleView() override = default;

    bool initWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(
        const ax::ValueVector& rectangles0,
        int width1,
        int height2,
        const std::string& name3,
        const ax::Vector<Event*>& events4,
        const ax::ValueVector&
            entradas5);  // -[EagleView initWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]
    // The original overrides -draw (immediate-mode GL). Axmol draws the rectangles through a DrawNode child.
    void draw(ax::Renderer* renderer, const ax::Mat4& transform, uint32_t flags) override;  // -[EagleView draw]
    void drawForIPhone();                                      // the iPhone branch of -[EagleView draw]
    void drawForIPad();                                        // -[EagleView drawForIPad]
    ax::Vector<Event*>& getEvents();                           // -[EagleView getEvents]
    ax::Rect fixRect(const ax::Rect& rect0);                   // -[EagleView fixRect:]
    void disable();                                            // -[EagleView disable]
    void updateWithPlayerPosition(const ax::Vec2& position0);  // -[EagleView updateWithPlayerPosition:]
    void updateQuestSignals();                                 // -[EagleView updateQuestSignals]
    void checkForMapStatus();                                  // -[EagleView checkForMapStatus]
    bool hasMap() const { return _hasMap; }                    // PORT: -[EagleView hasMap] (generated)
    void setHasMap(bool v) { _hasMap = v; }                    // PORT: -[EagleView setHasMap:] (generated)

protected:
    OMap* _omap{nullptr};                // 0xe8
    ax::ValueVector _rectangles{};       // 0xec
    ax::Vector<Event*> _events;          // 0xf0
    ax::ValueVector _entradas{};         // 0xf4
    ax::Map<int, ax::Sprite*> _signals;  // 0xf8 (event uniqueID -> quest signal sprite)
    ax::DrawNode* _canvas{nullptr};      // Axmol: stands in for the ccDrawFilledRect calls
    std::string _mapName{};              // 0xfc
    ax::Vec2 _playerPosition{};          // 0x100
    int _mapWidth{};                     // 0x108
    int _mapHeight{};                    // 0x10c
    int _canvasWidth{};                  // 0x110
    int _canvasHeight{};                 // 0x114
    bool _enabled{};                     // 0x118
    bool _hasMap{};                      // 0x119
    bool _usingIPad{};                   // 0x11a
};
}  // namespace mm
