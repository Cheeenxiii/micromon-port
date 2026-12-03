#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ParticleObject : public ax::Layer
{
public:
    ParticleObject()           = default;
    ~ParticleObject() override = default;

    bool initWithFile(const std::string& file0);  // -[ParticleObject initWithFile:]
    void enable();                                // -[ParticleObject enable]
    void disable();                               // -[ParticleObject disable]
    void createEmitter();                         // -[ParticleObject createEmitter]

protected:
    std::string _file{};                        // 0xec
    bool _active{};                             // 0xf0
    ax::ParticleSystemQuad* _emitter{nullptr};  // 0xf4
};
}  // namespace mm
