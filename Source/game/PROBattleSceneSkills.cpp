#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

#include <cmath>

using namespace ax;

// PROBattleScene methods: Skills (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
const ax::Color3B kTextWhite(255, 255, 255);
// ccc3 bytes 0x1e, 0xff, 0x96: the green of healing numbers.
const ax::Color3B kTextHeal(30, 255, 150);
// Critical hits show their damage in red.
const ax::Color3B kTextCritical(255, 0, 0);

const ax::ValueMap& skillDataFor(const std::string& skill)
{
    return asMap(at(GameData::sharedData()->skillsData(), skill));
}

const ax::ValueMap& statsIn(const ax::ValueMap& monster)
{
    return asMap(at(monster, "Stats"));
}

int statIntOf(const ax::ValueMap& monster, const std::string& key)
{
    return objc::intValue(at(statsIn(monster), key));
}

float statFloatOf(const ax::ValueMap& monster, const std::string& key)
{
    return objc::floatValue(at(statsIn(monster), key));
}

// [[monster objectForKey:@"Stats"] setObject:... forKey:...] on the shared party entry.
void setStatOf(ax::ValueMap& monster, const std::string& key, int value)
{
    ax::Value& stats = monster["Stats"];
    if (stats.getType() != ax::Value::Type::MAP)
        stats = ax::Value(ax::ValueMap());
    stats.asValueMap()[key] = ax::Value(value);
}

// Whether the monster's "Effects" list holds a status named `name` (the terrain bonus).
bool hasEffectEntryNamed(const ax::ValueMap& monster, const std::string& name)
{
    const ax::Value& effects = at(monster, "Effects");
    if (effects.getType() != ax::Value::Type::VECTOR)
        return false;
    for (const ax::Value& effect : effects.asValueVector())
        if (objc::str(at(asMap(effect), "Name")) == name)
            return true;
    return false;
}

std::string passiveOf(PROBattleMonster* monster)
{
    return monster ? lowercase(monster->getPassiveSkill()) : std::string();
}

bool monsterHasEffect(PROBattleMonster* monster, const std::string& effect)
{
    return monster && monster->hasStatusEffect(effect);
}

void setShownIfAny(ax::Node* node, bool shown)
{
    if (node)
        node->setVisible(shown);
}

// [[AnimationEngine alloc] initWithType:andTarget:], placed and started after `delay`.
void spawnAnimationEngine(ax::Node* parent, int type, int target, const ax::Vec2* position, float delay)
{
    auto* fx = mm::create<AnimationEngine>([&](AnimationEngine* o) { return o->initWithTypeAndTarget(type, target); });
    if (!fx)
        return;
    if (position)
        fx->setPosition(*position);
    parent->addChild(fx, 500);
    fx->schedule([fx](float) { fx->start(); }, delay, "start");
}

std::string otherSide(const std::string& direction)
{
    return direction == "Front" ? "Back" : "Front";
}
}  // namespace

// PORT: -[PROBattleScene applyTerrainElementOnMonster:]  @ 0x000f682c
void PROBattleScene::applyTerrainElementOnMonster(const std::string& monster0)
{
    PROBattleMonster* monster = monsterForDirection(monster0);
    if (!monster)
        return;
    // A monster fighting on the terrain of its own element gets the terrain bonus ("Normal" gives none).
    const std::string terrain = objc::str(at(_battleInformation, "TerrainElement"));
    if (objc::str(at(monster->getCoreData(), "Element")) != terrain || terrain == "Normal")
        monster->removeStatusEffectNamed("TerrainUp");
    else
        monster->receiveStatusEffectWithDuration("TerrainUp", 9999999);

    if (passiveOf(monster) == "regen code")
        monster->receiveStatusEffectWithDuration("RegenCode", 999999);
}

// PORT: -[PROBattleScene executeSkillNamed:from:]  @ 0x000f6a28
void PROBattleScene::executeSkillNamedFrom(const std::string& named0, const std::string& from1)
{
    GameData::sharedData()->setNumberOfHitEffects(1);
    const ax::Value& skill = at(GameData::sharedData()->skillsData(), named0);
    if (skill.getType() == ax::Value::Type::MAP)
    {
        const ax::ValueMap& data = skill.asValueMap();
        if (data.find("Strikes") != data.end())
            GameData::sharedData()->setNumberOfHitEffects(objc::intValue(at(data, "Strikes")));
    }
    removeOnlineTimer();
    if (!multiplayerBattle() || isMultiplayerHost())
    {
        executeSkillNamedFromWithPrecalculatedData(named0, from1, ax::ValueMap());
        return;
    }
    // The guest only asks the host to run the skill; sides are named from the receiver's point of view.
    ax::ValueMap message;
    message["Type"]  = ax::Value("ExecuteSkillWithoutPrecalculatedData");
    message["Skill"] = ax::Value(named0);
    message["Whom"]  = ax::Value(lowercase(from1) == "back" ? "Front" : "Back");
    OnlineBattleManager::sharedManager()->sendMessage(message);
}

