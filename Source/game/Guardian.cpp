#include "game/Guardian.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[Guardian init]  @ 0x0000cff0
bool Guardian::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[Guardian update]  @ 0x0000d04c
void Guardian::update()
{
    TODO_PORT();
}

// PORT: -[Guardian setGold:]  @ 0x0000d080
void Guardian::setGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[Guardian addGold:]  @ 0x0000d0d8
void Guardian::addGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[Guardian setDiamonds:]  @ 0x0000d164
void Guardian::setDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[Guardian addDiamonds:]  @ 0x0000d1bc
void Guardian::addDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[Guardian analyzePartyStatsAndCorrectThem:]  @ 0x0000d248
void Guardian::analyzePartyStatsAndCorrectThem(bool them0)
{
    TODO_PORT();
}

// PORT: -[Guardian analyzeGoldAndCorrectIt:]  @ 0x0000d6f0
void Guardian::analyzeGoldAndCorrectIt(bool it0)
{
    TODO_PORT();
}

// PORT: -[Guardian analyzeDiamondsAndCorrectThem:]  @ 0x0000d868
void Guardian::analyzeDiamondsAndCorrectThem(bool them0)
{
    TODO_PORT();
}

// PORT: -[Guardian addCorrecti0n]
// PORT-AUTO: tools/codegen/transpile.py (review)
void Guardian::addCorrecti0n()
{
  auto IVar1 = GameData::sharedData();
  (IVar1)->addCorrection();
  return;
}

// PORT: +[Guardian sharedGuardian]  @ 0x0000da14
Guardian* Guardian::sharedGuardian()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[Guardian alloc]  @ 0x0000db14
ax::Object* Guardian::alloc()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
