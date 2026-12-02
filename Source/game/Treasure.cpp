#include "game/Treasure.h"

using namespace ax;

namespace mm
{
// PORT: -[Treasure initWithGold:andDiamonds:]  @ 0x0012969c
bool Treasure::initWithGoldAndDiamonds(int gold0, int diamonds1)
{
    TODO_PORT(); return {};
}

// PORT: -[Treasure startWithGold:]  @ 0x001296fc
void Treasure::startWithGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[Treasure startWithDiamonds:]  @ 0x00129764
void Treasure::startWithDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[Treasure getGold]  @ 0x00129794
int Treasure::getGold()
{
    TODO_PORT(); return {};
}

// PORT: -[Treasure getDiamonds]  @ 0x001297c4
int Treasure::getDiamonds()
{
    TODO_PORT(); return {};
}

// PORT: -[Treasure addGold:]  @ 0x001297f4
void Treasure::addGold(int gold0)
{
    TODO_PORT();
}

// PORT: -[Treasure addDiamonds:]  @ 0x00129840
void Treasure::addDiamonds(int diamonds0)
{
    TODO_PORT();
}

// PORT: -[Treasure getGoldPieces]  @ 0x0012988c
ax::Object* Treasure::getGoldPieces()
{
    TODO_PORT(); return nullptr;
}

// PORT: -[Treasure getDiamondPieces]  @ 0x00129b24
ax::Object* Treasure::getDiamondPieces()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[Treasure ready]  @ 0x0012972c
bool Treasure::ready()
{
    TODO_PORT(); return {};
}

// PORT: +[Treasure arePricesOK]  @ 0x00129910
bool Treasure::arePricesOK()
{
    TODO_PORT(); return {};
}

// PORT: +[Treasure sharedTreasure]  @ 0x00129bd4
ax::Object* Treasure::sharedTreasure()
{
    TODO_PORT(); return nullptr;
}

// PORT: +[Treasure alloc]  @ 0x00129cd4
ax::Object* Treasure::alloc()
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
