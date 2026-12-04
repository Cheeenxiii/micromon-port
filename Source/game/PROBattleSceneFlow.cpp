#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace ax;

// PROBattleScene methods: flow of the battle (summons, turns, end of battle, evolution, running away).

namespace mm
{
namespace
{
// [monster getInstanceData] objectForKey:@"Stats" as a writable table.
ax::ValueMap& statsOf(ax::ValueMap& monster)
{
    ax::Value& stats = monster["Stats"];
    if (stats.getType() != ax::Value::Type::MAP)
        stats = ax::Value(ax::ValueMap());
    return stats.asValueMap();
}

// HP of a battle monster, 0 when there is none (messages to nil return 0).
int hpOf(PROBattleMonster* monster)
{
    if (!monster)
        return 0;
    return objc::intValue(at(asMap(at(monster->getInstanceData(), "Stats")), "HP"));
}

int hpOf(const ax::Value& monster)
{
    return objc::intValue(at(asMap(at(asMap(monster), "Stats")), "HP"));
}

// [NSString stringWithFormat:@"%p", object]: the party index list is keyed by the entry's address.
std::string addressKey(const void* p)
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%p", p);
    return buf;
}

// Dialog boxes are loaded in the high quality pixel format on low quality devices.
ax::Sprite* createDialogSprite(const std::string& file)
{
    const bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    auto* sprite = ax::Sprite::create(file);
    if (low)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
    return sprite;
}
}  // namespace

// PORT: -[PROBattleScene performDelayedMonsterSummon]  @ 0x000f5c40
void PROBattleScene::performDelayedMonsterSummon()
{
    unschedule("performDelayedMonsterSummon");
    if (_delayedSummonMonsterData)
    {
        const std::string direction = _delayedSummonMonsterDirection;
        summonMonsterWithDataAndDirection(*_delayedSummonMonsterData, direction);
    }
    _delayedSummonMonsterData = nullptr;
    _delayedSummonMonsterDirection.clear();
}

// PORT: -[PROBattleScene summonMonsterWithData:andDirection:]  @ 0x000f5cc8
void PROBattleScene::summonMonsterWithDataAndDirection(ax::ValueMap& data0, const std::string& direction1)
{
    auto gd                = GameData::sharedData();
    _forcingMicromonChange = false;

    if (direction1 == "Front")
    {
        if (_frontMonster)
        {
            _frontMonster->prepareForReplacement();
            _base->removeChild(_frontMonster, true);
            _frontMonster = nullptr;
        }
        _frontMonster = mm::create<PROBattleMonster>(
            [&](PROBattleMonster* o) { return o->initWithDataAndDirection(data0, direction1); });
        _frontMonster->setPosition(Vec2::ZERO);
        if (_usingIPad)
            _frontMonster->setPosition(Vec2(70.0f, 70.0f));
        _base->addChild(_frontMonster, 0);

        // The enemy is registered in the Micromon list as soon as it shows up.
        ax::Value& seen = gd->playerData()["SeenMicromon"];
        if (seen.getType() == ax::Value::Type::VECTOR)
        {
            const ax::Value name = at(_frontMonster->getInstanceData(), "Name");
            if (!objc::containsObject(seen, name))
                seen.asValueVector().push_back(name);
        }

        if (lowercase(_frontMonster->getPassiveSkill()) == "regen code")
            _frontMonster->receiveStatusEffectWithDuration("RegenCode", 999999);
        _frontMonster->removeStatusEffectNamed("Tired");
        _frontPersonalTurns = 0;
        spawnEffectForDirectionWithDelay("Front", _startingBattle ? 1.5f : 0.1f);
        if (!_multiplayerBattle)
            gd->setLockedFrontMonster(objc::str(at(data0, "Name")));
    }
    else if (direction1 == "Back")
    {
        if (_backMonster)
        {
            _backMonster->prepareForReplacement();
            _base->removeChild(_backMonster, true);
            _backMonster = nullptr;
        }
        _backMonster = mm::create<PROBattleMonster>(
            [&](PROBattleMonster* o) { return o->initWithDataAndDirection(data0, direction1); });
        _backMonster->setPosition(Vec2::ZERO);
        _base->addChild(_backMonster, 1);

        // Each party entry counts once per battle for the "Battles" counter and the favourite Micromon.
        ax::ValueMap& instance = _backMonster->getInstanceData();
        const ax::Value key(addressKey(&instance));
        if (!objc::containsObject(_partyIndexesUsed, key))
        {
            _partyIndexesUsed.push_back(key);
            instance["Battles"] = ax::Value(objc::intValue(at(instance, "Battles")) + 1);
            gd->micromonUsed(_backMonster->systemName());
            gd->updateFavoriteMicromon();
        }

        _backMonster->removeStatusEffectNamed("Tired");
        _backPersonalTurns = 0;
        float delay        = 0.1f;
        if (_startingBattle)
            delay = _multiplayerBattle ? 2.5f : 1.5f;
        spawnEffectForDirectionWithDelay("Back", delay);
        if (!_multiplayerBattle)
            gd->setLockedBackMonster(objc::str(at(data0, "Name")));
    }

    checkSpeedBuffers();
    // The back monster is credited even when the front one was just replaced.
    if (_backMonster && _enemyAI)
        _backMonster->participatedAgainstEnemyMicromonWithID(_enemyAI->getCurrentMonsterPartyIndex());
    applyTerrainElementOnMonster(direction1);
    if (_battleMenu)
        _battleMenu->runFailed();
    if (_tutorial && _backStatus)
    {
        const ax::Value& party = at(gd->playerData(), "PlayerMobimon");
        _backStatus->loadWithData(asMap(at(asList(party), 0)));
    }
}

