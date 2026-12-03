#include "game/PROBattleAI.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
const ax::ValueMap& statsOf(const ax::ValueMap& monster)
{
    return asMap(at(monster, "Stats"));
}

int stat(const ax::ValueMap& monster, const char* key)
{
    return objc::intValue(at(statsOf(monster), key));
}

void setStat(ax::ValueMap& monster, const char* key, int value)
{
    monster["Stats"].asValueMap()[key] = ax::Value(value);
}

// Items the trainer still carries that have an effect of the given type, once per matching effect.
std::vector<std::string> trainerItemsWithEffect(const ax::ValueMap& localData, const char* effectType)
{
    std::vector<std::string> names;
    const ax::Value& items = at(localData, "Items");
    if (items.getType() != ax::Value::Type::VECTOR)
        return names;
    for (const ax::Value& entry : asList(items))
    {
        const ax::ValueMap& item = asMap(entry);
        if (objc::intValue(at(item, "Amount")) <= 0)
            continue;
        std::string name      = objc::str(at(item, "Name"));
        const ax::Value& data = at(GameData::sharedData()->itemsData(), name);
        if (data.getType() != ax::Value::Type::MAP)
            continue;
        const ax::Value& effects = at(asMap(data), "Effects");
        if (effects.getType() != ax::Value::Type::VECTOR)
            continue;
        for (const ax::Value& effect : asList(effects))
            if (objc::isEqualToString(at(asMap(effect), "Type"), effectType))
                names.push_back(name);
    }
    return names;
}

// Removes one of the named item from the item table, like the original (it never touched the trainer's own list).
std::string takeItem(const std::vector<std::string>& names)
{
    if (names.empty())
        return {};
    std::string name = names[randomUniform(static_cast<uint32_t>(names.size()))];
    // As in the original, the item is taken from the player's inventory (itemsData), not from the
    // trainer's list. No trainer in TrainerData.plist carries items, so the game never gets here.
    ax::ValueMap& item = GameData::sharedData()->itemsData()[name].asValueMap();
    item["Amount"]     = ax::Value(objc::intValue(item["Amount"]) - 1);
    return name;
}
}  // namespace

// PORT: -[PROBattleAI initWithType:andBattleInformation:andScene:]  @ 0x0010cc88
bool PROBattleAI::initWithTypeAndBattleInformationAndScene(int type0,
                                                           const ax::ValueMap& information1,
                                                           PROBattleScene* scene2)
{
    _PCUsedNonDamagingSkill = false;
    _monsterPartyIndex      = 0;
    _type                   = type0;
    _scene                  = scene2;
    _battleInformation      = information1;
    _localData.clear();
    checkForAIType();
    return true;
}

// PORT: -[PROBattleAI checkForAIType]
// PORT-AUTO
void PROBattleAI::checkForAIType()
{
    auto iVar1 = _type;
    if (iVar1 == 2)
    {
        this->loadEnemyData();
        return;
    }
    if (iVar1 == 1)
    {
        this->loadTrainerAI();
        return;
    }
    if (iVar1 == 0)
    {
        this->loadWildAI();
        return;
    }
    return;
}

// PORT: -[PROBattleAI checkForShinyWildMonster]  @ 0x0010cdbc
void PROBattleAI::checkForShinyWildMonster()
{
    if (!objc::isEqualToString(at(_battleInformation, "Shiny"), "YES"))
        return;
    ax::ValueMap& monster = _localData["MonsterInstanceData"].asValueMap();

    // Shiny monsters get 30% more of every stat; the current HP and EP are reset to the new maximum.
    const float factor = 1.3f;
    int maxHP          = static_cast<int>(static_cast<float>(stat(monster, "MAXHP")) * factor);
    int maxEP          = static_cast<int>(static_cast<float>(stat(monster, "MAXEP")) * factor);
    int atk            = static_cast<int>(static_cast<float>(stat(monster, "ATK")) * factor);
    int def            = static_cast<int>(static_cast<float>(stat(monster, "DEF")) * factor);
    int agi            = static_cast<int>(static_cast<float>(stat(monster, "AGI")) * factor);
    setStat(monster, "MAXHP", maxHP);
    setStat(monster, "HP", maxHP);
    setStat(monster, "MAXEP", maxEP);
    setStat(monster, "EP", maxEP);
    setStat(monster, "ATK", atk);
    setStat(monster, "DEF", def);
    setStat(monster, "AGI", agi);
}

