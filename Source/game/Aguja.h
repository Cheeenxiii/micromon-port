#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Aguja : public ax::Node
{
public:
    Aguja()           = default;
    ~Aguja() override = default;

    bool initWithSpriteAndAxisAndID(const std::string& file,
                                    const std::string& axis,
                                    int id);                   // -[Aguja initWithSprite:andAxis:andID:]
    void setAnchor();                                          // -[Aguja setAnchor]
    void rise();                                               // -[Aguja rise]
    void lower();                                              // -[Aguja lower]
    void setAbove();                                           // -[Aguja setAbove]
    void setBelow();                                           // -[Aguja setBelow]
    void stopMoving();                                         // -[Aguja stopMoving]
    void updateWithPlayerPosition(const ax::Vec2& position0);  // -[Aguja updateWithPlayerPosition:]
    ax::Sprite* sprite() const { return _sprite; }             // PORT: -[Aguja sprite] (generated)
    void setSprite(ax::Sprite* v) { _sprite = v; }             // PORT: -[Aguja setSprite:] (generated)
    int number() const { return _number; }                     // PORT: -[Aguja number] (generated)
    void setNumber(int v) { _number = v; }                     // PORT: -[Aguja setNumber:] (generated)
    bool lifted() const { return _lifted; }                    // PORT: -[Aguja lifted] (generated)
    void setLifted(bool v) { _lifted = v; }                    // PORT: -[Aguja setLifted:] (generated)
    bool moving() const { return _moving; }                    // PORT: -[Aguja moving] (generated)
    void setMoving(bool v) { _moving = v; }                    // PORT: -[Aguja setMoving:] (generated)
    std::string& myAxis() { return _myAxis; }                  // PORT: -[Aguja myAxis] (generated)
    const std::string& myAxis() const { return _myAxis; }
    void setMyAxis(const std::string& v) { _myAxis = v; }  // PORT: -[Aguja setMyAxis:] (generated)

protected:
    ax::Sprite* _sprite{nullptr};  // 0xe8
    bool _right{};                 // 0xec
    bool _lifted{};                // 0xed
    bool _moving{};                // 0xee
    std::string _myPos{};          // 0xf0
    int _number{};                 // 0xf4
    bool _firstTime{};             // 0xf8
    std::string _myAxis{};         // 0xfc
};
}  // namespace mm