// PORT: -[PROBattleScene executeSkillNamed:from:withPrecalculatedData:]  @ 0x000f6c60
void PROBattleScene::executeSkillNamedFromWithPrecalculatedData(const std::string& named0,
                                                                const std::string& from1,
                                                                const ax::ValueMap& data2)
{
    // A nil dictionary in the original; the host always sends a filled one.
    const bool precalculated = !data2.empty();

    if (_backMonster)
        _backMonster->toggleTurnRing(false);
    if (_frontMonster)
        _frontMonster->toggleTurnRing(false);
    if (_backStatus)
        _backStatus->stopMoving();
    if (_frontStatus)
        _frontStatus->stopMoving();
    _lastAttackDumb     = false;
    _lastAttackCritical = false;
    _lastAttackMissed   = false;

    const ax::ValueMap& skill    = skillDataFor(named0);
    const std::string targetKind = lowercase(objc::str(at(skill, "Target")));
    // Which way the skill's animation faces: towards the other side for enemy skills.
    int animationTarget = 0;
    if (targetKind == "enemy")
        animationTarget = from1 == "Front" ? 0 : 1;
    else if (targetKind == "self")
        animationTarget = from1 == "Front" ? 1 : 0;

    PROBattleMonster* user = monsterForDirection(from1);
    bool canAttack         = false;
    bool tired             = false;
    if (!precalculated)
    {
        if (monsterHasEffect(user, "Sleep") || monsterHasEffect(user, "Freeze") || monsterHasEffect(user, "Paralyze") ||
            monsterHasEffect(user, "Confusion"))
            randomUniform(100);  // drawn and never used by the original
        else
            canAttack = true;
        tired = monsterHasEffect(user, "Tired");
    }
    else
    {
        canAttack       = objc::boolValue(at(data2, "CanAttack"));
        _lastAttackDumb = objc::boolValue(at(data2, "LastAttackDumb"));
    }

    float turnDelay = 0.7f;  // seconds until the turn passes
    float jumpDelay = 0.0f;  // extra time taken by the jump towards the enemy
    bool attacked   = false;

    if (canAttack && !tired)
    {
        const int staminaCost      = objc::intValue(at(skill, "EP"));
        const ax::Value& jumpValue = at(skill, "Jump");
        const bool jump            = jumpValue.isNull() ? true : objc::boolValue(jumpValue);
        const float side           = _usingIPad ? 300.0f : 150.0f;
        const float rise           = _usingIPad ? 200.0f : 100.0f;
        const float hop            = _usingIPad ? 50.0f : 25.0f;
        const float landing        = _usingIPad ? 80.0f : 40.0f;
        turnDelay                  = 1.3f;
        if (from1 == "Back")
        {
            _backMonster->reduceStaminaBy(staminaCost);
            _currentBackStaminaConsumed += staminaCost;
            _backStatus->loadWithData(_backMonster->getInstanceData());
            loadStaminaBar();
            _tempInfo["InterpretSkillUser"]   = ax::Value("Back");
            _tempInfo["InterpretSkillTarget"] = ax::Value("Front");
            _tempInfo["InterpretSkillName"]   = ax::Value(named0);
            PROBattleMonster* monster         = _backMonster;
            if (jump)
            {
                monster->runAction(ax::Sequence::create(
                    ax::DelayTime::create(0.42f), ax::JumpBy::create(0.42f, Vec2(side, rise), hop, 2),
                    ax::DelayTime::create(0.2f), ax::CallFunc::create([monster] { monster->playAttackAnimation(); }),
                    ax::DelayTime::create(1.0f), ax::JumpBy::create(0.3f, Vec2(-side, -rise), landing, 1), nullptr));
                zoom(0);
                jumpDelay = 0.42f;
            }
            else
            {
                monster->schedule([monster](float) { monster->playAttackAnimation(); }, 0.4f, "playAttackAnimation");
                zoom(0);
            }
        }
        else if (from1 == "Front")
        {
            _frontMonster->reduceStaminaBy(staminaCost);
            _frontStatus->loadWithData(_frontMonster->getInstanceData());
            _tempInfo["InterpretSkillUser"]   = ax::Value("Front");
            _tempInfo["InterpretSkillTarget"] = ax::Value("Back");
            _tempInfo["InterpretSkillName"]   = ax::Value(named0);
            PROBattleMonster* monster         = _frontMonster;
            if (jump)
            {
                monster->runAction(ax::Sequence::create(
                    ax::DelayTime::create(0.42f), ax::JumpBy::create(0.52f, Vec2(-side, -rise), hop, 2),
                    ax::DelayTime::create(0.2f), ax::CallFunc::create([monster] { monster->playAttackAnimation(); }),
                    ax::DelayTime::create(1.0f), ax::JumpBy::create(0.3f, Vec2(side, rise), landing, 1), nullptr));
                zoom(0);
                turnDelay = 2.1f;
                jumpDelay = 0.42f;
            }
            else
            {
                monster->schedule([monster](float) { monster->playAttackAnimation(); }, 0.4f, "playAttackAnimation");
                zoom(0);
            }
        }

        // Dumb attack and drunk fist hit their own user 31% of the time.
        if (!precalculated)
        {
            const std::string lowered = lowercase(named0);
            if ((lowered == "dumb attack" || lowered == "drunk fist") && randomUniform(100) <= 30)
                _lastAttackDumb = true;
        }

        if (!multiplayerBattle() || isMultiplayerHost())
            schedule([this](float) { interpretSkill(); }, jumpDelay + 1.0f, "interpretSkill");
        attacked = true;
    }
    else
    {
        // The monster cannot act: say why.
        const Vec2 base        = getBasePositionForDirection(from1);
        const Vec2 textAt      = base;
        const int target       = from1 == "Front" ? 0 : 1;
        const std::string nick = objc::str(at(getMonsterInstanceDataForDirection(from1), "Nickname"));
        const char* label      = nullptr;
        const char* commentary = nullptr;
        int animation          = 0;
        if (monsterHasEffect(user, "Sleep"))
        {
            label      = "SLEEPING!!";
            animation  = 0x2e;
            commentary = "%@ is sleeping!";
        }
        else if (monsterHasEffect(user, "Freeze"))
        {
            label      = "FROZEN!!";
            animation  = 0x4c;
            commentary = "%@ is frozen!";
        }
        else if (monsterHasEffect(user, "Paralyze"))
        {
            label      = "PARALYZED!!";
            animation  = 0x4e;
            commentary = "%@ is paralyzed!";
        }
        else if (monsterHasEffect(user, "Confusion"))
        {
            label      = "CONFUSED!!";
            animation  = 0x4d;
            commentary = "%@ is confused!";
        }
        if (label)
        {
            spawnTextAtWithStringWithColorAndSize(textAt, label, kTextWhite, 24.0f);
            spawnAnimationEngine(_base, animation, target, &base, 0.2f);
            loadCommentaryWithText(nsformat(commentary, nick));
        }
        else if (monsterHasEffect(user, "Tired"))
        {
            spawnTextAtWithStringWithColorAndSize(textAt, "TIRED!!", kTextWhite, 42.0f);
            loadCommentaryWithText(nsformat("%@ is too tired!", nick));
        }
    }

    const std::string userName = objc::str(at(getMonsterInstanceDataForDirection(from1), "Name"));
    if (attacked)
    {
        loadCommentaryWithText(nsformat("%@ used %@!", userName, named0));
        const int coded = objc::intValue(at(skill, "CodedAnimation"));
        bool generic    = false;
        if (coded == 0x27 && !GameData::sharedData()->ultraLowQualityMode())
        {
            // Healing skills: the user glows and the other side flashes.
            if (PROBattleMonster* m = monsterForDirection(from1))
                m->schedule([m](float) { m->doHealEffectAnimation(); }, 0.01f, "doHealEffectAnimation");
            if (PROBattleMonster* m = monsterForDirection(otherSide(from1)))
                m->schedule([m](float) { m->doHitEffectAnimation(); }, 1.15f, "doHitEffectAnimation");
        }
        else if (coded == 0x43)
        {
            Audio::shared().playEffect("Wind4.wav");
            if (PROBattleMonster* m = monsterForDirection(from1))
                m->mirageAnimation();
        }
        else if (coded == 0x44)
        {
            Audio::shared().playEffect("Wind4.wav");
            if (PROBattleMonster* m = monsterForDirection(from1))
                m->multiMirageAnimation();
        }
        else if (coded == 0x4a)
        {
            Audio::shared().playEffect("QuakeStereo.wav");
            Audio::shared().playEffect("Quake.wav");
            Audio::shared().playEffect("Explosion1.wav");
            if (PROBattleMonster* m = monsterForDirection(otherSide(from1)))
                m->earthquakeAnimation();
        }
        else if (coded == 0x4f)
        {
            if (PROBattleMonster* m = monsterForDirection(from1))
                m->burnAnimation();
        }
        else
            generic = true;

        if (generic)
        {
            // A dumb attack turns the animation back on its user.
            const int target = _lastAttackDumb ? -animationTarget : animationTarget;
            auto* fx         = mm::create<AnimationEngine>(
                [&](AnimationEngine* o) { return o->initWithTypeAndTarget(coded, target); });
            if (fx)
            {
                if (targetKind == "enemy")
                {
                    fx->setPosition(getBasePositionForDirection(_lastAttackDumb ? from1 : otherSide(from1)));
                    if (multiplayerBattle() && !isMultiplayerHost() && _lastAttackDumb)
                        fx->setPosition(getBasePositionForDirection(from1));
                }
                else if (targetKind == "self")
                    fx->setPosition(getBasePositionForDirection(from1));
                _base->addChild(fx, 500);
                fx->schedule([fx](float) { fx->start(); }, static_cast<float>(static_cast<double>(jumpDelay) + 0.85),
                             "start");
            }
            if (coded == 0x3e)
            {
                if (PROBattleMonster* m = monsterForDirection(otherSide(from1)))
                    m->schedule([m](float) { m->doSlamHitAnimation(); }, 1.3f, "doSlamHitAnimation");
            }
        }
    }

    // A guest waiting for the host's numbers does not pass the turn on its own.
    if (!(multiplayerBattle() && !isMultiplayerHost() && !precalculated))
    {
        const double delay          = static_cast<double>(turnDelay);
        const double extra          = static_cast<double>(jumpDelay);
        PROBattleTurnManager* turns = _turnManager;
        turns->schedule([turns](float) { turns->spendTurn(); }, static_cast<float>(extra + (delay + 0.4)), "spendTurn");
        schedule([this](float) { executeTurn(); }, static_cast<float>(extra + (delay + 0.5)), "executeTurn");
    }

    setShownIfAny(_captureBase, false);
    setShownIfAny(_captureButton, false);
    setShownIfAny(_battleMenu, false);
    setShownIfAny(_staminaLabel, false);
    setShownIfAny(_staminaBarBackground, false);
    setShownIfAny(_staminaBar, false);

    if (multiplayerBattle() && isMultiplayerHost())
    {
        ax::ValueMap precalculatedData;
        precalculatedData["CanAttack"]      = ax::Value(canAttack);
        precalculatedData["LastAttackDumb"] = ax::Value(_lastAttackDumb);
        setTempPrecalculatedData(precalculatedData);
        ax::ValueMap message;
        message["Type"]              = ax::Value("ExecuteSkill");
        message["Skill"]             = ax::Value(named0);
        message["Whom"]              = ax::Value(lowercase(from1) == "back" ? "Front" : "Back");
        message["PrecalculatedData"] = ax::Value(precalculatedData);
        OnlineBattleManager::sharedManager()->sendMessage(message);
    }
}