// PORT: -[PROBattleAI loadWildAI]  @ 0x0010d124
void PROBattleAI::loadWildAI()
{
    _localData["MonsterInstanceData"] = ax::Value(GameData::sharedData()->temp_mob_data());
}

// PORT: -[PROBattleAI loadTrainerAI]  @ 0x0010d198
void PROBattleAI::loadTrainerAI()
{
    GameData* gd                  = GameData::sharedData();
    std::string trainer           = objc::str(at(_battleInformation, "TrainerName"));
    ax::ValueVector party         = gd->partyForTrainerNamed(trainer);
    const ax::Value& trainerEntry = at(gd->trainerData(), trainer);
    ax::ValueVector items;
    if (trainerEntry.getType() == ax::Value::Type::MAP)
    {
        const ax::Value& list = at(asMap(trainerEntry), "Items");
        if (list.getType() == ax::Value::Type::VECTOR)
        {
            // Each entry is "itemName,amount".
            for (const ax::Value& entry : asList(list))
            {
                std::string text = objc::str(entry);
                auto parts       = objc::componentsSeparatedByString(text, ",");
                ax::ValueMap item;
                item["Name"]   = parts.size() > 0 ? parts[0] : ax::Value();
                item["Amount"] = ax::Value(parts.size() > 1 ? objc::intValue(parts[1]) : 0);
                items.push_back(ax::Value(std::move(item)));
            }
        }
    }
    _localData["Party"] = ax::Value(std::move(party));
    _localData["Items"] = ax::Value(std::move(items));
}

// PORT: -[PROBattleAI loadEnemyData]  @ 0x0010d470
void PROBattleAI::loadEnemyData()
{
    // The opponent's party comes from the online match; it is copied so the battle can change it freely.
    const ax::Value& party = at(OnlineBattleManager::sharedManager()->enemyPlayerData(), "PlayerMobimon");
    _localData["Party"]    = party;
}

// PORT: -[PROBattleAI releaseLocalData]  @ 0x0010d528
void PROBattleAI::releaseLocalData()
{
    if (_type == 2 || _type == 1)
    {
        _localData.erase("Party");
        if (_type == 1)
            _localData.erase("Items");
    }
    else if (_type == 0)
    {
        _localData.erase("MonsterInstanceData");
    }
}

// PORT: -[PROBattleAI summonMonster:]  @ 0x0010d68c
void PROBattleAI::summonMonster(int monster0)
{
    if (_type == 0)
    {
        _scene->summonMonsterWithDataAndDirection(_localData["MonsterInstanceData"].asValueMap(), "Front");
        _PCUsedNonDamagingSkill = false;
        return;
    }
    _scene->summonMonsterWithDataAndDirection(_localData["Party"].asValueVector().at(0).asValueMap(), "Front");
    _PCUsedNonDamagingSkill = false;
}

// PORT: -[PROBattleAI thinkNextMove]  @ 0x0010d75c
void PROBattleAI::thinkNextMove()
{
    // The opponent in an online battle is a real player.
    if (_type == 2)
        return;
    ax::ValueMap& current = currentMicromon();
    std::vector<std::string> choices;
    choices.push_back("ATTACK");
    if (_type == 1)
    {
        if (lowHPForMonster(current))
        {
            if (trainerHasHealingItems())
                choices.push_back("HEALINGITEM");
            if (trainerPartyAliveMonsters() > 1)
            {
                if (!partyMicromonWithMoreHPThanCurrentOne().empty())
                    choices.push_back("REPLACEMONSTER");
            }
        }
        if (lowStaminaForMonster(current) && trainerHasStaminaItems())
            choices.push_back("STAMINAITEM");
    }
    executeMove(choices[randomUniform(static_cast<uint32_t>(choices.size()))]);
}

