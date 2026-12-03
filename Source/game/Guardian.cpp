#include "game/Guardian.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
Guardian* s_sharedGuardian      = nullptr;

void setPieces(float* pieces, float* mirror, int count, int value, float divisor)
{
    float v = (float)value / divisor;
    for (int i = 0; i < count; ++i)
    {
        pieces[i] = -v;
        mirror[i] = v * -0.5f;
    }
}

void addPieces(float* pieces, float* mirror, int count, int value)
{
    float quarter = (float)((double)value * 0.25);
    double half   = (double)quarter * 0.5;
    for (int n = 0; n < 4; ++n)
    {
        uint32_t r = randomUniform(count);
        pieces[r]  = pieces[r] - quarter;
        mirror[r]  = (float)((double)mirror[r] - half);
    }
}

// Shared body of analyzeGoldAndCorrectIt / analyzeDiamondsAndCorrectThem.
// Returns true when a correction must be recorded.
bool analyzePieces(const float* pieces, const float* mirror, int count, int have, const char* what)
{
    bool inconsistent = false;
    float total       = 0.0f;
    for (int i = 0; i < count; ++i)
    {
        float piece  = pieces[i];
        float twice  = mirror[i] * -2.0f;
        float negp   = -piece;
        float diff   = std::fabs(negp - twice);
        if (20.0f < diff)
        {
            AXLOGD("Guardian inconsistency: {} piece number {} ({}) differs from its mirror ({}), difference of {}", what,
                   i, negp, twice, diff);
            inconsistent = true;
        }
        total = total - piece;
    }
    float haveF = (float)have;
    if (total < haveF)
    {
        int diff = (int)(haveF - total);
        if (diff < 0)
            diff = -diff;
        if (100 < diff)
        {
            AXLOGD("Guardian inconsistency: player has {} {} and the expected is {} (difference: {})", have, what,
                   (int)total, diff);
            return true;
        }
    }
    return inconsistent;
}
}  // namespace

// PORT: -[Guardian init]  @ 0x0000cff0
bool Guardian::init()
{
    if (!ax::Layer::init())
        return false;
    for (int i = 0; i < 10; ++i)
    {
        _goldPieces[i]       = 0;
        _mirrorGoldPieces[i] = 0;
    }
    return true;
}

// PORT: -[Guardian update]  @ 0x0000d04c
void Guardian::update()
{
    GameData::sharedData()->guardianActivated();
}

// PORT: -[Guardian setGold:]  @ 0x0000d080
void Guardian::setGold(int gold0)
{
    setPieces(_goldPieces, _mirrorGoldPieces, 10, gold0, 10.0f);
}

// PORT: -[Guardian addGold:]  @ 0x0000d0d8
void Guardian::addGold(int gold0)
{
    addPieces(_goldPieces, _mirrorGoldPieces, 10, gold0);
}

// PORT: -[Guardian setDiamonds:]  @ 0x0000d164
void Guardian::setDiamonds(int diamonds0)
{
    setPieces(_diamondPieces, _mirrorDiamondPieces, 20, diamonds0, 20.0f);
}

// PORT: -[Guardian addDiamonds:]  @ 0x0000d1bc
void Guardian::addDiamonds(int diamonds0)
{
    addPieces(_diamondPieces, _mirrorDiamondPieces, 20, diamonds0);
}

// PORT: -[Guardian analyzePartyStatsAndCorrectThem:]  @ 0x0000d248
void Guardian::analyzePartyStatsAndCorrectThem(bool them0)
{
    static const char* const stats[7] = {"MAXHP", "HP", "MAXEP", "EP", "ATK", "DEF", "AGI"};

    auto& playerData = GameData::sharedData()->playerData();
    auto it          = playerData.find("PlayerMobimon");
    if (it == playerData.end())
        return;
    ValueVector& party = it->second.asValueVector();
    if (party.empty())
        return;

    bool corrected = false;
    for (size_t idx = 0; idx < party.size(); ++idx)
    {
        ValueMap& micromon  = party[idx].asValueMap();
        std::string name    = at(micromon, "Name").asString();
        ValueMap& mstats    = micromon["Stats"].asValueMap();
        int level           = at(mstats, "LEVEL").asInt();
        int growth          = at(mstats, "GROWTH").asInt();

        if (99 < level)
        {
            AXLOGD("Guardian inconsistency: Micromon level higher than 99.");
            if (them0)
            {
                level            = 99;
                mstats["LEVEL"]  = Value(99);
                corrected        = true;
            }
        }
        if (10 < growth)
        {
            AXLOGD("Guardian inconsistency: Micromon growth higher than 10.");
            if (them0)
            {
                growth           = 10;
                mstats["GROWTH"] = Value(10);
                corrected        = true;
            }
        }

        ValueMap expected  = GameData::sharedData()->generateDataForMicromonWithLevelAndGrowthRate(name, level, growth);
        const ValueMap& es = asMap(at(expected, "Stats"));
        for (int s = 0; s < 7; ++s)
        {
            int have = at(mstats, stats[s]).asInt();
            int want = at(es, stats[s]).asInt();
            if (want < have)
            {
                AXLOGD("Guardian inconsistency: Micromon stat {} ({}) is higher than the expected ({}).", stats[s],
                       have, want);
                if (them0)
                {
                    mstats[stats[s]] = Value(want);
                    corrected        = true;
                }
            }
        }

        int nextExp         = at(mstats, "NEXTEXP").asInt();
        int exp             = at(mstats, "EXP").asInt();
        int expectedNextExp = at(es, "NEXTEXP").asInt();
        if (nextExp < expectedNextExp - 10 || expectedNextExp + 10 < nextExp)
        {
            AXLOGD("Guardian inconsistency: Micromon next EXP ({}) is different from the expected ({})", nextExp,
                   expectedNextExp);
            if (them0)
            {
                mstats["NEXTEXP"] = Value(expectedNextExp);
                corrected         = true;
                nextExp           = expectedNextExp;
            }
        }
        if (nextExp + 10 < exp)
        {
            AXLOGD("Guardian inconsistency: Micromon EXP ({}) is higher than the next EXP ({})", exp, nextExp);
            if (them0)
            {
                mstats["EXP"] = Value(nextExp - 5);
                corrected     = true;
            }
        }
    }
    if (corrected)
        addCorrecti0n();
}

// PORT: -[Guardian analyzeGoldAndCorrectIt:]  @ 0x0000d6f0
void Guardian::analyzeGoldAndCorrectIt(bool it0)
{
    int gold = GameData::sharedData()->gold();
    if (analyzePieces(_goldPieces, _mirrorGoldPieces, 10, gold, "gold"))
        addCorrecti0n();
}

// PORT: -[Guardian analyzeDiamondsAndCorrectThem:]  @ 0x0000d868
void Guardian::analyzeDiamondsAndCorrectThem(bool them0)
{
    int diamonds = GameData::sharedData()->diamonds();
    if (analyzePieces(_diamondPieces, _mirrorDiamondPieces, 20, diamonds, "diamonds"))
        addCorrecti0n();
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
    if (!s_sharedGuardian)
    {
        Guardian* g = static_cast<Guardian*>(alloc());
        g->init();
    }
    return s_sharedGuardian;  // lives for the whole run, like the ObjC singleton
}

// PORT: +[Guardian alloc]  @ 0x0000db14
ax::Object* Guardian::alloc()
{
    s_sharedGuardian = new Guardian();
    return s_sharedGuardian;
}

}  // namespace mm
