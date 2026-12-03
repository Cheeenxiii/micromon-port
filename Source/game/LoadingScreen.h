#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class LoadingScreen : public ax::Layer
{
public:
    LoadingScreen()           = default;
    ~LoadingScreen() override = default;

    bool init() override;       // -[LoadingScreen init]
    void onEnter() override;    // -[LoadingScreen onEnter]
    void startLoading();        // -[LoadingScreen startLoading]
    void loadBackground();      // -[LoadingScreen loadBackground]
    static ax::Scene* scene();  // +[LoadingScreen scene]

protected:
    // (no ivars)
};
}  // namespace mm
