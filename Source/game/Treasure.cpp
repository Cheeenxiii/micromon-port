#include "game/Treasure.h"

using namespace ax;

namespace mm
{
namespace
{
// Gold and diamonds are each split into kPieceCount float pieces (Treasure.h).
constexpr int kPieceCount = 10;
Treasure* s_sharedTreasure         = nullptr;

void startWith(float* pieces, int value)
{
    float v = (float)value / 10.0f;
    for (int i = 0; i < kPieceCount; ++i)
        pieces[i] = v;
}

int sumOf(const float* pieces)
{
    float sum = 0.0f;
    for (int i = 0; i < kPieceCount; ++i)
        sum = sum + pieces[i];
    return (int)sum;  // FPToFixed, round toward zero
}

void addTo(float* pieces, int value)
{
    float quarter = (float)value * 0.25f;
    for (int n = 0; n < 4; ++n)
    {
        uint32_t r = randomUniform(10);
        pieces[r]  = quarter + pieces[r];
    }
}
}  // namespace

// PORT: -[Treasure initWithGold:andDiamonds:]  @ 0x0012969c
bool Treasure::initWithGoldAndDiamonds(int gold0, int diamonds1)
{
    startWithGold(gold0);
    startWithDiamonds(diamonds1);
    return true;
}

// PORT: -[Treasure startWithGold:]  @ 0x001296fc
void Treasure::startWithGold(int gold0)
{
    startWith(_goldPieces, gold0);
}

// PORT: -[Treasure startWithDiamonds:]  @ 0x00129764
void Treasure::startWithDiamonds(int diamonds0)
{
    startWith(_diamondPieces, diamonds0);
}

// PORT: -[Treasure getGold]  @ 0x00129794
int Treasure::getGold()
{
    return sumOf(_goldPieces);
}

// PORT: -[Treasure getDiamonds]  @ 0x001297c4
int Treasure::getDiamonds()
{
    return sumOf(_diamondPieces);
}

// PORT: -[Treasure addGold:]  @ 0x001297f4
void Treasure::addGold(int gold0)
{
    addTo(_goldPieces, gold0);
}

// PORT: -[Treasure addDiamonds:]  @ 0x00129840
void Treasure::addDiamonds(int diamonds0)
{
    addTo(_diamondPieces, diamonds0);
}

// PORT: -[Treasure getGoldPieces]  @ 0x0012988c
std::vector<float> Treasure::getGoldPieces()
{
    return {std::begin(_goldPieces), std::end(_goldPieces)};
}

// PORT: -[Treasure getDiamondPieces]  @ 0x00129b24
std::vector<float> Treasure::getDiamondPieces()
{
    return {std::begin(_diamondPieces), std::end(_diamondPieces)};
}

// PORT: +[Treasure ready]  @ 0x0012972c
bool Treasure::ready()
{
    // The original scans the loaded dyld images for "MobileSubstrate" (jailbreak
    // detection). Never the case here.
    return false;
}

// PORT: +[Treasure arePricesOK]  @ 0x00129910
bool Treasure::arePricesOK()
{
    // The original checks that Cydia's path exists (jailbreak detection, the path is
    // stored reversed). Never the case here.
    return false;
}

// PORT: +[Treasure sharedTreasure]  @ 0x00129bd4
Treasure* Treasure::sharedTreasure()
{
    if (!s_sharedTreasure)
    {
        alloc();  // then [init] (plain NSObject init: pieces stay zero)
    }
    return s_sharedTreasure;
}

// PORT: +[Treasure alloc]  @ 0x00129cd4
ax::Object* Treasure::alloc()
{
    s_sharedTreasure = new Treasure();
    return s_sharedTreasure;
}

}  // namespace mm
