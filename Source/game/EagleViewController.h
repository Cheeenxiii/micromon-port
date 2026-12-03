#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class EagleViewController : public ax::Layer
{
public:
    EagleViewController()           = default;
    ~EagleViewController() override = default;

    bool init() override;  // -[EagleViewController init]
    void loadButton();     // -[EagleViewController loadButton]
    void loadArrow();      // -[EagleViewController loadArrow]
    void loadMapWithRectanglesAndMapWidthAndMapHeightAndMapNameAndEventsAndEntradas(
        const ax::ValueVector& rectangles0,
        int width1,
        int height2,
        const std::string& name3,
        const ax::Vector<Event*>& events4,
        const ax::ValueVector&
            entradas5);          // -[EagleViewController
                                 // loadMapWithRectangles:andMapWidth:andMapHeight:andMapName:andEvents:andEntradas:]
    void loadPixel();            // -[EagleViewController loadPixel]
    void loadRemoveButton();     // -[EagleViewController loadRemoveButton]
    void loadNoDataSprite();     // -[EagleViewController loadNoDataSprite]
    void buttonPressed();        // -[EagleViewController buttonPressed]
    void removeButtonPressed();  // -[EagleViewController removeButtonPressed]
    void buttonFinishedExpanding();                        // -[EagleViewController buttonFinishedExpanding]
    void recoverExpandedButton();                          // -[EagleViewController recoverExpandedButton]
    void allowOpen();                                      // -[EagleViewController allowOpen]
    void displayBorder();                                  // -[EagleViewController displayBorder]
    void displayMap();                                     // -[EagleViewController displayMap]
    void hideMap();                                        // -[EagleViewController hideMap]
    void hideBorder();                                     // -[EagleViewController hideBorder]
    void removeNodeFromParent(ax::Node* node0);            // -[EagleViewController removeNodeFromParent:]
    void setPixelBlack();                                  // -[EagleViewController setPixelBlack]
    void setPixelWhite();                                  // -[EagleViewController setPixelWhite]
    EagleView* map() const { return _map; }                // PORT: -[EagleViewController map] (generated)
    void setMap(EagleView* v) { _map = v; }                // PORT: -[EagleViewController setMap:] (generated)
    ax::MenuItemImage* button() const { return _button; }  // PORT: -[EagleViewController button] (generated)
    void setButton(ax::MenuItemImage* v) { _button = v; }  // PORT: -[EagleViewController setButton:] (generated)

protected:
    EagleView* _map{nullptr};                   // 0xec
    ax::MenuItemImage* _button{nullptr};        // 0xf0
    ax::MenuItemImage* _removeButton{nullptr};  // 0xf4
    ax::Sprite* _arrow{nullptr};                // 0xf8
    ax::Sprite* _pixel{nullptr};                // 0xfc
    ax::Sprite* _border{nullptr};               // 0x100
    ax::Sprite* _noDataSprite{nullptr};         // 0x104
    bool _canOpen{};                            // 0x108
    ax::Vec2 _originalArrowPosition{};          // 0x10c
    bool _fastOpen{};                           // 0x114
};
}  // namespace mm