// PORT: -[PROBattleAI executeMove:]  @ 0x0010d968
void PROBattleAI::executeMove(const std::string& move0)
{
    if (move0 == "ATTACK")
    {
        _scene->executeSkillNamedFrom(randomUsableSkillName(), "Front");
    }
    else if (move0 == "HEALINGITEM")
    {
        _scene->executeItemNamedFrom(randomHealingItem(), "Front");
    }
    else if (move0 == "STAMINAITEM")
    {
        _scene->executeItemNamedFrom(randomStaminaItem(), "Front");
    }
    else if (move0 == "REPLACEMONSTER")
    {
        std::vector<int> candidates = partyMicromonWithMoreHPThanCurrentOne();
        if (candidates.empty())
            return;
        _monsterPartyIndex = candidates[randomUniform(static_cast<uint32_t>(candidates.size()))];
        _scene->replaceMonsterAtDirectionWithData(
            "Front", _localData["Party"].asValueVector().at(_monsterPartyIndex).asValueMap());
    }
}

// PORT: -[PROBattleAI currentMicromon]  @ 0x0010db34
ax::ValueMap& PROBattleAI::currentMicromon()
{
    // Online opponents are driven by the other player, so there is no monster to return for them.
    static ax::ValueMap none;
    if (_type == 1)
    {
        ax::ValueVector& party = _localData["Party"].asValueVector();
        if (_monsterPartyIndex < 0 || _monsterPartyIndex >= static_cast<int>(party.size()))
            return none;
        return party[_monsterPartyIndex].asValueMap();
    }
    if (_type == 0)
        return _localData["MonsterInstanceData"].asValueMap();
    none.clear();
    return none;
}

// PORT: -[PROBattleAI lowHPForMonster:]  @ 0x0010dbc0
bool PROBattleAI::lowHPForMonster(const ax::ValueMap& monster0)
{
    double maxHP = stat(monster0, "MAXHP");
    double hp    = stat(monster0, "HP");
    return static_cast<float>((100.0 / maxHP) * hp) <= 25.0;
}

// PORT: -[PROBattleAI lowStaminaForMonster:]  @ 0x0010dc70
bool PROBattleAI::lowStaminaForMonster(const ax::ValueMap& monster0)
{
    double maxEP = stat(monster0, "MAXEP");
    double ep    = stat(monster0, "EP");
    return static_cast<float>((100.0 / maxEP) * ep) <= 25.0;
}

// PORT: -[PROBattleAI trainerHasHealingItems]  @ 0x0010dd20
bool PROBattleAI::trainerHasHealingItems()
{
    return !trainerItemsWithEffect(_localData, "HEALHP").empty();
}

// PORT: -[PROBattleAI trainerHasStaminaItems]  @ 0x0010df40
bool PROBattleAI::trainerHasStaminaItems()
{
    return !trainerItemsWithEffect(_localData, "HEALSTAMINA").empty();
}

// PORT: -[PROBattleAI trainerPartyAliveMonsters]  @ 0x0010e160
int PROBattleAI::trainerPartyAliveMonsters()
{
    int alive = 0;
    for (const ax::Value& monster : asList(at(_localData, "Party")))
        if (stat(asMap(monster), "HP") > 0)
            alive++;
    return alive;
}

// PORT: -[PROBattleAI possibleSkillsForMonster:]  @ 0x0010e26c
ax::ValueVector PROBattleAI::possibleSkillsForMonster(const ax::ValueMap& monster0)
{
    ax::ValueVector skills;
    int ep = stat(monster0, "EP");
    for (const ax::Value& skill : asList(at(monster0, "Skills")))
    {
        const ax::Value& data = at(GameData::sharedData()->skillsData(), objc::str(skill));
        int cost              = data.getType() == ax::Value::Type::MAP ? objc::intValue(at(asMap(data), "EP")) : 0;
        if (cost <= ep)
            skills.push_back(skill);
    }
    return skills;
}

