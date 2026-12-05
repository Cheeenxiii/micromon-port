#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WeatherLayer : public ax::Layer
{
public:
    WeatherLayer()           = default;
    ~WeatherLayer() override = default;

    bool init() override;                          // -[WeatherLayer init]
    void setWeather(const std::string& weather0);  // -[WeatherLayer setWeather:]

protected:
    std::string _name{};                        // 0xec
    ax::ParticleSystemQuad* _emitter{nullptr};  // 0xf0
};
}  // namespace mm
