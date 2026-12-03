#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class RetryBattle : public ax::Layer
{
public:
    RetryBattle()           = default;
    ~RetryBattle() override = default;

    bool init() override;       // -[RetryBattle init]
    void doRetry();             // -[RetryBattle doRetry]
    void doTitle();             // -[RetryBattle doTitle]
    void yesTitle();            // -[RetryBattle yesTitle]
    void noTitle();             // -[RetryBattle noTitle]
    static ax::Scene* scene();  // +[RetryBattle scene]

protected:
    ax::Menu* _menu{nullptr};            // 0xec
    ax::MenuItemImage* _retry{nullptr};  // 0xf0
    ax::MenuItemImage* _title{nullptr};  // 0xf4
    ax::Sprite* _warning{nullptr};       // 0xf8
    ax::Menu* _warningMenu{nullptr};     // 0xfc
};
}  // namespace mm
