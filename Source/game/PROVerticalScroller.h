#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROVerticalScroller : public ax::Layer
{
public:
    PROVerticalScroller()           = default;
    ~PROVerticalScroller() override = default;

    bool init() override;  // -[PROVerticalScroller init]
    void loadGraphicsWithBarAndButtonAndCursor(
        const std::string& bar0,
        const std::string& button1,
        const std::string& cursor2);  // -[PROVerticalScroller loadGraphicsWithBar:andButton:andCursor:]
    void loadDataWithHeightAndElementsAndIndex(
        float height0,
        int elements1,
        int index2);                                 // -[PROVerticalScroller loadDataWithHeight:andElements:andIndex:]
    void drawBarWithFile(const std::string& file0);  // -[PROVerticalScroller drawBarWithFile:]
    void drawCursorWithFile(const std::string& file0);  // -[PROVerticalScroller drawCursorWithFile:]
    void drawMenuWithFile(const std::string& file0);    // -[PROVerticalScroller drawMenuWithFile:]
    void buttonPressed(ax::Object* pressed0);           // -[PROVerticalScroller buttonPressed:]
    void resizeCursor();                                // -[PROVerticalScroller resizeCursor]
    void positionCursor();                              // -[PROVerticalScroller positionCursor]
    void cleanGraphics();                               // -[PROVerticalScroller cleanGraphics]
    void activate();                                    // -[PROVerticalScroller activate]
    void deactivate();                                  // -[PROVerticalScroller deactivate]
    int index() const { return _index; }                // PORT: -[PROVerticalScroller index] (generated)
    void setIndex(int v) { _index = v; }                // PORT: -[PROVerticalScroller setIndex:] (generated)
    ax::Menu* menu() const { return _menu; }            // PORT: -[PROVerticalScroller menu] (generated)
    void setMenu(ax::Menu* v) { _menu = v; }            // PORT: -[PROVerticalScroller setMenu:] (generated)

protected:
    ax::Menu* _menu{nullptr};      // 0xec
    ax::Sprite* _bar{nullptr};     // 0xf0
    ax::Sprite* _cursor{nullptr};  // 0xf4
    int _index{};                  // 0xf8
    int _elements{};               // 0xfc
    float _step{};                 // 0x100
    bool _usingIPad{};             // 0x104
};
}  // namespace mm