// PORT: -[PROBattleScene interpretSkill]  @ 0x000f98f8
void PROBattleScene::interpretSkill()
{
    unschedule("interpretSkill");
    interpretSkillFromToCalled(objc::str(at(_tempInfo, "InterpretSkillUser")),
                               objc::str(at(_tempInfo, "InterpretSkillTarget")),
                               objc::str(at(_tempInfo, "InterpretSkillName")));
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:]  @ 0x000f9994
void PROBattleScene::interpretSkillFromToCalled(const std::string& from0,
                                                const std::string& to1,
                                                const std::string& called2)
{
    interpretSkillFromToCalledWithPrecalculatedData(from0, to1, called2, ax::ValueMap());
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:withPrecalculatedData:]  @ 0x000f99b8
void PROBattleScene::interpretSkillFromToCalledWithPrecalculatedData(const std::string& from0,
                                                                     const std::string& to1,
                                                                     const std::string& called2,
                                                                     const ax::ValueMap& data3)
{
    // A nil dictionary in the original; the host always sends a filled one.
    const bool precalculated = !data3.empty();
    if (_multiplayerBattle)
        removeOnlineTimer();

    const std::string skill       = lowercase(called2);
    const ax::ValueMap& skillData = skillDataFor(called2);
    const bool hostOrAlone        = !multiplayerBattle() || isMultiplayerHost();
    auto targetsEnemy             = [&] { return objc::str(at(skillData, "Target")) == "Enemy"; };
    auto bufferOn                 = [&](const std::string& buffer, const std::string& direction) {
        return _buffers->bufferExistsForMicromon(buffer, getMonsterInstanceDataForDirection(direction));
    };
    auto dataOf = [&](const std::string& direction) -> ax::ValueMap& {
        return getMonsterInstanceDataForDirection(direction);
    };
    auto baseOf               = [&](const std::string& direction) { return getBasePositionForDirection(direction); };
    auto passive              = [&](const std::string& direction) { return passiveOf(monsterForDirection(direction)); };
    auto hasMoreThanOneTurnOf = [&](const std::string& direction, const std::string& effect) {
        PROBattleMonster* m = monsterForDirection(direction);
        return m && m->hasStatusEffectWithMoreDurationThan(effect, 1);
    };
    auto receive = [&](const std::string& direction, const std::string& effect, int turns) {
        if (PROBattleMonster* m = monsterForDirection(direction))
            m->receiveStatusEffectWithDuration(effect, turns);
    };
    auto playHit = [&](const std::string& direction) {
        if (PROBattleMonster* m = monsterForDirection(direction))
            m->playAnimationWithName("Hit");
    };
    auto healText = [&](const std::string& direction, int amount) {
        spawnTextAtWithStringWithColorAndSize(baseOf(direction), nsformat("+%d", amount), kTextHeal, 45.0f);
    };

    // ---- Hit chance ----
    int hitChance = objc::intValue(at(skillData, "Accuracy"));
    if (skill != "mega slash")
    {
        if (skill == "sharpshooter")
            hitChance = 100;
        else if (bufferOn("multimirage", to1))
        {
            if (targetsEnemy())
                hitChance -= 30;
        }
        else if (bufferOn("mirage", to1))
        {
            if (targetsEnemy())
                hitChance -= 20;
        }
        else if (bufferOn("smokescreen", from0) && targetsEnemy())
            hitChance -= 20;
    }
    if (bufferOn("fighterflight", from0) && targetsEnemy())
        hitChance -= 10;
    if (bufferOn("dirt", from0) && targetsEnemy())
        hitChance -= 30;

    const int attack = objc::intValue(at(skillData, "Attack"));
    int damage       = getDamageTakenWithAttackerDataSkillDataAndDefenderData(dataOf(from0), skillData, dataOf(to1));
    if (skill == "laser")
    {
        // A sixth of the target's maximum HP, rounded up.
        const double maxHP = static_cast<double>(statIntOf(dataOf(to1), "MAXHP"));
        damage             = static_cast<int>(std::ceil(static_cast<float>(maxHP / 6.0)));
    }
    else if (skill == "instant kill" && statIntOf(dataOf(to1), "LEVEL") <= 15)
    {
        damage    = static_cast<int>(static_cast<double>(statIntOf(dataOf(to1), "MAXHP")) * 0.9);
        hitChance = 70;
    }
    if (skill == "focus attack")
    {
        // 6% to 10% of the target's maximum HP on top of the damage.
        const uint32_t roll = randomUniform(5);
        const int maxHP     = statIntOf(dataOf(to1), "MAXHP");
        const float share   = static_cast<float>(static_cast<double>(static_cast<int>(roll + 1)) / 100.0 + 0.05);
        damage              = static_cast<int>(static_cast<float>(damage) + share * static_cast<float>(maxHP));
    }
    if (_tutorial)
        hitChance = 100;
    if (passive(to1) == "swift step" && hitChance < 100)
        hitChance = skill == "sharpshooter" ? 100 : hitChance - 5;

    // The number is drawn even when the host already decided the hit.
    const int draw = static_cast<int>(randomUniform(100));
    int roll       = draw;
    if (!precalculated)
    {
        if (multiplayerBattle() && isMultiplayerHost())
        {
            ax::ValueMap& temp                  = tempPrecalculatedData();
            temp["RandomHitChance"]             = ax::Value(roll);
            temp["LastAttackCritical"]          = ax::Value(_lastAttackCritical);
            temp["LastAttackElementEfficiency"] = ax::Value(_lastAttackElementEfficiency);
            temp["LastAttackDumb"]              = ax::Value(_lastAttackDumb);
        }
    }
    else
    {
        roll                         = objc::intValue(at(data3, "RandomHitChance"));
        _lastAttackCritical          = objc::intValue(at(data3, "LastAttackCritical")) != 0;
        _lastAttackElementEfficiency = objc::floatValue(at(data3, "LastAttackElementEfficiency"));
        _lastAttackDumb              = objc::boolValue(at(data3, "LastAttackDumb"));
    }

    int retributedDamage    = 0;
    bool counterStroke      = false;
    int counterStrikeDamage = 0;
    if (multiplayerBattle() && !isMultiplayerHost())
    {
        retributedDamage    = objc::intValue(at(data3, "RetributedDamage"));
        counterStroke       = objc::boolValue(at(data3, "CounterStroke"));
        counterStrikeDamage = objc::intValue(at(data3, "CounterStrikeDamage"));
    }

    // What the host tells the guest about the outcome. The original keeps the hit chance and this
    // number in the same variable: it is sent as is unless a skill below sets it.
    int generalNumber = hitChance;
    bool stunning     = false;
    bool poisoning    = false;
    bool paralyzing   = false;
    bool confusing    = false;
    bool burning      = false;
    bool freezing     = false;
    bool sleeping     = false;
    bool lifeGuarded  = false;
    bool windTunneled = false;
    bool earthquaked  = false;

    std::string user   = from0;
    std::string target = to1;

    PROBattleMonster* defender = monsterForDirection(to1);
    // A sleeping target is always hit.
    if (hitChance < roll && !(defender && defender->hasStatusEffect("Sleep")))
    {
        if (bufferOn("rockwall", to1))
            spawnTextAtWithStringWithColorAndSize(baseOf(to1), "BLOCKED", kTextWhite, 45.0f);
        else
        {
            spawnTextAtWithStringWithColorAndSize(baseOf(to1), "MISS", kTextWhite, 45.0f);
            playMissAnimationOnMonster(to1);
        }
        generalNumber = 0;
    }
    else
    {
        if (attack >= 1)
        {
            std::string victim = to1;
            if (_lastAttackDumb)
            {
                // The attack lands on its own user. The guest keeps the sides as they were.
                if (skill == "dumb attack")
                {
                    damage = damage / 2;
                    if (hostOrAlone)
                    {
                        user   = to1;
                        victim = from0;
                    }
                }
                else if (skill == "drunk fist")
                {
                    const int maxHP = statIntOf(dataOf(to1), "MAXHP");
                    const int boosted =
                        static_cast<int>(static_cast<double>(damage) + static_cast<double>(maxHP) * 0.08);
                    if (hostOrAlone)
                    {
                        user   = to1;
                        victim = from0;
                    }
                    damage = static_cast<int>(static_cast<double>(boosted) + static_cast<double>(boosted) * -0.3);
                }
            }

            if (skill == "mega slash" && randomUniform(100) <= 40)
                damage = static_cast<int>(std::ceil(statFloatOf(dataOf(victim), "HP") * 0.5f));
            if (skill == "leech")
            {
                damage = static_cast<int>(static_cast<double>(statIntOf(dataOf(victim), "HP")) * 0.25);
                if (PROBattleMonster* m = monsterForDirection(user))
                    m->healHPBy(damage);
                healText(user, damage);
            }
            if (skill == "fissure" && statIntOf(dataOf(victim), "LEVEL") <= 20)
                damage = statIntOf(dataOf(victim), "MAXHP");

            if (!precalculated)
            {
                if (multiplayerBattle() && isMultiplayerHost())
                    tempPrecalculatedData()["Damage"] = ax::Value(damage);
            }
            else
                damage = objc::intValue(at(data3, "Damage"));
            sendDamageToWithValue(victim, damage);

            if (passive(victim) == "counter strike")
            {
                // 31% chance to hit back for half the damage.
                bool counter = counterStroke;
                if (!counter && (isMultiplayerHost() || !multiplayerBattle()))
                    counter = randomUniform(100) <= 30;
                if (counter)
                {
                    int counterDamage = static_cast<int>(static_cast<double>(damage) * 0.5);
                    if (multiplayerBattle())
                    {
                        if (!isMultiplayerHost())
                            counterDamage = counterStrikeDamage;
                        counterStrikeDamage = counterDamage;
                    }
                    sendDamageToWithValue(user, counterDamage);
                    const Vec2 at = baseOf(user);
                    spawnTextAtWithStringWithColorAndSize(Vec2(at.x, at.y + (_usingIPad ? 70.0f : 35.0f)), "Counter!!",
                                                          kTextWhite, 30.0f);
                    spawnTextAtWithStringWithColorAndSize(baseOf(user), nsformat("%d", counterDamage), kTextWhite,
                                                          45.0f);
                    counterStroke = true;
                }
            }

            if (victim == "Front")
            {
                _frontMonster->playAnimationWithName("Hit");
                _frontMonster->removeStatusEffectNamed("Sleep");
            }
            else if (victim == "Back")
            {
                _backMonster->playAnimationWithName("Hit");
                _backMonster->removeStatusEffectNamed("Sleep");
                if (GameData::sharedData()->canVibrate())
                    Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
            }

            const float efficiency = _lastAttackElementEfficiency;
            if (efficiency > 1.0f || efficiency < 1.0f)
            {
                const Vec2 at = baseOf(victim);
                spawnTextAtWithStringWithColorAndSize(Vec2(at.x, at.y + (_usingIPad ? 50.0f : 25.0f)),
                                                      efficiency > 1.0f ? "VERY EFFECTIVE!" : "NOT EFFECTIVE...",
                                                      kTextWhite, 20.0f);
            }
            if (_lastAttackCritical)
            {
                const Vec2 at = baseOf(victim);
                spawnTextAtWithStringWithColorAndSize(Vec2(at.x, at.y - (_usingIPad ? 50.0f : 25.0f)), "CRITICAL!!!",
                                                      kTextWhite, 20.0f);
                // Focus defense takes a third off critical hits, but only after the damage was dealt:
                // it changes the number shown and what retribution sends back.
                if (passive(victim) == "focus defense")
                    damage = static_cast<int>(static_cast<double>(damage) + static_cast<double>(damage) / -3.0);
            }
            spawnTextAtWithStringWithColorAndSize(baseOf(victim), nsformat("%d", damage),
                                                  _lastAttackCritical ? kTextCritical : kTextWhite, 45.0f);

            if (bufferOn("retribution", victim))
            {
                int retribution = static_cast<int>(static_cast<double>(damage) * 0.25);
                if (multiplayerBattle())
                {
                    if (!isMultiplayerHost())
                        retribution = retributedDamage;
                    retributedDamage = retribution;
                }
                sendDamageToWithValue(user, retribution);
                spawnTextAtWithStringWithColorAndSize(baseOf(user), nsformat("%d", retribution), kTextWhite, 45.0f);
                playHit(user);
                const Vec2 at = baseOf(victim);
                spawnAnimationEngine(_base, 7, victim == "Back" ? 0 : 1, &at, 0.2f);
            }

            // Status effects carried by the skill, each with its own chance.
            const ax::Value& effects = at(skillData, "Effects");
            if (effects.getType() == ax::Value::Type::VECTOR)
            {
                const ax::ValueVector list = effects.asValueVector();
                for (const ax::Value& entry : list)
                {
                    const ax::ValueMap& effect = asMap(entry);
                    const int chance           = static_cast<int>(randomUniform(100));
                    if (chance <= objc::intValue(at(effect, "Chances")))
                    {
                        const std::string name = objc::str(at(effect, "Name"));
                        if (name == "Stun")
                            _turnManager->stunMonsterForDirection(victim);
                        else
                            receive(victim, name, objc::intValue(at(effect, "Duration")));
                    }
                }
            }
            target = victim;
        }

        // What the host decided, for the guest.
        bool preStunning = false, prePoisoning = false, preParalyzing = false, preBurn = false, preConfusing = false;
        bool preFreezing = false, preSleeping = false, preLifeGuarded = false, preWindTunneled = false;
        bool preEarthquaked = false;
        if (!hostOrAlone)
        {
            preStunning   = objc::boolValue(at(data3, "Stunning"));
            prePoisoning  = objc::boolValue(at(data3, "Poisoning"));
            preParalyzing = objc::boolValue(at(data3, "Paralyzing"));
            // The host writes this one as "Burning".
            preBurn          = objc::boolValue(at(data3, "Burn"));
            preConfusing     = objc::boolValue(at(data3, "Confusing"));
            preFreezing      = objc::boolValue(at(data3, "Freezing"));
            preSleeping      = objc::boolValue(at(data3, "Sleeping"));
            preLifeGuarded   = objc::boolValue(at(data3, "LifeGuarded"));
            preWindTunneled  = objc::boolValue(at(data3, "WindTunneled"));
            preEarthquaked   = objc::boolValue(at(data3, "Earthquaked"));
            generalNumber    = objc::intValue(at(data3, "GeneralNumberOne"));
            retributedDamage = objc::intValue(at(data3, "RetributedDamage"));
        }

        // Chance rolls: the guest never rolls, it follows the host's result. The roll is drawn only
        // when it is needed.
        auto succeeds = [&](bool decidedByHost, uint32_t threshold) {
            return decidedByHost || (hostOrAlone && randomUniform(100) <= threshold);
        };
        auto miss = [&](const std::string& direction) {
            spawnTextAtWithStringWithColorAndSize(baseOf(direction), "MISS", kTextWhite, 45.0f);
            playMissAnimationOnMonster(direction);
        };
        auto failed = [&](const std::string& direction) {
            spawnTextAtWithStringWithColorAndSize(baseOf(direction), "FAILED!", kTextWhite, 45.0f);
        };
        auto stun = [&](const std::string& direction) {
            _turnManager->stunMonsterForDirection(direction);
            unschedule("executeTurn");
            _turnManager->unschedule("spendTurn");
            schedule([this](float) { executeTurn(); }, 1.65f, "executeTurn");
            const Vec2 at = baseOf(direction);
            spawnTextAtWithStringWithColorAndSize(Vec2(at.x, at.y - (_usingIPad ? 84.0f : 42.0f)), "STUN!!!",
                                                  kTextWhite, 50.0f);
            stunning = true;
        };
        auto slowDown = [&](const std::string& direction) {
            // Only a monster faster than the base speed loses its extra speed.
            const std::string side = lowercase(direction);
            if (side == "front")
            {
                if (_turnManager->frontSpeed() > 2.0f)
                    _turnManager->setFrontExtra(-3.0f);
            }
            else if (side == "back")
            {
                if (_turnManager->backSpeed() > 2.0f)
                    _turnManager->setBackExtra(-3.0f);
            }
        };

        if (skill == "headbutt")
        {
            const uint32_t threshold = passive(target) == "focus code" ? 20 : 40;
            const uint32_t chance    = randomUniform(100);
            if (preConfusing || (hostOrAlone && chance <= threshold))
            {
                confusing = true;
                receive(target, "Confusion", 1);
            }
        }
        else if (skill == "tackle")
        {
            if (succeeds(preStunning, 40))
                stun(target);
        }
        else if (skill == "head smash")
        {
            // The user takes a quarter of the damage back.
            int recoil = damage / 4;
            spawnTextAtWithStringWithColorAndSize(baseOf(user), nsformat("%d", recoil), kTextWhite, 45.0f);
            if (target == "Front")
            {
                _backMonster->playAnimationWithName("Hit");
                if (GameData::sharedData()->canVibrate())
                    Device::vibrate(0.4f);  // AudioServicesPlaySystemSound(kSystemSoundID_Vibrate)
            }
            else if (target == "Back")
                _frontMonster->playAnimationWithName("Hit");
            if (multiplayerBattle())
            {
                if (!isMultiplayerHost())
                    recoil = generalNumber;
                generalNumber = recoil;
            }
            sendDamageToWithValue(user, recoil);
        }
        else if (skill == "poison sting")
        {
            if (succeeds(prePoisoning, 30))
            {
                receive(target, "Poison", 2);
                poisoning = true;
            }
        }
        else if (skill == "sacrifice")
        {
            setStatOf(dataOf(user), "HP", 0);
            setBufferForMonsterWithValue("sacrifice", target, 6);
        }
        else if (skill == "smoke screen")
            setBufferForMonsterWithValue("smokescreen", target, 6);
        else if (skill == "acceleration")
        {
            setBufferForMonsterWithValue("acceleration", user, 4);
            if (lowercase(user) == "front")
                _turnManager->setFrontExtra(3.0f);
            else if (lowercase(user) == "back")
                _turnManager->setBackExtra(3.0f);
        }
        else if (skill == "heavy feet")
        {
            setBufferForMonsterWithValue("heavyfeet", target, 4);
            slowDown(target);
        }
        else if (skill == "turtle")
            setBufferForMonsterWithValue("turtle", user, 6);
        else if (skill == "berserker")
            setBufferForMonsterWithValue("berserker", user, 6);
        else if (skill == "lullaby" || skill == "heavy sleep")
        {
            // Earplugs cut the chance from 51% to 16%.
            const uint32_t threshold = passive(target) == "earplugs" ? 15 : 50;
            const uint32_t chance    = randomUniform(100);
            if (!preSleeping && (!hostOrAlone || threshold < chance))
                miss(target);
            else if (hasMoreThanOneTurnOf(target, "Sleep") && !preSleeping)
                failed(target);
            else
            {
                receive(target, "Sleep", skill == "lullaby" ? 1 : 2);
                sleeping = true;
            }
        }
        else if (skill == "snake eyes")
        {
            if (succeeds(preParalyzing, 50))
            {
                if (!preParalyzing && hasMoreThanOneTurnOf(target, "Paralyze"))
                    failed(target);
                else
                {
                    receive(target, "Paralyze", 2);
                    paralyzing = true;
                }
            }
            else
                miss(target);
        }
        else if (skill == "knockout")
        {
            if (succeeds(preParalyzing, 20))
            {
                receive(target, "Paralyze", 2);
                paralyzing = true;
            }
        }
        else if (skill == "screech")
        {
            const uint32_t chance    = randomUniform(100);
            const uint32_t threshold = passive(target) == "focus code" ? 20 : 40;
            if (!preConfusing && (!hostOrAlone || threshold < chance))
                miss(target);
            else if (hasMoreThanOneTurnOf(target, "Confusion") && !preConfusing)
                failed(target);
            else
            {
                receive(target, "Confusion", 2);
                confusing = true;
            }
        }
        else if (skill == "life guard")
        {
            const float hp           = statFloatOf(dataOf(user), "HP");
            const float maxHP        = statFloatOf(dataOf(user), "MAXHP");
            PROBattleMonster* healed = monsterForDirection(user);
            if (hostOrAlone)
            {
                // Heals half the maximum HP; at 30% HP or less, 61% chance to heal it all.
                const float percent =
                    static_cast<float>(static_cast<double>(hp) * (100.0 / static_cast<double>(maxHP)));
                int heal;
                if (!(percent <= 30.0f))
                    heal = static_cast<int>(static_cast<double>(statFloatOf(dataOf(user), "MAXHP")) * 0.5);
                else if (succeeds(preLifeGuarded, 60))
                {
                    heal        = static_cast<int>(statFloatOf(dataOf(user), "MAXHP"));
                    lifeGuarded = true;
                }
                else
                    heal = static_cast<int>(static_cast<double>(statFloatOf(dataOf(user), "MAXHP")) * 0.5);
                if (healed)
                    healed->healHPBy(heal);
                healText(user, heal);
                if (multiplayerBattle() && isMultiplayerHost())
                    generalNumber = heal;
            }
            else
            {
                if (healed)
                    healed->healHPBy(generalNumber);
                healText(user, generalNumber);
            }
        }
        else if (skill == "battle roar")
            setBufferForMonsterWithValue("battleroar", user, 6);
        else if (skill == "piercing drill")
        {
            // Its effect lives in the damage formula.
        }
        else if (skill == "intimidate")
            setBufferForMonsterWithValue("intimidate", target, 6);
        else if (skill == "distract")
            setBufferForMonsterWithValue("distract", target, 6);
        else if (skill == "iceicle" || skill == "blizzard")
        {
            if (succeeds(preFreezing, 30))
            {
                freezing = true;
                receive(target, "Freeze", 1);
            }
        }
        else if (skill == "flame")
        {
            if (succeeds(preBurn, 60))
            {
                receive(target, "Burn", 3);
                burning = true;
            }
        }
        else if (skill == "incinerate")
        {
            if (succeeds(preBurn, 50))
            {
                receive(target, "Burn", 3);
                burning = true;
            }
        }
        else if (skill == "wind tunnel")
        {
            if (succeeds(preWindTunneled, 50))
            {
                setBufferForMonsterWithValue("windtunnel", target, 4);
                slowDown(target);
                windTunneled = true;
            }
        }
        else if (skill == "rock wall")
            setBufferForMonsterWithValue("rockwall", user, 2);
        else if (skill == "dirt")
        {
            // Lasts 2, 4 or 6 turns.
            const uint32_t turns = randomUniform(3);
            setBufferForMonsterWithValue("dirt", target, static_cast<int>(turns * 2 + 2));
        }
        else if (skill == "slam")
        {
            if (succeeds(preStunning, 50))
                stun(target);
        }
        else if (skill == "punch")
        {
            // The original reads the host's stun flag for this confusion.
            if (succeeds(preStunning, 25))
            {
                receive(target, "Confusion", 2);
                confusing = true;
            }
        }
        else if (skill == "greed")
        {
            // Only the player's monster can use it, three times per battle.
            if (lowercase(user) == "back")
            {
                if (_timesUsedGreed > 2)
                    failed(target);
                else
                    _timesUsedGreed++;
            }
        }
        else if (skill == "poison gas")
        {
            if (hasMoreThanOneTurnOf(target, "Poison"))
            {
                if (!prePoisoning)
                    failed(target);
            }
            else if (!prePoisoning && (!hostOrAlone || randomUniform(100) > 50))
                miss(target);
            else
            {
                receive(target, "Poison", 3);
                poisoning = true;
            }
        }
        else if (skill == "blinding light")
        {
            if (!preStunning && (!hostOrAlone || randomUniform(100) > 35))
                miss(target);
            else
                stun(target);
        }
        else if (skill == "double smash")
        {
            if (succeeds(preStunning, 40))
                stun(target);
        }
        else if (skill == "earthquake")
        {
            if (succeeds(preEarthquaked, 60))
            {
                setBufferForMonsterWithValue("earthquake", target, 2);
                earthquaked = true;
            }
        }
        else if (skill == "fire rage")
        {
            // The user burns 10% to 25% of its own maximum HP for the attack boost.
            setBufferForMonsterWithValue("firerage", user, 6);
            const double percent = static_cast<double>(statIntOf(dataOf(user), "MAXHP")) / 100.0;
            const uint32_t roll2 = randomUniform(16);
            float selfDamage     = static_cast<float>(percent * static_cast<double>(static_cast<int>(roll2 + 10)));
            if (multiplayerBattle())
            {
                if (!isMultiplayerHost())
                    selfDamage = static_cast<float>(generalNumber);
                else
                    generalNumber = static_cast<int>(selfDamage);
            }
            sendDamageToWithValue(user, static_cast<int>(selfDamage));
            spawnTextAtWithStringWithColorAndSize(baseOf(user), nsformat("%.0f", static_cast<double>(selfDamage)),
                                                  kTextWhite, 45.0f);
            playHit(user);
        }
        else if (skill == "pummel")
        {
            if (succeeds(preStunning, 40))
                stun(target);
        }
        // "sword dance" is compared too but does nothing here.
    }

    // Skills that act on their user, hit or miss.
    if (skill == "heal")
    {
        const int heal = static_cast<int>(static_cast<double>(statIntOf(dataOf(user), "MAXHP")) * 0.35);
        if (PROBattleMonster* m = monsterForDirection(user))
            m->healHPBy(heal);
        healText(user, heal);
    }
    else if (skill == "meditate")
        setBufferForMonsterWithValue("meditate", user, 6);
    else if (skill == "stimpack")
        setBufferForMonsterWithValue("stimpack", user, 6);
    else if (skill == "clamp")
        setBufferForMonsterWithValue("clamp", user, 6);
    else if (skill == "fighter flight")
        setBufferForMonsterWithValue("fighterflight", user, 6);
    else if (skill == "power ray" || skill == "volcano" || skill == "meteor" || skill == "tsunami" ||
             skill == "tornado")
        receive(user, "Tired", 1);
    else if (skill == "mirage")
        setBufferForMonsterWithValue("mirage", user, 4);
    else if (skill == "multi mirage")
        setBufferForMonsterWithValue("multimirage", user, 6);
    else if (skill == "retribution")
        setBufferForMonsterWithValue("retribution", user, 6);
    else if (skill == "excessive force")
        setBufferForMonsterWithValue("excessiveforce", user, 6);
    else if (skill == "safebet")
        setBufferForMonsterWithValue("safebet", user, 6);

    _backStatus->loadWithData(getMonsterInstanceDataForDirection("Back"));
    _frontStatus->loadWithData(getMonsterInstanceDataForDirection("Front"));

    if (multiplayerBattle() && isMultiplayerHost())
    {
        // The original files the target under "User" and the user under "Target".
        ax::ValueMap message;
        message["User"]              = ax::Value(target);
        message["Target"]            = ax::Value(user);
        message["Skill"]             = ax::Value(called2);
        ax::ValueMap& temp           = tempPrecalculatedData();
        temp["Stunning"]             = ax::Value(stunning);
        temp["Poisoning"]            = ax::Value(poisoning);
        temp["Paralyzing"]           = ax::Value(paralyzing);
        temp["Confusing"]            = ax::Value(confusing);
        temp["Burning"]              = ax::Value(burning);
        temp["Freezing"]             = ax::Value(freezing);
        temp["Sleeping"]             = ax::Value(sleeping);
        temp["LifeGuarded"]          = ax::Value(lifeGuarded);
        temp["WindTunneled"]         = ax::Value(windTunneled);
        temp["Earthquaked"]          = ax::Value(earthquaked);
        temp["GeneralNumberOne"]     = ax::Value(generalNumber);
        temp["RetributedDamage"]     = ax::Value(retributedDamage);
        temp["CounterStroke"]        = ax::Value(counterStroke);
        temp["CounterStrikeDamage"]  = ax::Value(counterStrikeDamage);
        message["Type"]              = ax::Value("InterpretSkill");
        message["PrecalculatedData"] = ax::Value(temp);
        OnlineBattleManager::sharedManager()->sendMessage(message);
    }
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:]  @ 0x000ff7f8
void PROBattleScene::interpretStatusEffectsForMonster(const std::string& monster0)
{
    interpretStatusEffectsForMonsterWithPrecalculatedData(monster0, ax::ValueMap());
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:withPrecalculatedData:]  @ 0x000ff810
void PROBattleScene::interpretStatusEffectsForMonsterWithPrecalculatedData(const std::string& monster0,
                                                                           const ax::ValueMap& data1)
{
    // A nil dictionary in the original; the host always sends a filled one.
    const bool precalculated = !data1.empty();

    if (_onlineTimer)
    {
        removeOnlineTimer();
        if (_multiplayerBattle)
        {
            if (lowercase(monster0) == "back")
            {
                showOnlineTimerForSubject(0);
                _battleMenu->setVisible(true);
            }
            else
                showOnlineTimerForSubject(1);
        }
    }

    // The guest waits for the host's numbers.
    if (multiplayerBattle() && !isMultiplayerHost() && !precalculated)
    {
        if (_turnManager->currentTurn() == "Back")
        {
            setShownIfAny(_captureBase, true);
            setShownIfAny(_captureButton, true);
            setShownIfAny(_battleMenu, true);
            setShownIfAny(_staminaLabel, true);
            setShownIfAny(_staminaBarBackground, true);
            setShownIfAny(_staminaBar, true);
            _runningFromBattle = false;
            showOnlineTimerForSubject(0);
            _battleMenu->showPrimaryMenu();
        }
        return;
    }

    PROBattleMonster* monster = monsterForDirection(monster0);
    bool preStimpack = false, prePoison = false, preBurn = false, preConfusion = false, preRegen = false;
    int stimpackDamage = 0, poisonDamage = 0, burnDamage = 0, confusionDamage = 0, regenHeal = 0;
    if (multiplayerBattle() && !isMultiplayerHost())
    {
        preStimpack     = objc::boolValue(at(data1, "Stimpack"));
        prePoison       = objc::boolValue(at(data1, "Poison"));
        preBurn         = objc::boolValue(at(data1, "Burn"));
        preConfusion    = objc::boolValue(at(data1, "Confusion"));
        preRegen        = objc::boolValue(at(data1, "RegenCode"));
        stimpackDamage  = objc::intValue(at(data1, "StimpackDamage"));
        poisonDamage    = objc::intValue(at(data1, "PoisonDamage"));
        burnDamage      = objc::intValue(at(data1, "BurnDamage"));
        confusionDamage = objc::intValue(at(data1, "ConfusionDamage"));
        regenHeal       = objc::intValue(at(data1, "RegenCodeHeal"));
    }

    // Speed buffers that ran out leave the speed as it is.
    const ax::ValueMap& back = getMonsterInstanceDataForDirection("Back");
    if (!_buffers->bufferExistsForMicromon("acceleration", back) &&
        !_buffers->bufferExistsForMicromon("heavyfeet", back) && !_buffers->bufferExistsForMicromon("windtunnel", back))
        _turnManager->setBackExtra(0.0f);
    const ax::ValueMap& front = getMonsterInstanceDataForDirection("Front");
    if (!_buffers->bufferExistsForMicromon("acceleration", front) &&
        !_buffers->bufferExistsForMicromon("heavyfeet", front) &&
        !_buffers->bufferExistsForMicromon("windtunnel", front))
        _turnManager->setFrontExtra(0.0f);

    ax::ValueMap& data = getMonsterInstanceDataForDirection(monster0);
    auto hitText       = [&](int damage, float lift) {
        const Vec2 base = getBasePositionForDirection(monster0);
        spawnTextAtWithStringWithColorAndSize(Vec2(base.x, base.y + lift), nsformat("%d", damage), kTextWhite, 45.0f);
    };
    auto playHit = [&] {
        if (monster)
            monster->playAnimationWithName("Hit");
    };
    const int animationTarget = monster0 == "Front" ? 0 : 1;
    // Seconds before the enemy acts: longer when something happened on screen.
    float delay        = 0.5f;
    bool stimpackShown = false, poisonShown = false, burnShown = false, confusionShown = false, regenShown = false;

    if (preStimpack || _buffers->bufferExistsForMicromon("stimpack", data))
    {
        // The stimpack costs 10% of the current HP each turn.
        int damage = static_cast<int>(static_cast<double>(statIntOf(data, "HP")) / 100.0 * 10.0);
        if (multiplayerBattle())
        {
            if (!isMultiplayerHost())
                damage = stimpackDamage;
            stimpackDamage = damage;
        }
        sendDamageToWithValue(monster0, damage);
        hitText(damage, _usingIPad ? 100.0f : 50.0f);
        playHit();
        delay         = 1.3f;
        stimpackShown = true;
    }
    if (prePoison || monsterHasEffect(monster, "Poison"))
    {
        int damage = static_cast<int>(static_cast<double>(statIntOf(data, "MAXHP")) / 100.0 * 15.0);
        if (multiplayerBattle())
        {
            if (!isMultiplayerHost())
                damage = poisonDamage;
            poisonDamage = damage;
        }
        // Botanist code takes 35% off poison damage.
        if (passiveOf(monsterForDirection(monster0)) == "botanist code")
            damage = static_cast<int>(static_cast<double>(damage) * 0.65);
        sendDamageToWithValue(monster0, damage);
        hitText(damage, _usingIPad ? 50.0f : 25.0f);
        playHit();
        delay       = 1.3f;
        poisonShown = true;
    }
    if (preBurn || monsterHasEffect(monster, "Burn"))
    {
        int damage = static_cast<int>(static_cast<double>(statIntOf(data, "MAXHP")) / 100.0 * 15.0);
        if (multiplayerBattle())
        {
            if (!isMultiplayerHost())
                damage = burnDamage;
            burnDamage = damage;
        }
        sendDamageToWithValue(monster0, damage);
        hitText(damage, _usingIPad ? 50.0f : 25.0f);
        playHit();
        if (PROBattleMonster* m = monsterForDirection(monster0))
            m->burnAnimation();
        delay     = 1.3f;
        burnShown = true;
    }
    const Vec2 base = getBasePositionForDirection(monster0);
    if (monsterHasEffect(monster, "Freeze"))
    {
        playHit();
        spawnAnimationEngine(_base, 0x4c, animationTarget, &base, 0.2f);
        delay = 1.3f;
    }
    if (monsterHasEffect(monster, "Sleep"))
        spawnAnimationEngine(_base, 0x2e, animationTarget, &base, 0.2f);
    if (monsterHasEffect(monster, "Paralyze"))
        spawnAnimationEngine(_base, 0x4e, animationTarget, &base, 0.2f);
    if (preConfusion || monsterHasEffect(monster, "Confusion"))
    {
        int damage = static_cast<int>(static_cast<double>(statIntOf(data, "MAXHP")) / 100.0 * 15.0);
        if (multiplayerBattle())
        {
            if (!isMultiplayerHost())
                damage = confusionDamage;
            confusionDamage = damage;
        }
        sendDamageToWithValue(monster0, damage);
        hitText(damage, _usingIPad ? 50.0f : 25.0f);
        playHit();
        spawnAnimationEngine(_base, 0x4d, animationTarget, &base, 0.2f);
        delay          = 1.3f;
        confusionShown = true;
    }

    // Regen code heals 10% of the maximum HP every third turn of its owner.
    const bool isBack = lowercase(monster0) == "back";
    const int turns   = isBack ? _backPersonalTurns : _frontPersonalTurns;
    if (preRegen || (turns != 0 && turns % 3 == 0))
    {
        PROBattleMonster* healed = isBack ? _backMonster : _frontMonster;
        if (healed && (preRegen || passiveOf(healed) == "regen code"))
        {
            ax::ValueMap& healedData = healed->getInstanceData();
            const float maxHP        = static_cast<float>(statIntOf(healedData, "MAXHP"));
            float heal               = static_cast<float>(static_cast<double>(maxHP) * 0.1);
            int newHP                = static_cast<int>(heal + static_cast<float>(statIntOf(healedData, "HP")));
            if (static_cast<float>(newHP) > maxHP)
            {
                // Only what fits under the maximum is shown.
                const float over = static_cast<float>(newHP) - maxHP;
                newHP            = static_cast<int>(maxHP);
                heal             = heal - over;
            }
            if (multiplayerBattle())
            {
                if (!isMultiplayerHost())
                    heal = static_cast<float>(regenHeal);
                else
                    regenHeal = static_cast<int>(heal);
            }
            setStatOf(healedData, "HP", newHP);
            const Vec2 at = getBasePositionForDirection(isBack ? "Back" : "Front");
            spawnTextAtWithStringWithColorAndSize(Vec2(at.x, at.y + (_usingIPad ? 70.0f : 35.0f)),
                                                  nsformat("+%d", static_cast<int>(heal)), kTextHeal, 45.0f);
            (isBack ? _backStatus : _frontStatus)->loadWithData(healedData);
            regenShown = true;
        }
    }

    if (multiplayerBattle() && isMultiplayerHost())
    {
        ax::ValueMap message;
        ax::ValueMap precalculatedData;
        message["Type"]                      = ax::Value("InterpretStatusEffectsForMonster");
        message["Which"]                     = ax::Value(lowercase(monster0) == "back" ? "Front" : "Back");
        precalculatedData["Stimpack"]        = ax::Value(stimpackShown);
        precalculatedData["Poison"]          = ax::Value(poisonShown);
        precalculatedData["Burn"]            = ax::Value(burnShown);
        precalculatedData["Confusion"]       = ax::Value(confusionShown);
        precalculatedData["RegenCode"]       = ax::Value(regenShown);
        precalculatedData["StimpackDamage"]  = ax::Value(stimpackDamage);
        precalculatedData["PoisonDamage"]    = ax::Value(poisonDamage);
        precalculatedData["BurnDamage"]      = ax::Value(burnDamage);
        precalculatedData["ConfusionDamage"] = ax::Value(confusionDamage);
        precalculatedData["RegenCodeHeal"]   = ax::Value(regenHeal);
        message["PrecalculatedData"]         = ax::Value(precalculatedData);
        OnlineBattleManager::sharedManager()->sendMessage(message);
    }

    if (!bothMonstersStillAlive())
    {
        _battleMenu->hidePrimaryMenu();
        if (PROBattleMonster* dead = deadMonster())
            dead->playDeathAnimation();
        if (_multiplayerBattle)
            Audio::shared().playEffect("MultiplayerCheering.wav");
        schedule([this](float) { checkForBattleEnd(); }, 1.0f, "checkForBattleEnd");
        return;
    }

    const std::string current = _turnManager->currentTurn();
    if (current == "Front")
    {
        setShownIfAny(_captureBase, false);
        setShownIfAny(_captureButton, false);
        setShownIfAny(_battleMenu, false);
        setShownIfAny(_staminaLabel, false);
        setShownIfAny(_staminaBarBackground, false);
        setShownIfAny(_staminaBar, false);
        if (_multiplayerBattle)
            showOnlineTimerForSubject(1);
        schedule([this](float) { enemyTurn(); }, delay, "enemyTurn");
    }
    else if (current == "Back")
    {
        if (!_tutorial)
            enableCaptureButton();
        setShownIfAny(_captureBase, true);
        setShownIfAny(_captureButton, true);
        setShownIfAny(_battleMenu, true);
        setShownIfAny(_staminaLabel, true);
        setShownIfAny(_staminaBarBackground, true);
        setShownIfAny(_staminaBar, true);
        _runningFromBattle = false;
        if (!_tutorial)
        {
            if (_multiplayerBattle)
                showOnlineTimerForSubject(0);
            _battleMenu->showPrimaryMenu();
        }
    }
}

