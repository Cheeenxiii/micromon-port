#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlineCircleBarSprite : public ax::Sprite
{
public:
    OnlineCircleBarSprite()           = default;
    ~OnlineCircleBarSprite() override = default;

    bool init() override;  // -[OnlineCircleBarSprite init]
    bool initWithFile(std::string_view filename) override;
    void draw(ax::Renderer* renderer,
              const ax::Mat4& transform,
              uint32_t flags) override;     // -[OnlineCircleBarSprite draw]
    int fill() const { return _fill; }      // PORT: -[OnlineCircleBarSprite fill] (generated)
    void setFill(int v) { _fill = v; }      // PORT: -[OnlineCircleBarSprite setFill:] (generated)
    int radius() const { return _radius; }  // PORT: -[OnlineCircleBarSprite radius] (generated)
    void setRadius(int v) { _radius = v; }  // PORT: -[OnlineCircleBarSprite setRadius:] (generated)

protected:
    bool _usingIPad{};  // 0x1b0
    int _fill{};        // 0x1b4
    int _radius{};      // 0x1b8

    void setUpBar();
    ax::DrawNode* _pie{nullptr};
};
}  // namespace mm