// PORT: -[PROBattleScene replaceFrontMonsterWithFrontPartyIndex:]  @ 0x000f8c8c
void PROBattleScene::replaceFrontMonsterWithFrontPartyIndex(int index0)
{
    std::vector<ax::ValueMap*> party = _enemyAI->getParty();
    replaceMonsterAtDirectionWithData("Front", *party.at(static_cast<size_t>(index0)));
}

// PORT: -[PROBattleScene replaceMonsterAtDirection:withData:]  @ 0x000f8ce8
void PROBattleScene::replaceMonsterAtDirectionWithData(const std::string& direction0, ax::ValueMap& data1)
{
    if (_multiplayerBattle)
        removeOnlineTimer();
    disableCaptureButton();

    PROBattleMonster* leaving = monsterForDirection(direction0);
    const bool tagTeam        = leaving && lowercase(leaving->getPassiveSkill()) == "tag team";
    if (leaving)
        leaving->prepareForReplacement();

    // A monster that is still alive is recalled; a fainted one is already gone.
    if (direction0 == "Back")
    {
        if (hpOf(_backMonster) > 0)
            _backMonster->doRecallAnimation();
    }
    else
    {
        if (hpOf(_frontMonster) > 0)
            _frontMonster->doRecallAnimation();
    }

    _delayedSummonMonsterData      = &data1;
    _delayedSummonMonsterDirection = direction0;
    schedule([this](float) { performDelayedMonsterSummon(); }, 1.0f, "performDelayedMonsterSummon");

    // The turn bar modifier shifts the first turn; "tag team" gives the incoming monster a chance at a
    // better position.
    if (direction0 == "Back")
    {
        float modifier = -7.0f;
        if (tagTeam && randomUniform(100) < 26)
            modifier = 4.0f;
        _turnManager->loadWithBackMonsterDataAndFrontMonsterDataAndModifier(
            *_delayedSummonMonsterData, _frontMonster->getInstanceData(), Vec2(modifier, 0.0f));
    }
    else if (direction0 == "Front")
    {
        float modifier = -7.0f;
        if (tagTeam && randomUniform(100) < 26)
            modifier = 0.0f;
        _turnManager->loadWithBackMonsterDataAndFrontMonsterDataAndModifier(
            _backMonster->getInstanceData(), *_delayedSummonMonsterData, Vec2(0.0f, modifier));
    }

    if (direction0 == "Back")
    {
        _backStatus->stopMoving();
        _backStatus->loadWithData(*_delayedSummonMonsterData);
        const ax::ValueMap& stats  = asMap(at(*_delayedSummonMonsterData, "Stats"));
        _tempDelayedCurrentStamina = objc::intValue(at(stats, "EP"));
        _tempDelayedMaxStamina     = objc::intValue(at(stats, "MAXEP"));
        loadStaminaBar();
    }
    else if (direction0 == "Front")
    {
        _frontStatus->stopMoving();
        _frontStatus->loadWithData(*_delayedSummonMonsterData);
    }

    if (direction0 == "Back")
    {
        _battleMenu->loadSkillsMenuWithSkillsAndPassive(asList(at(*_delayedSummonMonsterData, "Skills")),
                                                        objc::str(at(*_delayedSummonMonsterData, "PassiveSkill")));
    }

    zoom(0);
    schedule([this](float) { executeTurn(); }, 3.0f, "executeTurn");
}

