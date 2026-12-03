#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Reboot : public ax::Layer
{
public:
    Reboot()           = default;
    ~Reboot() override = default;

    bool init() override;  // -[Reboot init]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& touches,
                                 ax::Event* event);  // -[Reboot ccTouchesEnded:withEvent:]
    void doStuff();                                  // -[Reboot doStuff]
    void finish();                                   // -[Reboot finish]
    void allowTap();                                 // -[Reboot allowTap]
    void sound();                                    // -[Reboot sound]
    void change();                                   // -[Reboot change]
    static ax::Scene* scene();                       // +[Reboot scene]

protected:
    ax::Sprite* _blueBG{nullptr};  // 0xec
    ax::Sprite* _redBG{nullptr};   // 0xf0
    ax::Sprite* _zero{nullptr};    // 0xf4
    ax::Sprite* _one{nullptr};     // 0xf8
    ax::Sprite* _two{nullptr};     // 0xfc
    bool _tapAllowed{};            // 0x100
};
}  // namespace mm
