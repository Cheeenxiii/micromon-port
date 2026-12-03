#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ErrorScene : public ax::Layer
{
public:
    ErrorScene()           = default;
    ~ErrorScene() override = default;

    bool init() override;       // -[ErrorScene init]
    void finish();              // -[ErrorScene finish]
    static ax::Scene* scene();  // +[ErrorScene scene]

protected:
    // (no ivars)
};
}  // namespace mm
