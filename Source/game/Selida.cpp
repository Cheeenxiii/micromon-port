#include "game/Selida.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Selida initWithData:]
// PORT-AUTO
bool Selida::initWithData(const ax::ValueMap& data0)
{
    if (!ax::Layer::init())
        return false;
    {
        this->loadBackground();
        this->loadMicromonWithData(data0);
        this->loadNameWithData(data0);
        this->loadTypeWithData(data0);
        this->loadLevelWithData(data0);
        this->loadHPWithData(data0);
        this->loadStaminaWithData(data0);
        this->loadMovePoolWithData(data0);
        this->loadStatsWithData(data0);
        this->loadExperienceWithData(data0);
    }
    return true;
}

// PORT: -[Selida loadBackground]  @ 0x00148894
void Selida::loadBackground()
{
    TODO_PORT();
}

// PORT: -[Selida loadMicromonWithData:]  @ 0x0014890c
void Selida::loadMicromonWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadNameWithData:]  @ 0x00148a08
void Selida::loadNameWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadTypeWithData:]  @ 0x00148a94
void Selida::loadTypeWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadLevelWithData:]  @ 0x00148b6c
void Selida::loadLevelWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadHPWithData:]  @ 0x00148c48
void Selida::loadHPWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadStaminaWithData:]  @ 0x00148d50
void Selida::loadStaminaWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadMovePoolWithData:]  @ 0x00148e58
void Selida::loadMovePoolWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadStatsWithData:]  @ 0x00148fa4
void Selida::loadStatsWithData(const ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[Selida loadExperienceWithData:]
// PORT-AUTO
void Selida::loadExperienceWithData(const ax::ValueMap& data0)
{
    return;
}

// PORT: -[Selida labelWithString:andFont:andSize:atPosition:]  @ 0x00149264
std::string Selida::labelWithStringAndFontAndSizeAtPosition(const std::string& string0,
                                                            ax::Object* font1,
                                                            float size2,
                                                            const ax::Vec2& position3)
{
    TODO_PORT();
    return {};
}

}  // namespace mm
