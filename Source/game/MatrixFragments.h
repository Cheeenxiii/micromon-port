#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MatrixFragments : public ax::Layer
{
public:
    MatrixFragments() = default;
    ~MatrixFragments() override { unloadCache(); }  // -[MatrixFragments dealloc]

    bool init() override;                       // -[MatrixFragments init]
    void loadCache();                           // -[MatrixFragments loadCache]
    void unloadCache();                         // -[MatrixFragments unloadCache]
    void spawnRandomFragment();                 // -[MatrixFragments spawnRandomFragment]
    void spawnFragmentAt(const ax::Vec2& at0);  // -[MatrixFragments spawnFragmentAt:]
    void killSprite(ax::Node* sprite0);         // -[MatrixFragments killSprite:]

protected:
    ax::SpriteBatchNode* _batch{nullptr};  // 0xec
    int _width{};                          // 0xf0
    int _height{};                         // 0xf4
};
}  // namespace mm