// PORT: -[PROBattleScene grantExperienceFromDeadEnemyMicromonID:andData:]  @ 0x00102c50
void PROBattleScene::grantExperienceFromDeadEnemyMicromonIDAndData(int id0, const ax::ValueMap& data1)
{
    auto gd = GameData::sharedData();

    int level = objc::intValue(at(asMap(at(data1, "Stats")), "LEVEL"));
    // Trainer battles pay half as much again.
    if (objc::intValue(at(_battleInformation, "BattleType")) != 0 && !_vaitheBattle)
        level = static_cast<int>(static_cast<double>(level) * 1.5);

    double raw;
    if (level < 5)
        raw = static_cast<double>(level) + static_cast<double>(level) + 8.0;
    else
        raw = static_cast<double>(level) * 3.1 + 2.0;
    const float basic = std::ceil(static_cast<float>(raw));

    // Only living party members that fought this enemy share the experience.
    std::vector<ax::ValueMap*> participants;
    for (ax::Value& entry : *_localPlayerPartyData)
    {
        ax::ValueMap& monster         = entry.asValueMap();
        const ax::Value& participated = at(asMap(at(monster, "Stats")), "PARTICIPATED");
        if (objc::containsObject(participated, ax::Value(id0)) && hpOf(entry) > 0)
            participants.push_back(&monster);
    }

    const float share = std::ceil(basic / static_cast<float>(participants.size()));

    for (ax::ValueMap* monster : participants)
    {
        const ax::ValueMap& stats = statsOf(*monster);
        float exp                 = objc::floatValue(at(stats, "EXP"));
        float nextExp             = objc::floatValue(at(stats, "NEXTEXP"));
        float lvl                 = objc::floatValue(at(stats, "LEVEL"));
        const float tempExp       = objc::floatValue(at(stats, "TEMPEXP"));
        int queuedLevels          = objc::intValue(at(stats, "QUEUEDLEVELS"));

        if (99.0f <= lvl)
        {
            ax::ValueMap& s = statsOf(*monster);
            s["LEVEL"]      = ax::Value(99);
            s["EXP"]        = ax::Value(0);
            s["TEMPEXP"]    = ax::Value(0);
            continue;
        }

        int gained = 0;
        if (0.0f < share)
        {
            float remaining = share;
            while (true)
            {
                const float sum = exp + remaining;
                if (sum < nextExp)
                {
                    // Not enough for the next level: the rest stays as experience.
                    exp = 0.0f;
                    if (lvl < 99.0f)
                        exp = sum;
                    lvl = std::min(lvl, 99.0f);
                    break;
                }
                lvl += 1.0f;
                const float needed  = nextExp - exp;
                _someoneLeveledUp   = true;
                const float newNext = std::floor(lvl * 10.5f);
                if (std::find(_queuedMonstersToDistributeStats.begin(), _queuedMonstersToDistributeStats.end(),
                              monster) == _queuedMonstersToDistributeStats.end())
                    _queuedMonstersToDistributeStats.push_back(monster);
                lvl = std::min(lvl, 99.0f);

                // Reaching the evolution level queues the evolution.
                const ax::Value& evolution = at(asMap(at(gd->mobimon(), objc::str(at(*monster, "Name")))), "Evolution");
                const std::string evolutionText = objc::str(evolution);
                if (!evolutionText.empty())
                {
                    const ax::ValueVector parts = objc::componentsSeparatedByString(evolutionText, ",");
                    const int evolutionLevel    = objc::intValue(at(parts, 1));
                    if (lvl == static_cast<float>(evolutionLevel) &&
                        std::find(_queuedMonstersToEvolve.begin(), _queuedMonstersToEvolve.end(), monster) ==
                            _queuedMonstersToEvolve.end())
                        _queuedMonstersToEvolve.push_back(monster);
                }

                remaining -= needed;
                ++gained;
                exp     = 0.0f;
                nextExp = newNext;
                if (!(0.0f < remaining))
                    break;
            }

            queuedLevels += gained;
            if (gained > 0)
            {
                const ax::ValueMap increases = gd->increaseStatsForMicromonTimes(*monster, gained);
                for (const auto& stat : increases)
                {
                    auto it = monster->find("TEMP_STATS_INCREASED");
                    if (it == monster->end() || it->second.getType() != ax::Value::Type::MAP)
                        continue;
                    ax::ValueMap& total = it->second.asValueMap();
                    total[stat.first] = ax::Value(objc::intValue(stat.second) + objc::intValue(at(total, stat.first)));
                }
            }
        }

        ax::ValueMap& s   = statsOf(*monster);
        s["EXP"]          = ax::Value(static_cast<int>(exp));
        s["NEXTEXP"]      = ax::Value(static_cast<int>(nextExp));
        s["LEVEL"]        = ax::Value(static_cast<int>(lvl));
        s["TEMPEXP"]      = ax::Value(static_cast<int>(share + tempExp));
        s["QUEUEDLEVELS"] = ax::Value(queuedLevels);
    }
}

// PORT: -[PROBattleScene beginBattle]  @ 0x0010360c
void PROBattleScene::beginBattle()
{
    _startingBattle = true;
    if (ax::ValueMap* first = firstAliveMicromonInPlayerParty())
        summonMonsterWithDataAndDirection(*first, "Back");
    _enemyAI->summonMonster(0);
    loadTurnManager();
    loadStatus();
    setPassiveLabelTextTo(_backMonster->getPassiveSkill());

    if (_multiplayerBattle)
    {
        if (getChildByTag(0x852ae))
            removeChildByTag(0x852ae, true);
        if (_frontPartyIndicator)
            _frontPartyIndicator->setVisible(true);
        unschedule("enemyTakingTooLong");
    }
    _startingBattle = false;

    GameData::sharedData()->reportMemoryUsage();
}

// PORT: -[PROBattleScene executeTurn]  @ 0x00103924
void PROBattleScene::executeTurn()
{
    unschedule("executeTurn");
    zoom(0);

    if (!multiplayerBattle() || isMultiplayerHost())
        _currentChanceForReboot = static_cast<int>(randomUniform(100));
    if (multiplayerBattle() && isMultiplayerHost())
    {
        ax::ValueMap message;
        message["Type"]  = ax::Value("UpdateChanceToReboot");
        message["Value"] = ax::Value(_currentChanceForReboot);
        OnlineBattleManager::sharedManager()->sendMessage(message);
    }
    unschedule("executeTurn");

    if (bothMonstersStillAlive())
    {
        const std::string current = _turnManager->currentTurn();
        if (current == "Front")
        {
            schedule([this](float) { checkForEnemyStatusEffects(); }, 0.5f, "checkForEnemyStatusEffects");
            _backMonster->toggleTurnRing(false);
            _backStatus->stopMoving();
            _frontStatus->startMoving();
            _frontPersonalTurns += 1;
            if (_frontMonster->hasStatusEffectWithLessDurationThan("Tired", 2))
                _frontMonster->removeStatusEffectNamed("Tired");
            if (_multiplayerBattle && !_onlineTimer)
                showOnlineTimerForSubject(1);
        }
        else if (current == "Back")
        {
            zoom(1);
            schedule([this](float) { checkForPlayerStatusEffects(); }, 0.5f, "checkForPlayerStatusEffects");
            playTurnSound();
            _backMonster->toggleTurnRing(true);
            _frontMonster->toggleTurnRing(false);
            _backStatus->startMoving();
            _frontStatus->stopMoving();
            _backPersonalTurns += 1;
            if (_backMonster->hasStatusEffectWithLessDurationThan("Tired", 2))
                _backMonster->removeStatusEffectNamed("Tired");
            if (_multiplayerBattle && !_onlineTimer)
                showOnlineTimerForSubject(0);
        }
    }
    else
    {
        _backMonster->toggleTurnRing(false);
        _frontMonster->toggleTurnRing(false);
        _backStatus->stopMoving();
        _frontStatus->stopMoving();
        if (PROBattleMonster* dead = deadMonster())
            dead->playDeathAnimation();
        if (_multiplayerBattle)
            Audio::shared().playEffect("MultiplayerCheering.wav");

        // The "reboot" passive brings a fainted monster back 20% of the time (never online).
        bool reboot = false;
        if (PROBattleMonster* dead = deadMonster())
        {
            if (lowercase(dead->getPassiveSkill()) == "reboot")
                reboot = _currentChanceForReboot <= 20 && !multiplayerBattle();
        }
        if (reboot)
            schedule([this](float) { rebootDeadMicromon(); }, 1.8f, "rebootDeadMicromon");
        else
            schedule([this](float) { checkForBattleEnd(); }, 0.8f, "checkForBattleEnd");
    }

    _turn += 1;
    updateBuffers();
}

