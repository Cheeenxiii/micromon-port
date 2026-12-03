#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class HitRock : public ax::Layer
{
public:
    HitRock()           = default;
    ~HitRock() override = default;

    bool initWithGameScene(Game* scene0);  // -[HitRock initWithGameScene:]
    void loadButton();                     // -[HitRock loadButton]
    void buttonPressed();                  // -[HitRock buttonPressed]

protected:
    Game* _scene{nullptr};                // 0xec
    ax::MenuItemImage* _button{nullptr};  // 0xf0
    ax::Sprite* _arrow{nullptr};          // 0xf4
    int _counter{};                       // 0xf8
};
}  // namespace mm