// PORT: -[PROBattleAI randomUsableSkillName]  @ 0x0010e404
std::string PROBattleAI::randomUsableSkillName()
{
    GameData* gd                = GameData::sharedData();
    const ax::ValueMap& current = currentMicromon();
    const ax::ValueVector& all  = asList(at(current, "Skills"));
    ax::ValueVector usable      = possibleSkillsForMonster(current);

    // After a skill that deals no damage, the AI doesn't use another one right away.
    const ax::ValueVector nonDamaging{ax::Value("HEAL"), ax::Value("STATUS"), ax::Value("BUFF"), ax::Value("DEBUFF")};
    if (_PCUsedNonDamagingSkill)
    {
        ax::ValueVector skipped = gd->skillsOfCategoriesInArray(nonDamaging, usable);
        for (const ax::Value& skill : skipped)
        {
            auto it = std::find(usable.begin(), usable.end(), skill);
            if (it != usable.end())
                usable.erase(it);
        }
    }
    // Out of stamina: fall back to the full list.
    if (usable.empty())
        usable = all;
    if (usable.empty())
        return {};
    std::string name = objc::str(usable[randomUniform(static_cast<uint32_t>(usable.size()))]);
    if (gd->isSkillOfACategoryIn(name, nonDamaging))
        _PCUsedNonDamagingSkill = true;
    return name;
}

// PORT: -[PROBattleAI randomHealingItem]  @ 0x0010e764
std::string PROBattleAI::randomHealingItem()
{
    return takeItem(trainerItemsWithEffect(_localData, "HEALHP"));
}

// PORT: -[PROBattleAI randomStaminaItem]  @ 0x0010eae0
std::string PROBattleAI::randomStaminaItem()
{
    return takeItem(trainerItemsWithEffect(_localData, "HEALSTAMINA"));
}

// PORT: -[PROBattleAI healParty]  @ 0x0010ee5c
void PROBattleAI::healParty()
{
    if (_type == 1)
    {
        // A trainer's party is written back with its current HP and EP, so nothing is healed.
        // The original does this too (it reads HP and EP, not MAXHP and MAXEP).
        for (ax::Value& monster : _localData["Party"].asValueVector())
        {
            ax::ValueMap& m = monster.asValueMap();
            int hp          = stat(m, "HP");
            int ep          = stat(m, "EP");
            setStat(m, "HP", hp);
            setStat(m, "EP", ep);
        }
    }
    else if (_type == 0)
    {
        ax::ValueMap& m = _localData["MonsterInstanceData"].asValueMap();
        int maxHP       = stat(m, "MAXHP");
        int maxEP       = stat(m, "MAXEP");
        setStat(m, "HP", maxHP);
        setStat(m, "EP", maxEP);
    }
}

// PORT: -[PROBattleAI partySize]  @ 0x0010f170
int PROBattleAI::partySize()
{
    if (_type == 0)
        return 1;
    if (_type == 1 || _type == 2)
        return objc::count(at(_localData, "Party"));
    return 0;
}

// PORT: -[PROBattleAI livingPartySize]  @ 0x0010f1d0
int PROBattleAI::livingPartySize()
{
    if (_type == 1 || _type == 2)
    {
        int alive = 0;
        for (const ax::Value& monster : asList(at(_localData, "Party")))
            if (stat(asMap(monster), "HP") > 0)
                alive++;
        return alive;
    }
    if (_type == 0)
        return stat(asMap(at(_localData, "MonsterInstanceData")), "HP") > 0 ? 1 : 0;
    return 0;
}