// PORT: -[PROBattleScene forceMicromonChange]  @ 0x00104500
void PROBattleScene::forceMicromonChange()
{
    for (ax::Node* node : std::initializer_list<ax::Node*>{_captureBase, _captureButton, _battleMenu, _staminaLabel,
                                                           _staminaBarBackground, _staminaBar})
    {
        if (node)
            node->setVisible(true);
    }
    if (_multiplayerBattle)
        showOnlineTimerForSubject(0);
    _battleMenu->loadPartySelectorWithMode("Forced");
    _forcingMicromonChange = true;
}

// PORT: -[PROBattleScene checkForBattleEnd]  @ 0x0010460c
void PROBattleScene::checkForBattleEnd()
{
    auto gd = GameData::sharedData();
    unschedule("checkForBattleEnd");

    const int battleType = objc::intValue(at(_battleInformation, "BattleType"));
    if ((battleType == 1 || battleType == 2) && _frontPartyIndicator)
        _frontPartyIndicator->refreshWithSlotsAndAlive(_enemyAI->partySize(), _enemyAI->livingPartySize());

    PROBattleMonster* dead = deadMonster();
    if (dead == _backMonster)
    {
        if (playerHasAliveMicromon())
        {
            forceMicromonChange();
            return;
        }
        if (!_multiplayerBattle)
        {
            // Lost: everyone is healed and the retry screen takes over.
            _enemyAI->healParty();
            ax::Value& party = gd->playerData()["PlayerMobimon"];
            if (party.getType() == ax::Value::Type::VECTOR)
            {
                for (ax::Value& entry : party.asValueVector())
                    gd->healMicromon(entry.asValueMap());
            }
            if (battleType == 0)
                gd->switches()["LostWildBattle"] = ax::Value("YES");
            gd->switches()["WonBattle"] = ax::Value("NO");
            saveBattleData();
            if (_frontMonster)
                _frontMonster->stopAllActions();
            if (_backMonster)
            {
                _backMonster->stopAllActions();
                _backMonster->unloadCache();
            }
            if (_frontMonster)
                _frontMonster->unloadCache();
            gd->clearPartyStatusEffects();
            ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(1.5f, RetryBattle::scene()));
        }
        else
        {
            setLeavingBattle(true);
            if (auto* next = dynamic_cast<ax::Scene*>(OnlinePostBattle::sceneWithStatus(1)))
                ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(3.0f, next));
        }
    }
    else if (dead == _frontMonster)
    {
        if (!_multiplayerBattle)
        {
            grantExperienceFromDeadEnemyMicromonIDAndData(_enemyAI->getCurrentMonsterPartyIndex(),
                                                          _enemyAI->currentMicromon());
            // Money earned from the fight grows with the defeated monster's level.
            const int level = objc::intValue(at(asMap(at(_frontMonster->getInstanceData(), "Stats")), "LEVEL"));
            const float reward =
                std::ceil(static_cast<float>(static_cast<double>(level) + static_cast<double>(level) + 10.0));
            _accumulatedLootReward = static_cast<int>(reward + static_cast<float>(_accumulatedLootReward));
        }

        if (battleType != 2)
        {
            if (battleType == 1)
            {
                if (_enemyAI->livingPartySize() < 1)
                {
                    _frontMonster->toggleTurnRing(false);
                    _enemyAI->healParty();
                    saveBattleData();
                    Audio::shared().playBackgroundMusic("NewVictoryBGM.mp3");
                    loadCommentaryWithText("You won the battle!");
                    loadPostScreenWithMode("Normal");
                    gd->switches()["WonBattle"] = ax::Value("YES");
                    gd->defeatedTrainer(objc::str(at(_battleInformation, "TrainerName")));
                }
                else
                {
                    _frontMonster->toggleTurnRing(false);
                    _enemyAI->currentMicromonDied();
                }
            }
            else if (battleType == 0)
            {
                _enemyAI->healParty();
                saveBattleData();
                Audio::shared().playBackgroundMusic("NewVictoryBGM.mp3");
                loadCommentaryWithText("You won the battle!");
                loadPostScreenWithMode("Normal");
                gd->switches()["WonBattle"] = ax::Value("YES");
            }
        }
        else if (_enemyAI->livingPartySize() < 1)
        {
            if (auto* next = dynamic_cast<ax::Scene*>(OnlinePostBattle::sceneWithStatus(0)))
                ax::Director::getInstance()->replaceScene(ax::TransitionFade::create(3.0f, next));
        }
        else
        {
            ax::ValueMap message;
            message["Type"] = ax::Value("ForceChangeMicromon");
            OnlineBattleManager::sharedManager()->sendMessage(message);
            if (_multiplayerBattle)
                removeOnlineTimer();
            showOnlineTimerForSubject(1);
        }
    }
}