// PORT: -[PROBattleScene sendDamageTo:withValue:]  @ 0x00102250
void PROBattleScene::sendDamageToWithValue(const std::string& to0, int value1)
{
    PROBattleMonster* monster = monsterForDirection(to0);
    // The tutorial never lets the enemy die from a single hit.
    if (_tutorial && lowercase(to0) == "front")
    {
        const int hp = statIntOf(getMonsterInstanceDataForDirection(to0), "HP");
        if (hp - value1 < 1)
            value1 = hp - 1;
    }
    if (monster)
        monster->reduceHPBy(value1);
    _backStatus->loadWithData(_backMonster->getInstanceData());
    _frontStatus->loadWithData(_frontMonster->getInstanceData());

    if (to0 == "Back")
    {
        shakeInterface();
        ax::ValueMap& data = _backMonster->getInstanceData();
        if (statIntOf(data, "HP") < 1)
            data["Lost"] = ax::Value(objc::intValue(at(data, "Lost")) + 1);
    }

    // Last card: once per battle, at 30% HP or less, the monster gets its buffer and 30 stamina.
    if (passiveOf(monster) == "last card")
    {
        const ax::ValueMap& data = monster->getInstanceData();
        if (!_buffers->bufferExistsForMicromon("lastcard", data))
        {
            const int hp    = statIntOf(data, "HP");
            const int maxHP = statIntOf(data, "MAXHP");
            if (static_cast<double>(hp) * (100.0 / static_cast<double>(maxHP)) <= 30.0)
            {
                setBufferForMonsterWithValue("lastcard", to0, 99999);
                monster->healStaminaBy(30);
                Audio::shared().playEffect("Recover1.wav");
            }
            _backStatus->loadWithData(_backMonster->getInstanceData());
            _frontStatus->loadWithData(_frontMonster->getInstanceData());
        }
    }
}