// PORT: -[PROBattleAI partyMicromonWithMoreHPThanCurrentOne]  @ 0x0010f35c
std::vector<int> PROBattleAI::partyMicromonWithMoreHPThanCurrentOne()
{
    std::vector<int> indices;
    const ax::ValueVector& party = asList(at(_localData, "Party"));
    if (party.size() > 1)
    {
        int currentHP = stat(currentMicromon(), "HP");
        for (size_t i = 0; i < party.size(); i++)
        {
            if (static_cast<int>(i) != _monsterPartyIndex && currentHP < stat(asMap(party[i]), "HP"))
                indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

// PORT: -[PROBattleAI currentMicromonDied]  @ 0x0010f4fc
void PROBattleAI::currentMicromonDied()
{
    if (livingPartySize() < 1)
        return;
    ax::ValueVector& party = _localData["Party"].asValueVector();
    std::vector<int> alive;
    for (size_t i = 0; i < party.size(); i++)
        if (stat(party[i].asValueMap(), "HP") > 0)
            alive.push_back(static_cast<int>(i));
    _monsterPartyIndex = alive[randomUniform(static_cast<uint32_t>(alive.size()))];
    _scene->replaceMonsterAtDirectionWithData("Front", party[_monsterPartyIndex].asValueMap());
}

// PORT: -[PROBattleAI getCurrentMonsterPartyIndex]
// PORT-AUTO
int PROBattleAI::getCurrentMonsterPartyIndex()
{
    return _monsterPartyIndex;
}

// PORT: -[PROBattleAI itemsWithPriceBelow:from:]  @ 0x0010f6e0
ax::ValueVector PROBattleAI::itemsWithPriceBelowFrom(int below0, const ax::ValueVector& from1)
{
    ax::ValueVector result;
    for (const ax::Value& item : from1)
    {
        const ax::Value& data = at(GameData::sharedData()->itemsData(), objc::str(item));
        int price             = data.getType() == ax::Value::Type::MAP ? objc::intValue(at(asMap(data), "Price")) : 0;
        if (price <= below0)
            result.push_back(item);
    }
    return result;
}

// PORT: -[PROBattleAI getBattleLoot]  @ 0x0010f830
ax::ValueVector PROBattleAI::getBattleLoot()
{
    // Each entry is [itemName, amount].
    ax::ValueVector loot;
    GameData* gd = GameData::sharedData();

    ax::ValueVector lootItems;
    for (const auto& kv : gd->itemsData())
        if (objc::isEqualToString(at(asMap(kv.second), "Category"), "Loot"))
            lootItems.push_back(ax::Value(kv.first));

    int levelSum = 0;
    int count    = 0;
    if (_type == 1)
    {
        for (const ax::Value& monster : asList(at(_localData, "Party")))
        {
            levelSum += stat(asMap(monster), "LEVEL");
            count++;
        }
    }
    else if (_type == 0)
    {
        levelSum += stat(asMap(at(_localData, "MonsterInstanceData")), "LEVEL");
        count++;
    }
    // The loot budget is twice the opposing levels plus a little luck, and 16% of the time there is none.
    int budget = count > 0 ? levelSum * 2 : 0;
    uint32_t a = randomUniform(0xffffffffu);
    uint32_t b = randomUniform(0xffffffffu);
    budget += static_cast<int>(a % 12);
    if (b % 100 < 16)
        budget = 0;

    while (budget > 0)
    {
        ax::ValueVector affordable = itemsWithPriceBelowFrom(budget, lootItems);
        if (affordable.empty())
            break;
        const ax::Value& pick = affordable[randomUniform(static_cast<uint32_t>(affordable.size()))];
        bool found            = false;
        for (ax::Value& entry : loot)
        {
            ax::ValueVector& pair = entry.asValueVector();
            if (objc::isEqualToString(pair[0], objc::str(pick)))
            {
                pair[1] = ax::Value(objc::intValue(pair[1]) + 1);
                found   = true;
                break;
            }
        }
        if (!found)
            loot.push_back(ax::Value(ax::ValueVector{pick, ax::Value(1)}));
        budget -= objc::intValue(at(asMap(at(gd->itemsData(), objc::str(pick))), "Price"));
    }
    return loot;
}

// PORT: -[PROBattleAI getParty]  @ 0x0010fd64
std::vector<ax::ValueMap*> PROBattleAI::getParty()
{
    // The scene and the buffers hold on to these dictionaries, so they point into the AI's own data.
    std::vector<ax::ValueMap*> party;
    if (_type == 1 || _type == 2)
    {
        for (ax::Value& monster : _localData["Party"].asValueVector())
            party.push_back(&monster.asValueMap());
    }
    else if (_type == 0)
    {
        party.push_back(&_localData["MonsterInstanceData"].asValueMap());
    }
    return party;
}

}  // namespace mm
