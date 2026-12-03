#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GameCharacter : public ax::Node
{
public:
    GameCharacter()           = default;
    ~GameCharacter() override = default;

    bool initWithFileAndDirection(const std::string& file0,
                                  const std::string& direction1);  // -[GameCharacter initWithFile:andDirection:]
    void changeDirection(const std::string& direction0);           // -[GameCharacter changeDirection:]
    void loadSprite();                                             // -[GameCharacter loadSprite]
    CharacterSprite* sprite() const { return _sprite; }            // PORT: -[GameCharacter sprite] (generated)
    void setSprite(CharacterSprite* v) { _sprite = v; }            // PORT: -[GameCharacter setSprite:] (generated)

protected:
    CharacterSprite* _sprite{nullptr};  // 0xe8
    std::string _file{};                // 0xec
    std::string _direction{};           // 0xf0
};
}  // namespace mm