// PORT: -[PROBattleScene shakeInterface]  @ 0x001026e8
void PROBattleScene::shakeInterface()
{
    _backStatus->stopAllActions();
    _frontStatus->stopAllActions();
    _backStatus->runAction(
        ax::Repeat::create(ax::Sequence::create(ax::MoveBy::create(0.02f, Vec2(25.0f, 0.0f)),
                                                ax::MoveBy::create(0.04f, Vec2(-50.0f, 0.0f)),
                                                ax::MoveBy::create(0.02f, Vec2(25.0f, 0.0f)), nullptr),
                           5));
    _frontStatus->runAction(
        ax::Repeat::create(ax::Sequence::create(ax::MoveBy::create(0.02f, Vec2(25.0f, 0.0f)),
                                                ax::MoveBy::create(0.04f, Vec2(-50.0f, 0.0f)),
                                                ax::MoveBy::create(0.02f, Vec2(25.0f, 0.0f)), nullptr),
                           5));
}

// PORT: -[PROBattleScene spawnTextAt:withString:withColor:andSize:]  @ 0x001028a0
void PROBattleScene::spawnTextAtWithStringWithColorAndSize(const ax::Vec2& at0,
                                                           const std::string& string1,
                                                           const ax::Color3B& color2,
                                                           float size3)
{
    auto* label = ax::Label::createWithBMFont("Bulky.fnt", string1);
    label->setPosition(at0);
    // The font is drawn at 45 points; the requested size gets 12 extra.
    label->setScale(static_cast<float>(static_cast<double>(size3 + 12.0f) * (1.0 / 45.0)));
    label->setColor(color2);
    _base->addChild(label, 1000);
    label->runAction(ax::Sequence::create(
        ax::DelayTime::create(0.7f), ax::MoveBy::create(0.35f, Vec2(0.0f, _usingIPad ? 250.0f : 125.0f)), nullptr));
    label->runAction(ax::Sequence::create(ax::DelayTime::create(0.7f), ax::FadeOut::create(0.35f),
                                          ax::CallFuncN::create([this](ax::Node* n) { removeSender(n); }), nullptr));
}

