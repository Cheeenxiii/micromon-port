#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class SplashScreen : public ax::Layer
{
public:
    SplashScreen()           = default;
    ~SplashScreen() override = default;

    bool init() override;       // -[SplashScreen init]
    void onEnter() override;    // -[SplashScreen onEnter]
    void sound();               // -[SplashScreen sound]
    void two();                 // -[SplashScreen two]
    void three();               // -[SplashScreen three]
    void four();                // -[SplashScreen four]
    static ax::Scene* scene();  // +[SplashScreen scene]

protected:
    ax::Sprite* _splash1{nullptr};  // 0xec
    ax::Sprite* _splash2{nullptr};  // 0xf0
};
}  // namespace mm