// PORT: -[PROBattleScene checkForEnemyStatusEffects]  @ 0x00105204
void PROBattleScene::checkForEnemyStatusEffects()
{
    unschedule("checkForEnemyStatusEffects");
    _frontMonster->reduceStatusEffects();
    interpretStatusEffectsForMonster("Front");
}

// PORT: -[PROBattleScene checkForPlayerStatusEffects]  @ 0x001052f4
void PROBattleScene::checkForPlayerStatusEffects()
{
    unschedule("checkForPlayerStatusEffects");
    _backMonster->reduceStatusEffects();
    interpretStatusEffectsForMonster("Back");
}

// PORT: -[PROBattleScene enemyTurn]  @ 0x00105358
void PROBattleScene::enemyTurn()
{
    // The tutorial holds the enemy back until its last step.
    if (!_tutorial || _tutorial->step() == 0xf)
    {
        unschedule("enemyTurn");
        _enemyAI->thinkNextMove();
        _runningFromBattle = false;
    }
}

// PORT: -[PROBattleScene updateStatusBars]  @ 0x00105460
void PROBattleScene::updateStatusBars()
{
    unschedule("updateStatusBars");
    _frontStatus->loadWithData(_frontMonster->getInstanceData());
    _backStatus->loadWithData(_backMonster->getInstanceData());
}

// PORT: -[PROBattleScene beginEvolutionMonsterSequence]  @ 0x0010569c
void PROBattleScene::beginEvolutionMonsterSequence()
{
    unschedule("beginEvolutionMonsterSequence");
    hideInterface();
    _backMonster->sprite()->stopAllActions();
    _backMonster->sprite()->runAction(FadeTo::create(0.65f, 0));
    schedule([this](float) { executeEvolutionLogic(); }, 1.1f, "executeEvolutionLogic");
}

// PORT: -[PROBattleScene executeEvolutionLogic]  @ 0x00105770
void PROBattleScene::executeEvolutionLogic()
{
    unschedule("executeEvolutionLogic");
    _canExitFromEvolutionScreen = false;
    if (_queuedMonstersToEvolve.empty())
        return;
    ax::ValueMap& monster     = *_queuedMonstersToEvolve[0];
    const ax::ValueMap target = evolutionMonsterDataForMonster(monster);
    performEvolutionAnimationFromMonsterToTarget(monster, target);
}

// PORT: -[PROBattleScene evolutionMonsterDataForMonster:]  @ 0x0010580c
ax::ValueMap PROBattleScene::evolutionMonsterDataForMonster(const ax::ValueMap& monster0)
{
    const std::string evolution =
        objc::str(at(asMap(at(GameData::sharedData()->mobimon(), objc::str(at(monster0, "Name")))), "Evolution"));
    const ax::ValueVector parts = objc::componentsSeparatedByString(evolution, ",");
    ax::ValueMap copy           = monster0;
    copy["Name"]                = at(parts, 0);
    return copy;
}

// PORT: -[PROBattleScene performEvolutionAnimationFromMonster:toTarget:]  @ 0x001058f0
void PROBattleScene::performEvolutionAnimationFromMonsterToTarget(ax::ValueMap& monster0, const ax::ValueMap& target1)
{
    removeFrontMicromon();

    if (_originalMonsterEvolution)
    {
        _originalMonsterEvolution->prepareForReplacement();
        removeChild(_originalMonsterEvolution, true);
        _originalMonsterEvolution = nullptr;
    }
    if (_targetMonsterEvolution)
    {
        _targetMonsterEvolution->prepareForReplacement();
        removeChild(_targetMonsterEvolution, true);
        _targetMonsterEvolution = nullptr;
    }

    ax::ValueMap targetData   = target1;
    _originalMonsterEvolution = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(monster0, "Front"); });
    _originalMonsterEvolution->setPosition(Vec2::ZERO);
    addChild(_originalMonsterEvolution, 100);

    _targetMonsterEvolution = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(targetData, "Front"); });
    _targetMonsterEvolution->setPosition(Vec2::ZERO);
    addChild(_targetMonsterEvolution, 0x65);

    _originalMonsterEvolution->sprite()->setOpacity(0);
    _targetMonsterEvolution->sprite()->setOpacity(0);

    // The old form fades in, holds, and fades out while the new form fades in over it and hops.
    _originalMonsterEvolution->sprite()->runAction(
        Sequence::create(FadeTo::create(0.2f, 255), DelayTime::create(2.0f), FadeTo::create(2.5f, 0), nullptr));
    _targetMonsterEvolution->sprite()->runAction(Sequence::create(DelayTime::create(2.2f), FadeTo::create(2.5f, 255),
                                                                  DelayTime::create(0.4f),
                                                                  JumpBy::create(0.9f, Vec2::ZERO, 35.0f, 3), nullptr));

    auto* tap = Sprite::create("TapScreen.png");
    tap->setPosition(Vec2(240.0f, 60.0f));
    addChild(tap, 1000);
    tap->setOpacity(0);
    tap->runAction(Sequence::create(DelayTime::create(6.0f), FadeTo::create(0.7f, 255), nullptr));
    tap->setTag(0x26aa);

    // The party entry takes the evolved form's name right away.
    monster0["Name"] = at(target1, "Name");
    schedule([this](float) { allowTouchOnEvolutionScreen(); }, 6.5f, "allowTouchOnEvolutionScreen");
}