// PORT: -[PROBattleScene updateBuffers]  @ 0x0010410c
void PROBattleScene::updateBuffers()
{
    _buffers->decreaseBuffers();
    _backStatus->loadWithData(_backMonster->getInstanceData());
    _frontStatus->loadWithData(_frontMonster->getInstanceData());
    checkSpeedBuffers();
}

// PORT: -[PROBattleScene checkSpeedBuffers]  @ 0x00104250
void PROBattleScene::checkSpeedBuffers()
{
    // Heavy feet and wind tunnel slow a monster that is faster than the base speed; acceleration
    // speeds it up. The first monster is summoned before the turn manager and the opponent exist; the
    // original's messages to them did nothing, and a missing monster has no buffers.
    if (!_turnManager)
        return;
    auto has = [&](const char* name, PROBattleMonster* monster) {
        return monster && _buffers && _buffers->bufferExistsForMicromon(name, monster->getInstanceData());
    };

    if (has("heavyfeet", _backMonster) || has("windtunnel", _backMonster))
    {
        if (_turnManager->backSpeed() > 2.0f)
            _turnManager->setBackExtra(-3.0f);
    }
    else
        _turnManager->setBackExtra(has("acceleration", _backMonster) ? 3.0f : 0.0f);

    if (has("heavyfeet", _frontMonster) || has("windtunnel", _frontMonster))
    {
        if (_turnManager->frontSpeed() > 2.0f)
            _turnManager->setFrontExtra(-3.0f);
    }
    else
        _turnManager->setFrontExtra(has("acceleration", _frontMonster) ? 3.0f : 0.0f);
}

