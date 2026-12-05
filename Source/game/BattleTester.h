#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
// Developer overlay of the battle scene: a column of buttons that changes the test battle's settings.
class BattleTester : public ax::Layer
{
public:
    BattleTester()           = default;
    ~BattleTester() override = default;

    bool init() override;   // -[BattleTester init]
    void loadBackground();  // -[BattleTester loadBackground]
    void loadMenu();        // -[BattleTester loadMenu]
    void addButtonOfType(int type0,
                         const std::string& text1,
                         int tag2);            // -[BattleTester addButtonOfType:withText:andTag:]
    void buttonPressed(ax::Object* pressed0);  // -[BattleTester buttonPressed:]

protected:
    ax::Sprite* _background{nullptr};  // 0xec
    ax::Menu* _menu{nullptr};          // 0xf0
};
}  // namespace mm
