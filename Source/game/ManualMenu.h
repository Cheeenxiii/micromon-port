#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ManualMenu : public ax::Layer
{
public:
    ManualMenu()           = default;
    ~ManualMenu() override = default;

    bool initWithType(int type0);              // -[ManualMenu initWithType:]
    void loadMenu();                           // -[ManualMenu loadMenu]
    void buttonPressed(ax::Object* pressed0);  // -[ManualMenu buttonPressed:]
    int getType();                             // -[ManualMenu getType]

protected:
    int _type{};               // 0xec
    ax::Menu* _menu{nullptr};  // 0xf0
    bool _usingIPad{};         // 0xf4
};
}  // namespace mm
