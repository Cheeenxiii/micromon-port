#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class DigitalFloor : public ax::Layer
{
public:
    DigitalFloor()           = default;
    ~DigitalFloor() override = default;

    bool init() override;                                 // -[DigitalFloor init]
    void flipStatic();                                    // -[DigitalFloor flipStatic]
    void showStatic();                                    // -[DigitalFloor showStatic]
    void hideStatic();                                    // -[DigitalFloor hideStatic]
    void loadBackground();                                // -[DigitalFloor loadBackground]
    void spawnTriangles();                                // -[DigitalFloor spawnTriangles]
    void spawnTriangleAt(const ax::Vec2& at0);            // -[DigitalFloor spawnTriangleAt:]
    void refreshActionsForTriangle(ax::Node* triangle0);  // -[DigitalFloor refreshActionsForTriangle:]
    void loadCache();                                     // -[DigitalFloor loadCache]
    void unloadCache();                                   // -[DigitalFloor unloadCache]

protected:
    ax::SpriteBatchNode* _batch{nullptr};  // 0xec
    ax::Sprite* _staticScreen{nullptr};    // 0xf0
    bool _usingIPad{};                     // 0xf4
};
}  // namespace mm