// PORT: -[PROBattleScene getDamageModifierForSourceElement:againstTargetElement:]  @ 0x00105e8c
float PROBattleScene::getDamageModifierForSourceElementAgainstTargetElement(const std::string& element0,
                                                                            const std::string& element1)
{
    // The elements table only says stronger or weaker: the actual bonus is always 25%.
    const float table = objc::floatValue(at(asMap(at(GameData::sharedData()->elementsData(), element0)), element1));
    float modifier    = 1.0f;
    if (table != 1.0f)
    {
        if (table < 1.0f)
            modifier = 0.75f;
        else if (table > 1.0f)
            modifier = 1.25f;
    }
    _lastAttackElementEfficiency = modifier;
    return modifier;
}

// PORT: -[PROBattleScene getDamageTakenWithAttackerData:skillData:andDefenderData:]  @ 0x00105f50
int PROBattleScene::getDamageTakenWithAttackerDataSkillDataAndDefenderData(const ax::ValueMap& data0,
                                                                           const ax::ValueMap& data1,
                                                                           const ax::ValueMap& data2)
{
    const ax::ValueMap& attacker = data0;
    const ax::ValueMap& skill    = data1;
    const ax::ValueMap& defender = data2;
    auto buffered                = [&](const char* buffer, const ax::ValueMap& monster) {
        return _buffers->bufferExistsForMicromon(buffer, monster);
    };
    auto times     = [](float value, double factor) { return static_cast<float>(static_cast<double>(value) * factor); };
    auto plusShare = [](float value, double share) {
        return static_cast<float>(static_cast<double>(value) + static_cast<double>(value) * share);
    };

    const int agility = statIntOf(attacker, "AGI");
    float attack      = statFloatOf(attacker, "ATK");
    const float power = objc::floatValue(at(skill, "Attack"));
    float defense     = statFloatOf(defender, "DEF");

    if (buffered("sacrifice", defender))
        defense *= 0.5f;
    if (buffered("clamp", defender))
        defense = times(defense, 1.3);
    else if (buffered("turtle", defender))
        defense = times(defense, 1.15);
    if (buffered("berserker", attacker))
        attack = times(attack, 1.15);
    if (buffered("stimpack", attacker))
        attack = times(attack, 1.2);
    if (buffered("excessiveforce", attacker))
        attack *= 1.25f;
    if (buffered("firerage", attacker))
        attack = times(attack, 1.15);
    if (buffered("distract", attacker))
        attack = times(attack, 0.85);
    if (buffered("intimidate", defender))
        defense = times(defense, 0.85);
    if (buffered("fighterflight", attacker))
        attack = times(attack, 1.15);
    if (lowercase(objc::str(at(attacker, "PassiveSkill"))) == "brutalizer")
        attack = times(attack, 1.15);
    if (lowercase(objc::str(at(defender, "PassiveSkill"))) == "brutalizer")
        defense = plusShare(defense, -0.15);
    if (lowercase(objc::str(at(defender, "PassiveSkill"))) == "hard shell")
        defense = plusShare(defense, 0.15);
    if (lowercase(objc::str(at(attacker, "PassiveSkill"))) == "rage booster")
        attack = plusShare(attack, 0.15);
    if (buffered("safebet", defender))
        defense = times(defense, 1.15);
    if (buffered("safebet", attacker))
        attack = times(attack, 1.15);
    // Piercing drill: 50% chance to ignore a quarter of the defense.
    if (objc::intValue(at(skill, "CodedAnimation")) == 0x1c && randomUniform(100) <= 49)
        defense *= 0.75f;
    if (buffered("earthquake", defender))
        defense = 0.0f;

    const ax::ValueMap& mobimon       = GameData::sharedData()->mobimon();
    const std::string skillElement    = objc::str(at(skill, "Element"));
    const std::string defenderElement = objc::str(at(asMap(at(mobimon, objc::str(at(defender, "Name")))), "Element"));
    const float modifier = getDamageModifierForSourceElementAgainstTargetElement(skillElement, defenderElement);
    float multiplier     = modifier;
    if (modifier > 1.0f)
    {
        // Meditate doubles super-effective hits; battle roar cancels the bonus.
        const float boosted = buffered("meditate", attacker) ? 2.0f : modifier;
        multiplier          = buffered("battleroar", defender) ? 1.0f : boosted;
    }
    randomUniform(100);  // drawn and never used by the original

    float damage = static_cast<float>(static_cast<double>(power) * (static_cast<double>(attack) / 5.0) -
                                      static_cast<double>(defense));
    if (!multiplayerBattle())
    {
        // The player's monster grows stronger with its growth points: 1.5% of the damage per point,
        // given when attacking and taken off when defending.
        if (_backMonster && &_backMonster->getInstanceData() == &attacker)
        {
            const int growth = statIntOf(attacker, "GROWTH");
            damage           = static_cast<float>(static_cast<double>(damage) +
                                                  (static_cast<double>(static_cast<int>(damage)) / 100.0) *
                                                      (static_cast<double>(growth) * 1.5));
        }
        if (_backMonster && &_backMonster->getInstanceData() == &defender)
        {
            const int growth = statIntOf(defender, "GROWTH");
            damage           = static_cast<float>(static_cast<double>(damage) +
                                                  (static_cast<double>(static_cast<int>(damage)) / -100.0) *
                                                      (static_cast<double>(growth) * 1.5));
        }
    }
    // Never below zero (a NaN passes through, as with NEON vmax).
    damage = multiplier * damage;
    if (damage < 0.0f)
        damage = 0.0f;

    // Critical hits.
    const int coded = objc::intValue(at(skill, "CodedAnimation"));
    if (coded == 5)
    {
        if (randomUniform(100) <= 40)
        {
            _lastAttackCritical = true;
            damage              = times(damage, 1.6);
        }
    }
    else if (coded == 0x24)
    {
        if (randomUniform(100) <= 50)
        {
            damage              = times(damage, 1.65);
            _lastAttackCritical = true;
        }
    }
    else if (coded == 0x19)
    {
        if (randomUniform(100) <= 30)
        {
            damage              = times(damage, 1.7);
            _lastAttackCritical = true;
        }
    }
    else
    {
        // Tactical vision raises the normal 11% critical chance to 36%.
        const uint32_t threshold = lowercase(objc::str(at(attacker, "PassiveSkill"))) == "tactical vision" ? 35 : 10;
        if (randomUniform(100) <= threshold)
        {
            damage *= 1.5f;
            _lastAttackCritical = true;
        }
    }
    if (_tutorial && _tutorial->step() == 0x14)
    {
        // The tutorial's scripted critical hit.
        _lastAttackCritical = true;
        _tutorial->killLastSprite();
        _tutorial->scheduleNextStep(2.0f);
    }

    const bool attackerOnTerrain = hasEffectEntryNamed(attacker, "TerrainUp");
    const bool defenderOnTerrain = hasEffectEntryNamed(defender, "TerrainUp");
    float scaled                 = times(damage, 1.1);
    // The original reads the attacker's agility here: from 3 up, a quarter comes off.
    if (agility >= 3)
        scaled *= 0.75f;
    float result = scaled;
    if (attackerOnTerrain)
        result = plusShare(scaled, 0.1);
    if (defenderOnTerrain)
        result = static_cast<float>(static_cast<double>(result) + static_cast<double>(scaled) * -0.1);

    // Elemental shields take 15% off attacks of their element.
    const std::string shield  = lowercase(objc::str(at(defender, "PassiveSkill")));
    const std::string element = lowercase(skillElement);
    bool shielded             = false;
    if (shield == "water shield")
        shielded = element == "water";
    else if (shield == "fire shield")
        shielded = element == "fire";
    else if (shield == "wind shield")
        shielded = element == "wind";
    else if (shield == "rock shield")
        shielded = element == "mineral";
    if (shielded)
        result = plusShare(result, -0.15);

    return result > 1.0f ? static_cast<int>(result) : 1;
}

