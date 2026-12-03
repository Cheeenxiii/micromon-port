#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GameOver : public ax::Layer
{
public:
    GameOver()           = default;
    ~GameOver() override = default;

    bool init() override;  // -[GameOver init]
    void loadTap();        // -[GameOver loadTap]
    void loadSprite();     // -[GameOver loadSprite]
    void playMusic();      // -[GameOver playMusic]
    void allowTap();       // -[GameOver allowTap]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[GameOver ccTouchesEnded:withEvent:]
    static ax::Scene* scene();                        // +[GameOver scene]

protected:
    bool _tapAllowed{};  // 0xea
    bool _tapped{};      // 0xeb
};
}  // namespace mm
