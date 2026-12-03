#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattleIntro : public ax::Layer
{
public:
    PROBattleIntro()           = default;
    ~PROBattleIntro() override = default;

    bool initWithType(int type0);        // -[PROBattleIntro initWithType:]
    void start();                        // -[PROBattleIntro start]
    void finish();                       // -[PROBattleIntro finish]
    void blink();                        // -[PROBattleIntro blink]
    void killSprite(ax::Node* sprite0);  // -[PROBattleIntro killSprite:]

protected:
    int _introType{};              // 0xec
    ax::Sprite* _bg{nullptr};      // 0xf0
    ax::Sprite* _msg{nullptr};     // 0xf4
    ax::Sprite* _top{nullptr};     // 0xf8
    ax::Sprite* _bottom{nullptr};  // 0xfc
    bool _usingIPad{};             // 0x100
};
}  // namespace mm
