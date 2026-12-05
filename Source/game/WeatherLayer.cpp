#include "game/WeatherLayer.h"
#include "core/ObjC.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[WeatherLayer init]  @ 0x000b9600
bool WeatherLayer::init()
{
    if (!Layer::init())
        return false;
    _name    = "";
    _emitter = nullptr;
    return true;
}

// PORT: -[WeatherLayer setWeather:]  @ 0x000b9658
void WeatherLayer::setWeather(const std::string& weather0)
{
    if (_name == weather0)
        return;
    _name = weather0;
    GameData::sharedData()->setWeatherName(_name);
    if (_emitter && _emitter->getParent() == this)
    {
        removeChild(_emitter, true);
        _emitter->release();
        _emitter = nullptr;
    }
    // Each weather names its particle file in the weather data; "NONE" means a clear sky.
    const std::string file = objc::str(at(asMap(at(GameData::sharedData()->weatherData(), _name)), "Emitter"));
    if (file == "NONE")
        return;
    _emitter = ParticleSystemQuad::create(file);
    if (!_emitter)
        return;
    addChild(_emitter, 0);
    _emitter->retain();
}

}  // namespace mm
