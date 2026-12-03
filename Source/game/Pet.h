#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Pet : public ax::Node
{
public:
    Pet()           = default;
    ~Pet() override = default;

    bool initWithFile(const std::string& file0);                              // -[Pet initWithFile:]
    void loadPetWithFile(const std::string& file0);                           // -[Pet loadPetWithFile:]
    void changedFile(const std::string& file0);                               // -[Pet changedFile:]
    void executeMoveWithDistance(const std::string& move0, float distance1);  // -[Pet executeMove:withDistance:]
    void playSound();                                                         // -[Pet playSound]
    void removeBubble(ax::Node* bubble0);                                     // -[Pet removeBubble:]
    SpriteCharacter* sprite() const { return _sprite; }                       // PORT: -[Pet sprite] (generated)
    void setSprite(SpriteCharacter* v) { _sprite = v; }                       // PORT: -[Pet setSprite:] (generated)

protected:
    SpriteCharacter* _sprite{nullptr};  // 0xe8
    std::string _savedFile{};           // 0xec
};
}  // namespace mm
