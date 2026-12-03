#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Foam : public ax::Node
{
public:
    Foam()           = default;
    ~Foam() override = default;

    bool initWithName(const std::string& name0);  // -[Foam initWithName:]
    void onEnter() override;                      // -[Foam onEnter]
    void appear();                                // -[Foam appear]
    void disappear();                             // -[Foam disappear]
    bool top() const { return _top; }             // PORT: -[Foam top] (generated)
    void setTop(bool v) { _top = v; }             // PORT: -[Foam setTop:] (generated)

protected:
    ax::Sprite* _sprite{nullptr};  // 0xe8
    std::string _name{};           // 0xec
    float _speed{};                // 0xf0
    bool _top{};                   // 0xf4
};
}  // namespace mm
