#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CircleBarSprite : public ax::Sprite
{
public:
    CircleBarSprite()           = default;
    ~CircleBarSprite() override = default;

    bool init() override;  // -[CircleBarSprite init]
    bool initWithFile(std::string_view filename) override;
    void draw(ax::Renderer* renderer, const ax::Mat4& transform, uint32_t flags) override;  // -[CircleBarSprite draw]
    int fill() const { return _fill; }      // PORT: -[CircleBarSprite fill] (generated)
    void setFill(int v) { _fill = v; }      // PORT: -[CircleBarSprite setFill:] (generated)
    int radius() const { return _radius; }  // PORT: -[CircleBarSprite radius] (generated)
    void setRadius(int v) { _radius = v; }  // PORT: -[CircleBarSprite setRadius:] (generated)

protected:
    int _fill{};        // 0x1b0
    int _radius{};      // 0x1b4
    bool _usingIPad{};  // 0x1b8

    void setUpBar();
    ax::DrawNode* _pie{nullptr};
};
}  // namespace mm
