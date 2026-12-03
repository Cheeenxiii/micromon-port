#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MapBanner : public ax::Layer
{
public:
    MapBanner()           = default;
    ~MapBanner() override = default;

    bool initWithFile(const std::string& file0);  // -[MapBanner initWithFile:]
    void loadSprite();                            // -[MapBanner loadSprite]
    ax::Sprite* getSprite();                      // -[MapBanner getSprite]
    void killSprite();                            // -[MapBanner killSprite]

protected:
    std::string _file{};              // 0xec
    ax::Sprite* _spriteNew{nullptr};  // 0xf0
    bool _usingIPad{};                // 0xf4
};
}  // namespace mm
