#include "game/WeatherLayer.h"

using namespace ax;

namespace mm
{
// PORT: -[WeatherLayer init]  @ 0x000b9600
bool WeatherLayer::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[WeatherLayer setWeather:]  @ 0x000b9658
void WeatherLayer::setWeather(ax::Object* weather0)
{
    TODO_PORT();
}

}  // namespace mm
