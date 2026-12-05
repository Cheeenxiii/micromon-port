#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Poseidon : public ax::Layer
{
public:
    Poseidon() = default;
    ~Poseidon() override;  // -[Poseidon dealloc]

    bool initWithWidthAndHeight(float width0, float height1);  // -[Poseidon initWithWidth:andHeight:]
    void loadCache();                                          // -[Poseidon loadCache]
    void unloadCache();                                        // -[Poseidon unloadCache]
    void loadBackground();                                     // -[Poseidon loadBackground]
    void loadInitialWaves();                                   // -[Poseidon loadInitialWaves]
    void resizeSpriteToWidthAndHeight(ax::Object* sprite0,
                                      float width1,
                                      float height2);  // -[Poseidon resizeSprite:toWidth:andHeight:]

protected:
    float _width{};                    // 0xec
    float _height{};                   // 0xf0
    ax::Sprite* _background{nullptr};  // 0xf4
};
}  // namespace mm