// PORT: -[PROBattleScene removeFrontMicromon]  @ 0x00105d88
void PROBattleScene::removeFrontMicromon()
{
    if (!_frontMonster)
        return;
    _frontMonster->prepareForReplacement();
    // The original asks the scene itself to drop the monster, although it is a child of the base layer, so
    // the node stays where it is and only the reference is cleared.
    removeChild(_frontMonster, true);
    _frontMonster = nullptr;
}

// PORT: -[PROBattleScene getMonsterInstanceDataForDirection:]  @ 0x00105e18
ax::ValueMap& PROBattleScene::getMonsterInstanceDataForDirection(const std::string& direction0)
{
    static ax::ValueMap none;
    PROBattleMonster* monster = nullptr;
    if (direction0 == "Front")
        monster = _frontMonster;
    else if (direction0 == "Back")
        monster = _backMonster;
    if (!monster)
    {
        none.clear();
        return none;
    }
    return monster->getInstanceData();
}

// PORT: -[PROBattleScene getBasePositionForDirection:]  @ 0x00106f28
ax::Vec2 PROBattleScene::getBasePositionForDirection(const std::string& direction0)
{
    PROBattleMonster* monster = monsterForDirection(direction0);
    ax::Vec2 pos;
    if (monster && monster->sprite())
        pos = monster->sprite()->getPosition();

    if (monster)
    {
        const ax::Value& ring = at(monster->getCoreData(), "RingPositionModifier");
        if (ring.getType() != ax::Value::Type::NONE)
        {
            const ax::ValueVector parts = objc::componentsSeparatedByString(ring, ",");
            const bool back             = monster->isBack();
            const int scale             = _usingIPad ? 2 : 1;
            pos.x += static_cast<float>(scale * objc::intValue(at(parts, back ? 0 : 2)));
            pos.y += static_cast<float>(scale * objc::intValue(at(parts, back ? 1 : 3)));
        }
    }

    if (_usingIPad)
    {
        pos.x += 55.0f;
        pos.y += 80.0f;
    }
    // Vaithe's monsters stand higher up on the island.
    if (_vaitheBattle && lowercase(direction0) == "front")
        pos.y -= _usingIPad ? 80.0f : 40.0f;
    if (monster && objc::str(at(monster->getInstanceData(), "Name")) == "Vaithe")
        pos.y -= _usingIPad ? 60.0f : 30.0f;
    return pos;
}

// PORT: -[PROBattleScene bothMonstersStillAlive]  @ 0x00107208
bool PROBattleScene::bothMonstersStillAlive()
{
    return hpOf(_backMonster) > 0 && hpOf(_frontMonster) > 0;
}

// PORT: -[PROBattleScene deadMonster]  @ 0x001072c4
PROBattleMonster* PROBattleScene::deadMonster()
{
    if (hpOf(_backMonster) > 0)
    {
        if (hpOf(_frontMonster) > 0)
            return nullptr;
        return _frontMonster;
    }
    return _backMonster;
}

// PORT: -[PROBattleScene playerHasAliveMicromon]  @ 0x00107384
bool PROBattleScene::playerHasAliveMicromon()
{
    int alive = 0;
    for (const ax::Value& monster : *_localPlayerPartyData)
    {
        if (hpOf(monster) > 0)
            ++alive;
    }
    return alive > 0;
}

// PORT: -[PROBattleScene scoreScreenDone]  @ 0x001079d4
void PROBattleScene::scoreScreenDone()
{
    removeChild(_scoreScreen, true);
    if (_someoneLeveledUp && !_queuedMonstersToDistributeStats.empty())
        loadStatScreen();
    else
        loadLootScreen();
}

// PORT: -[PROBattleScene statDistributionScreenDone]  @ 0x00107a50
void PROBattleScene::statDistributionScreenDone()
{
    _statScreen->removeFromParentAndCleanup(true);
    _statScreen = nullptr;
    if (_queuedMonstersToEvolve.empty())
        loadLootScreen();
    else
        executeEvolutionLogic();
}

// PORT: -[PROBattleScene attemptToRun]  @ 0x00107f24
void PROBattleScene::attemptToRun()
{
    _runningFromBattle = true;
    if (_tutorial)
        return;

    bool fail;
    PROBattleMonster* back = monsterForDirection("Back");
    if (back && lowercase(back->getPassiveSkill()) == "backdoor" && numberOfAliveMicromonInParty() == 1)
    {
        // "Backdoor" makes escaping from the last living monster likely.
        const uint32_t roll = randomUniform(100);
        createRunDialogWithText("Attempting to run...");
        fail = roll > 0x46;
    }
    else
    {
        const uint32_t roll = randomUniform(2);
        createRunDialogWithText("Attempting to run...");
        fail = (roll & 1) != 0;
    }

    if (fail)
        schedule([this](float) { failRun(); }, 0.9f, "failRun");
    else
        schedule([this](float) { successRun(); }, 0.9f, "successRun");
}

// PORT: -[PROBattleScene successRun]  @ 0x00108110
void PROBattleScene::successRun()
{
    unschedule("successRun");
    createRunDialogWithText("SUCCESS!");
    GameData::sharedData()->switches()["WonBattle"] = ax::Value("YES");

    auto* black = Sprite::create("BlackScreen.png");
    black->setPosition(screenCenter());
    addChild(black, 99999999);
    black->setOpacity(0);
    saveBattleData();
    black->runAction(Sequence::create(DelayTime::create(0.8f), FadeIn::create(0.5f),
                                      CallFunc::create([this] { goToMap(); }), nullptr));

    const float away = _usingIPad ? -1000.0f : -500.0f;
    _backMonster->runAction(MoveBy::create(1.35f, Vec2(away, away)));
    _backMonster->sprite()->runAction(FadeOut::create(0.8f));
    Audio::shared().playEffect("TransferSound.wav");
}

