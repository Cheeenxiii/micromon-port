#pragma once
// Port of Game (CCLayer): the overworld.
//
// Ported so far: map loading, player sprite, 8-direction movement with the
// original speeds, collisions, camera. Events, NPCs, grass encounters,
// transfers, weather and the rest of Game's 393 methods come later.

#include "axmol.h"
#include "world/Collisions.h"

#include <string>

namespace mm
{
class OMap;
class SpriteCharacter;

class Game : public ax::Layer
{
public:
    static ax::Scene* scene();
    static Game* create();
    bool init() override;
    void update(float dt) override;

    // Loads a map by its MapPropertyData key and places the player at a tile
    // (original convention: 1-based, Y from the bottom) plus an offset in points.
    bool loadMap(const std::string& mapName, const ax::Vec2& tile, const ax::Vec2& extra,
                 const std::string& direction);

private:
    void checkJoystick(float dt);
    void updateCamera();
    ax::Rect playerCollisionRect(const ax::Vec2& pos) const;
    void toggleDebugOverlay();
    void drawDebugOverlay();

    ax::Node* _world               = nullptr;  // map + characters; moved by the camera
    OMap* _map                     = nullptr;
    ax::Node* _player              = nullptr;  // Player node (position = feet center)
    SpriteCharacter* _playerSprite = nullptr;
    Collisions _collisions;
    ax::DrawNode* _debug = nullptr;
    std::string _mapName;
};
}  // namespace mm