// PORT: -[PROBattleScene backHasRetributionBuffer]  @ 0x001090d8
bool PROBattleScene::backHasRetributionBuffer()
{
    return _buffers->bufferExistsForMicromon("retribution", _backMonster->getInstanceData());
}

// PORT: -[PROBattleScene setBuffer:forMonster:withValue:]  @ 0x0010bb14
void PROBattleScene::setBufferForMonsterWithValue(const std::string& buffer0, const std::string& monster1, int value2)
{
    // In online battles only the host sets buffers, and tells the guest.
    if (multiplayerBattle() && !isMultiplayerHost())
        return;
    _buffers->setBufferForMicromonWithValue(buffer0, getMonsterInstanceDataForDirection(monster1), value2);
    if (multiplayerBattle() && isMultiplayerHost())
    {
        ax::ValueMap message;
        message["Type"]   = ax::Value("SetBuffer");
        message["Buffer"] = ax::Value(buffer0);
        message["Target"] = ax::Value(lowercase(monster1) == "back" ? "Front" : "Back");
        message["Value"]  = ax::Value(value2);
        OnlineBattleManager::sharedManager()->sendMessage(message);
    }
}

// PORT: -[PROBattleScene setBufferFromMultiplayerHost:forMonster:withValue:]  @ 0x0010bd34
void PROBattleScene::setBufferFromMultiplayerHostForMonsterWithValue(const std::string& host0,
                                                                     const std::string& monster1,
                                                                     int value2)
{
    _buffers->setBufferForMicromonWithValue(host0, getMonsterInstanceDataForDirection(monster1), value2);
}

// PORT: -[PROBattleScene playMissAnimationOnMonster:]  @ 0x0010c028
void PROBattleScene::playMissAnimationOnMonster(const std::string& monster0)
{
    Audio::shared().playEffect("BattleMiss.wav");
    // The target hops aside and back.
    const bool front    = lowercase(monster0) == "front";
    PROBattleMonster* m = monsterForDirection(front ? "Front" : "Back");
    if (!m)
        return;
    const float height = _usingIPad ? 80.0f : 40.0f;
    const float away   = (_usingIPad ? 160.0f : 80.0f) * (front ? 1.0f : -1.0f);
    m->runAction(ax::Sequence::create(ax::JumpBy::create(0.25f, Vec2(away, 0.0f), height, 1),
                                      ax::DelayTime::create(0.4f),
                                      ax::JumpBy::create(0.25f, Vec2(-away, 0.0f), height, 1), nullptr));
}

}  // namespace mm