// PORT: -[PROBattleScene failRun]  @ 0x001084a4
void PROBattleScene::failRun()
{
    Audio::shared().playEffect("NoDialog.wav");
    unschedule("failRun");
    createRunDialogWithText("FAIL!");
    _turnManager->schedule([tm = _turnManager](float) { tm->spendTurn(); }, 0.6f, "spendTurn");
    schedule([this](float) { executeTurn(); }, 1.1f, "executeTurn");
    _battleMenu->runFailed();
}

// PORT: -[PROBattleScene createRunDialogWithText:]  @ 0x0010861c
void PROBattleScene::createRunDialogWithText(const std::string& text0)
{
    auto* box = createDialogSprite("General_Box.png");
    box->setPosition(screenCenter());
    addChild(box, 100000);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    label->setScale(0.7f);
    label->setPosition(Vec2(box->getContentSize().width * 0.5f, box->getContentSize().height * 0.5f));
    box->addChild(label, 0);

    box->setScale(0.0f);
    box->runAction(Sequence::create(ScaleTo::create(0.25f, 1.0f), DelayTime::create(0.8f),
                                    CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
}

// PORT: -[PROBattleScene killSprite:]  @ 0x0010898c
void PROBattleScene::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleScene monsterForDirection:]  @ 0x001089c0
PROBattleMonster* PROBattleScene::monsterForDirection(const std::string& direction0)
{
    if (direction0 == "Back")
        return _backMonster;
    if (direction0 == "Front")
        return _frontMonster;
    return nullptr;
}

// PORT: -[PROBattleScene getLocalPlayerPartyData]  @ 0x00108a24
ax::ValueVector& PROBattleScene::getLocalPlayerPartyData()
{
    return *_localPlayerPartyData;
}

// PORT: -[PROBattleScene removeSender:]  @ 0x00108a54
void PROBattleScene::removeSender(ax::Node* sender0)
{
    sender0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattleScene goToMap]  @ 0x00108a68
void PROBattleScene::goToMap()
{
    unschedule("goToMap");
    if (_frontMonster)
        _frontMonster->stopAllActions();
    if (_backMonster)
        _backMonster->stopAllActions();
    if (_backMonster)
        _backMonster->unloadCache();
    if (_frontMonster)
        _frontMonster->unloadCache();
    GameData::sharedData()->clearPartyStatusEffects();
    ax::Director::getInstance()->popScene();
}

// PORT: -[PROBattleScene saveBattleData]  @ 0x00108be0
void PROBattleScene::saveBattleData()
{
    auto gd = GameData::sharedData();

    // The original stores a deep copy of the battle party as the save data's party. In single player the
    // battle party already is the save data's array, so storing a copy of it would change nothing.
    ax::Value& saved = gd->playerData()["PlayerMobimon"];
    const bool same  = saved.getType() == ax::Value::Type::VECTOR && &saved.asValueVector() == _localPlayerPartyData;
    if (!same)
    {
        // Moving the old party keeps its entries in place for the monsters still on screen.
        if (saved.getType() == ax::Value::Type::VECTOR)
            _replacedParty = std::move(saved.asValueVector());
        saved = ax::Value(*_localPlayerPartyData);
    }

    gd->removeAllStatusEffectsFromParty();
    gd->removeParticipationListsFromParty();
    gd->setTempBattleTurns(_turn);
    gd->setTempBattleEnemies(_enemyAI->partySize());

    if (_captuedAMicromon)
    {
        // The save's own entry for the new monster, so that naming it later renames it in the save.
        ax::Value& list      = gd->playerData()[_capturedMicromonIsInParty ? "PlayerMobimon" : "Storage"];
        _capturedMonsterData = nullptr;
        if (list.getType() == ax::Value::Type::VECTOR && !list.asValueVector().empty() &&
            list.asValueVector().back().getType() == ax::Value::Type::MAP)
            _capturedMonsterData = &list.asValueVector().back().asValueMap();
    }
}

// PORT: -[PROBattleScene getBattleInformation]  @ 0x00108df4
ax::ValueMap& PROBattleScene::getBattleInformation()
{
    return _battleInformation;
}

// PORT: -[PROBattleScene firstAliveMicromonInPlayerParty]  @ 0x00108e04
ax::ValueMap* PROBattleScene::firstAliveMicromonInPlayerParty()
{
    if (_localPlayerPartyData->empty())
        return nullptr;
    // Stops at the first living monster; with none alive it ends on the last entry.
    ax::ValueMap* found = nullptr;
    for (size_t i = 0; i < _localPlayerPartyData->size(); ++i)
    {
        found = &(*_localPlayerPartyData)[i].asValueMap();
        if (hpOf((*_localPlayerPartyData)[i]) > 0)
        {
            setPartyMonsterIndex(static_cast<int>(i));
            break;
        }
    }
    return found;
}

// PORT: -[PROBattleScene indexOfFirstAliveMicromonInPlayerParty]  @ 0x00108ee4
int PROBattleScene::indexOfFirstAliveMicromonInPlayerParty()
{
    if (_localPlayerPartyData->empty())
        return 0;
    // With no living monster the loop ends on the last index.
    int index = 0;
    for (size_t i = 0; i < _localPlayerPartyData->size(); ++i)
    {
        index = static_cast<int>(i);
        if (hpOf((*_localPlayerPartyData)[i]) > 0)
        {
            setPartyMonsterIndex(index);
            break;
        }
    }
    return index;
}

// PORT: -[PROBattleScene backMaxStamina]  @ 0x00109010
int PROBattleScene::backMaxStamina()
{
    return objc::intValue(at(asMap(at(_backMonster->getInstanceData(), "Stats")), "MAXEP"));
}

// PORT: -[PROBattleScene backStamina]  @ 0x00109074
int PROBattleScene::backStamina()
{
    return objc::intValue(at(asMap(at(_backMonster->getInstanceData(), "Stats")), "EP"));
}

// PORT: -[PROBattleScene rebootDeadMicromon]  @ 0x00109140
void PROBattleScene::rebootDeadMicromon()
{
    unschedule("rebootDeadMicromon");
    PROBattleMonster* dead = deadMonster();
    const ax::Vec2 base    = getBasePositionForDirection(dead->getDirection());
    spawnTextAtWithStringWithColorAndSize(Vec2(base.x, base.y + (_usingIPad ? 160.0f : 80.0f)), "REBOOT!!",
                                          ax::Color3B(255, 255, 255), 42.0f);
    dead->playReviveAnimation();

    // The monster comes back with 40% of its maximum HP.
    ax::ValueMap& instance  = dead->getInstanceData();
    const int maxHP         = objc::intValue(at(asMap(at(instance, "Stats")), "MAXHP"));
    statsOf(instance)["HP"] = ax::Value(static_cast<int>(static_cast<double>(maxHP) * 0.4));
    schedule([this](float) { executeTurn(); }, 0.35f, "executeTurn");
    _backStatus->loadWithData(_backMonster->getInstanceData());
    _frontStatus->loadWithData(_frontMonster->getInstanceData());
}

// PORT: -[PROBattleScene numberOfAliveMicromonInParty]  @ 0x00109448
int PROBattleScene::numberOfAliveMicromonInParty()
{
    int alive = 0;
    for (const ax::Value& monster : *_localPlayerPartyData)
    {
        if (hpOf(monster) > 0)
            ++alive;
    }
    return alive;
}

// PORT: -[PROBattleScene cannotRunFromTrainerBattle]  @ 0x00109544
void PROBattleScene::cannotRunFromTrainerBattle()
{
    // Running is only refused while the monster can still afford one of its skills.
    bool canAttack               = false;
    const ax::ValueMap& instance = _backMonster->getInstanceData();
    const int stamina            = objc::intValue(at(asMap(at(instance, "Stats")), "EP"));
    for (const ax::Value& skill : asList(at(instance, "Skills")))
    {
        const ax::ValueMap& data = asMap(at(GameData::sharedData()->skillsData(), objc::str(skill)));
        if (objc::intValue(at(data, "EP")) < stamina)
        {
            canAttack = true;
            break;
        }
    }

    if (!_multiplayerBattle && !canAttack)
    {
        // Out of stamina: the turn is simply spent.
        _backMonster->toggleTurnRing(false);
        _frontMonster->toggleTurnRing(false);
        _backStatus->stopMoving();
        _frontStatus->stopMoving();
        _turnManager->schedule([tm = _turnManager](float) { tm->spendTurn(); }, 0.4f, "spendTurn");
        schedule([this](float) { executeTurn(); }, 0.5f, "executeTurn");
        for (ax::Node* node : std::initializer_list<ax::Node*>{_captureBase, _captureButton, _battleMenu, _staminaLabel,
                                                               _staminaBarBackground, _staminaBar})
        {
            if (node)
                node->setVisible(false);
        }
        return;
    }

    disableAllInteractions();
    Audio::shared().playEffect("UI Error.wav");
    auto* dialog = createDialogSprite("General_Dialog_Clear.png");
    dialog->setPosition(screenCenter());
    dialog->setTag(0x1e1b9);
    addChild(dialog, 100000);

    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", "You can't run from a tamer battle!");
    label->setPosition(Vec2(dialog->getContentSize().width * 0.5f - (_usingIPad ? 16.0f : 8.0f),
                            dialog->getContentSize().height * 0.5f + (_usingIPad ? 24.0f : 12.0f)));
    dialog->addChild(label, 0);
    label->setScale(0.55f);
    schedule([this](float) { enableAllInteractions(); }, 1.5f, "enableAllInteractions");
}

// PORT: -[PROBattleScene lootLayerNextButtonPressed]  @ 0x0010a310
void PROBattleScene::lootLayerNextButtonPressed()
{
    unschedule("lootLayerNextButtonPressed");
    if (_lootLayer)
    {
        _lootLayer->removeFromParentAndCleanup(true);
        _lootLayer = nullptr;
    }
    saveBattleData();
    _backStatus->setVisible(false);
    _postScreen = mm::create<PROBattlePostScreen>([&](PROBattlePostScreen* o) { return o->initWithMode("Normal"); });
    _postScreen->setPosition(Vec2::ZERO);
    for (ax::Node* node :
         std::initializer_list<ax::Node*>{_staminaLabel, _staminaBar, _staminaBarBackground, _battleMenu})
    {
        if (node)
            node->setVisible(false);
    }
    addChild(_postScreen, 999999999);
}

// PORT: -[PROBattleScene healBackMicromonHPFor:]  @ 0x0010b620
void PROBattleScene::healBackMicromonHPFor(int for0)
{
    _backMonster->healHPBy(for0);
    _backStatus->loadWithData(_backMonster->getInstanceData());
}

// PORT: -[PROBattleScene healBackMicromonStaminaFor:]  @ 0x0010b67c
void PROBattleScene::healBackMicromonStaminaFor(int for0)
{
    _backMonster->healStaminaBy(for0);
    loadStaminaBar();
}

}  // namespace mm
