#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Player : public ax::Node
{
public:
    Player()           = default;
    ~Player() override = default;

    bool init() override;                                 // -[Player init]
    void loadSprite();                                    // -[Player loadSprite]
    void changeDirection(const std::string& direction0);  // -[Player changeDirection:]
    ax::Rect getFrontRect();                              // -[Player getFrontRect]
    std::string getOppositeDirection();                   // -[Player getOppositeDirection]
    void displayEmotion(const std::string& emotion0);     // -[Player displayEmotion:]
    void vehicleExplosion();                              // -[Player vehicleExplosion]
    void showGrassParticleWithIndex(int index0);          // -[Player showGrassParticleWithIndex:]
    void killSprite(ax::Object* sprite0);                 // -[Player killSprite:]
    void killGrassParticleSprite();                       // -[Player killGrassParticleSprite]
    SpriteCharacter* sprite() const { return _sprite; }   // PORT: -[Player sprite] (generated)
    void setSprite(SpriteCharacter* v) { _sprite = v; }   // PORT: -[Player setSprite:] (generated)
    bool rightFeet() const { return _rightFeet; }         // PORT: -[Player rightFeet] (generated)
    void setRightFeet(bool v) { _rightFeet = v; }         // PORT: -[Player setRightFeet:] (generated)
    float stamina() const { return _stamina; }            // PORT: -[Player stamina] (generated)
    void setStamina(float v) { _stamina = v; }            // PORT: -[Player setStamina:] (generated)

protected:
    SpriteCharacter* _sprite{nullptr};     // 0xe8
    bool _rightFeet{};                     // 0xec
    float _stamina{};                      // 0xf0
    ax::Node* _base{nullptr};              // 0xf4
    ax::Sprite* _particleSprite{nullptr};  // 0xf8
    bool _usingIPad{};                     // 0xfc
};
}  // namespace mm
