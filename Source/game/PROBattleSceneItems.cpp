#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

// PROBattleScene methods: Items (split by tools/codegen/split_class.py)

namespace mm
{
namespace
{
const ax::ValueVector kNoEffects;

// The "Effects" list of an item in the items table.
const ax::ValueVector& itemEffects(const std::string& item)
{
    const ax::Value& entry = at(GameData::sharedData()->itemsData(), item);
    if (entry.getType() != ax::Value::Type::MAP)
        return kNoEffects;
    const ax::Value& effects = at(asMap(entry), "Effects");
    return effects.getType() == ax::Value::Type::VECTOR ? asList(effects) : kNoEffects;
}

// Uses up one of an item.
void consumeItem(const std::string& item)
{
    ax::ValueMap& items = GameData::sharedData()->itemsData();
    auto it             = items.find(item);
    if (it == items.end() || it->second.getType() != ax::Value::Type::MAP)
        return;
    ax::ValueMap& entry = it->second.asValueMap();
    entry["Amount"]     = ax::Value(objc::intValue(at(entry, "Amount")) - 1);
}

// The "Stats" table of a monster's data, or null when it has none.
ax::ValueMap* statsOf(ax::ValueMap& data)
{
    auto it = data.find("Stats");
    if (it == data.end() || it->second.getType() != ax::Value::Type::MAP)
        return nullptr;
    return &it->second.asValueMap();
}

int statOf(const ax::ValueMap& data, const std::string& key)
{
    return objc::intValue(at(asMap(at(data, "Stats")), key));
}

void reloadStatus(PROBattleStatus* status, PROBattleMonster* monster)
{
    if (status && monster)
        status->loadWithData(monster->getInstanceData());
}

void setShown(ax::Node* node, bool shown)
{
    if (node)
        node->setVisible(shown);
}
}  // namespace

// PORT: -[PROBattleScene loadCaptureButton]  @ 0x000f4944
void PROBattleScene::loadCaptureButton()
{
    auto* menu = ax::Menu::create();
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100);

    _captureButton = ax::MenuItemImage::create("PROBattleCaptureButton1.png", "PROBattleCaptureButton2.png",
                                               [this](ax::Object*) { captureButtonPressed(); });
    _captureButton->setAnchorPoint(Vec2::ZERO);
    const float k = _usingIPad ? 2.0f : 1.0f;
    const float w = winSize().width;
    // The button hugs the right edge; the taller screen leaves more room for the hand grip.
    const float inset = GameData::sharedData()->iphone5() ? 0x113 : 0xe9;
    _captureButton->setPosition(Vec2(w - inset * k, 0x13 * k));
    menu->addChild(_captureButton, 0);

    _captureBase = ax::Sprite::create("PROBattleCaptureButtonBase.png");
    _captureBase->setAnchorPoint(Vec2::ZERO);
    _captureBase->setPosition(Vec2(_captureButton->getPositionX() - 4 * k, 0x11 * k));
    addChild(_captureBase, 99);

    // Counts the capture attempts left; the number is updated after each attempt.
    auto* label = ax::Label::createWithBMFont("KarnivoreBlack22.fnt", "3");
    label->setPosition(Vec2(_captureButton->getContentSize().width * 0.5f, _usingIPad ? 18.0f : 9.0f));
    _captureButton->addChild(label, 10);
    label->setTag(0x7b);
}

// PORT: -[PROBattleScene captureButtonPressed]  @ 0x000f4f30
void PROBattleScene::captureButtonPressed()
{
    if (_tutorial && _tutorial->step() == 0x16)
    {
        zoom(0);
        _tutorial->nextStep();
    }
    if (_battleMenu->getPartySelector() || _battleMenu->getItemSelector() || _runningFromBattle || _captureAttempts > 2)
        return;
    zoom(0);
    Audio::shared().playEffect("UI Select Option.wav");
    if (_chipsSelector)
    {
        _chipsSelector->removeFromParentAndCleanup(true);
        setChipsSelector(nullptr);
    }
    auto* chips = mm::create<PROBattleChips>([&](PROBattleChips* o) {
        return o->initWithChanceForAAndChanceForBAndCategory(
            captureChancesUsingChipOfLevel(1), captureChancesUsingChipOfLevel(2),
            objc::uppercaseString(at(_frontMonster->getCoreData(), "Category")));
    });
    setChipsSelector(chips);
    _chipsSelector->setPosition(Vec2::ZERO);
    addChild(_chipsSelector, 10000);

    setShown(_captureBase, false);
    setShown(_commentary, false);
    setShown(_captureButton, false);
    setShown(_battleMenu, false);
    setShown(_staminaLabel, false);
    setShown(_staminaBarBackground, false);
    setShown(_staminaBar, false);
}

// PORT: -[PROBattleScene cancelChipsSelector]  @ 0x000f5240
void PROBattleScene::cancelChipsSelector()
{
    if (_chipsSelector)
    {
        _chipsSelector->removeFromParentAndCleanup(true);
        setChipsSelector(nullptr);
    }
    setShown(_captureBase, true);
    setShown(_commentary, true);
    setShown(_captureButton, true);
    setShown(_battleMenu, true);
    setShown(_staminaLabel, true);
    setShown(_staminaBarBackground, true);
    setShown(_staminaBar, true);
    zoom(1);
}

// PORT: -[PROBattleScene executeItemNamed:from:]  @ 0x000f8b80
void PROBattleScene::executeItemNamedFrom(const std::string& named0, const std::string& from1)
{
    _tempInfo["InterpretItemUser"] = ax::Value(from1);
    _tempInfo["InterpretItemName"] = ax::Value(named0);
    attemptToUseItemFromCalled(from1, named0);
}

// PORT: -[PROBattleScene reviveMonsterWithData:]  @ 0x000f9468
void PROBattleScene::reviveMonsterWithData(ax::ValueMap& data0)
{
    Audio::shared().playEffect("Recover2.wav");
    ax::ValueMap* stats = statsOf(data0);
    if (stats && objc::intValue(at(*stats, "HP")) < 1)
    {
        const int maxHP = objc::intValue(at(*stats, "MAXHP"));
        const int maxEP = objc::intValue(at(*stats, "MAXEP"));
        int hp          = static_cast<int>((static_cast<double>(maxHP) / 100.0) *
                                           static_cast<double>(_tempHPPercentageRecoveredWhenRevived));
        int ep          = static_cast<int>((static_cast<double>(maxEP) / 100.0) *
                                           static_cast<double>(_tempStaminaPercentageRecoveredWhenRevived));
        (*stats)["HP"]  = ax::Value(hp < 1 ? 1 : hp);
        (*stats)["EP"]  = ax::Value(ep < 1 ? 1 : ep);
        auto effects    = data0.find("Effects");
        if (effects != data0.end() && effects->second.getType() == ax::Value::Type::VECTOR)
            effects->second.asValueVector().clear();
    }
    schedule([this](float) { resumeAfterRevivingMonster(); }, 1.0f, "resumeAfterRevivingMonster");
    if (auto* selector = _battleMenu->getPartySelector())
    {
        selector->loadMenu();
        selector->modifyMenuWithEnabledValue(selector->getMenu(), false);
    }
    _battleMenu->schedule([menu = _battleMenu](float) { menu->closePartySelector(); }, 1.0f, "closePartySelector");
}

// PORT: -[PROBattleScene resumeAfterRevivingMonster]  @ 0x000f9720
void PROBattleScene::resumeAfterRevivingMonster()
{
    unschedule("resumeAfterRevivingMonster");
    consumeItem(_tempRevivalItemBeingUsed);
    reloadStatus(_backStatus, monsterForDirection("Back"));
    reloadStatus(_frontStatus, monsterForDirection("Front"));
    _turnManager->spendTurn();
    schedule([this](float) { executeTurn(); }, 0.2f, "executeTurn");
}

// PORT: -[PROBattleScene interpretItemOnMonsterData:called:]  @ 0x000fe710
void PROBattleScene::interpretItemOnMonsterDataCalled(ax::ValueMap& data0, const std::string& called1)
{
    Audio::shared().playEffect("UI Select Option.wav");
    // Copied, because the effects of the monster (not the item's) may change while this runs.
    const ax::ValueVector effects = itemEffects(called1);
    for (const ax::Value& effectValue : effects)
    {
        const ax::ValueMap& effect = asMap(effectValue);
        const std::string type     = objc::str(at(effect, "Type"));
        if (type == "HEALHP")
        {
            ax::ValueMap* stats = statsOf(data0);
            if (!stats)
                continue;
            int value      = objc::intValue(at(effect, "Value"));
            int hp         = objc::intValue(at(*stats, "HP"));
            int maxHP      = objc::intValue(at(*stats, "MAXHP"));
            (*stats)["HP"] = ax::Value(maxHP < value + hp ? maxHP : value + hp);
        }
        else if (type == "HEALSTAMINA")
        {
            ax::ValueMap* stats = statsOf(data0);
            if (!stats)
                continue;
            int value      = objc::intValue(at(effect, "Value"));
            int ep         = objc::intValue(at(*stats, "EP"));
            int maxEP      = objc::intValue(at(*stats, "MAXEP"));
            (*stats)["EP"] = ax::Value(maxEP < value + ep ? maxEP : value + ep);
        }
        else if (type == "HEALSTATUS")
        {
            const std::string status = objc::str(at(effect, "Value"));
            auto list                = data0.find("Effects");
            if (list == data0.end() || list->second.getType() != ax::Value::Type::VECTOR)
                continue;
            ax::ValueVector& active = list->second.asValueVector();
            for (auto it = active.begin(); it != active.end();)
            {
                if (objc::str(at(asMap(*it), "Name")) == status)
                    it = active.erase(it);
                else
                    ++it;
            }
        }
        else if (type == "Revive")
        {
            _tempHPPercentageRecoveredWhenRevived      = objc::floatValue(at(effect, "HP_Percentage"));
            _tempStaminaPercentageRecoveredWhenRevived = objc::floatValue(at(effect, "Stamina_Percentage"));
            _tempRevivalItemBeingUsed                  = called1;
            reviveMonsterWithData(data0);
        }
    }
}

// PORT: -[PROBattleScene attemptToUseItemFrom:called:]  @ 0x000fed70
void PROBattleScene::attemptToUseItemFromCalled(const std::string& from0, const std::string& called1)
{
    _tempItemUsageInfo["User"] = ax::Value(from0);
    _tempItemUsageInfo["Item"] = ax::Value(called1);
    schedule([this](float) { attemptToUseItem(); }, 0.2f, "attemptToUseItem");
}

// PORT: -[PROBattleScene attemptToUseItem]  @ 0x000fede8
void PROBattleScene::attemptToUseItem()
{
    unschedule("attemptToUseItem");
    const std::string item   = objc::str(at(_tempItemUsageInfo, "Item"));
    const std::string target = objc::str(at(asMap(at(GameData::sharedData()->itemsData(), item)), "Target"));
    if (objc::str(at(_tempItemUsageInfo, "User")) != "Back")
    {
        // The enemy trainer uses the item on its current monster.
        if (objc::intValue(at(_battleInformation, "BattleType")) == 1)
        {
            interpretItemOnMonsterDataCalled(_enemyAI->currentMicromon(), item);
            _turnManager->spendTurn();
            schedule([this](float) { executeTurn(); }, 1.0f, "executeTurn");
        }
    }
    else
    {
        _battleMenu->runFailed();
        if (isCaptureItem(item))
        {
            attemptToCaptureMicromonWithChancesAndChipNamed(
                getCaptureChancesUsingChipNamedAndElement(item, chipElementForItem(item)), item);
            consumeItem(item);
        }
        else if (target == "Single")
        {
            if (isRevivalItem(item))
            {
                storeRevivalItemTempDataWithItem(item);
                _battleMenu->loadPartySelectorWithMode("Revive");
            }
            else
                _battleMenu->loadPartySelectorWithMode("CommonItem");
            _battleMenu->getPartySelector()->setItemName(item);
        }
        else if (target == "Party")
        {
            _battleMenu->loadPartySelectorWithMode("PartyWideItem");
            _battleMenu->getPartySelector()->setItemName(item);
        }
    }
    reloadStatus(_backStatus, monsterForDirection("Back"));
    reloadStatus(_frontStatus, monsterForDirection("Front"));
}

// PORT: -[PROBattleScene monsterChosenForItem:]  @ 0x000ff280
void PROBattleScene::monsterChosenForItem(ax::ValueMap& item0)
{
    const std::string used = objc::str(at(_tempItemUsageInfo, "Item"));
    interpretItemOnMonsterDataCalled(item0, used);
    consumeItem(used);
    reloadStatus(_backStatus, monsterForDirection("Back"));
    reloadStatus(_frontStatus, monsterForDirection("Front"));
    loadStaminaBar();
    _turnManager->spendTurn();
    schedule([this](float) { executeTurn(); }, 1.4f, "executeTurn");
    if (auto* selector = _battleMenu->getPartySelector())
    {
        selector->refreshBars();
        selector->modifyMenuWithEnabledValue(selector->getMenu(), false);
    }
    _battleMenu->schedule([menu = _battleMenu](float) { menu->closePartySelector(); }, 1.4f, "closePartySelector");
}

// PORT: -[PROBattleScene confirmedPartyWideItemUse:]  @ 0x000ff5a8
void PROBattleScene::confirmedPartyWideItemUse(const std::string& use0)
{
    consumeItem(use0);
    ax::Value& party = GameData::sharedData()->playerData()["PlayerMobimon"];
    if (party.getType() == ax::Value::Type::VECTOR)
    {
        for (ax::Value& monster : party.asValueVector())
            if (monster.getType() == ax::Value::Type::MAP)
                interpretItemOnMonsterDataCalled(monster.asValueMap(), use0);
    }
    schedule([this](float) { executeTurn(); }, 1.0f, "executeTurn");
}

// PORT: -[PROBattleScene attemptToCaptureMicromonWithChances:andChipNamed:]  @ 0x0010177c
void PROBattleScene::attemptToCaptureMicromonWithChancesAndChipNamed(float chances0, const std::string& named1)
{
    if (_chipsSelector)
    {
        _chipsSelector->removeFromParentAndCleanup(true);
        setChipsSelector(nullptr);
    }
    // The tutorial capture always succeeds.
    const bool inTutorial = _tutorial != nullptr;
    _captureAttempts += 1;
    if (auto* label = dynamic_cast<ax::Label*>(_captureButton->getChildByTag(0x7b)))
        label->setString(nsformat("%d", 3 - _captureAttempts));
    _alreadyAttemptedToCapture = true;
    _captureButton->setOpacity(0x78);
    _captureButton->setEnabled(false);
    const float effectiveChances = inTutorial ? 100.0f : chances0;
    loadCommentaryWithText("Attempting to capture!");
    hideInterfaceForCapture();
    _frontMonster->doBlueRecallAnimation();
    ax::ValueMap& target = _frontMonster->getInstanceData();
    GameData::sharedData()->setLevelOfMonsterToCapture(statOf(target, "LEVEL"));
    GameData::sharedData()->setGrowthOfMonsterToCapture(statOf(target, "GROWTH"));
    auto* attempt = mm::create<PROBattleCaptureAttempt>([&](PROBattleCaptureAttempt* o) {
        return o->initWithChipItemNameAndChancesAndMicromonName(named1, effectiveChances,
                                                                objc::str(at(target, "Name")));
    });
    attempt->setPosition(Vec2::ZERO);
    addChild(attempt, 100000);
    _backMonster->toggleTurnRing(false);
    _backStatus->stopMoving();
}

// PORT: -[PROBattleScene captureMonster]  @ 0x00101ae8
void PROBattleScene::captureMonster()
{
    unschedule("captureMonster");
    GameData* gd                = GameData::sharedData();
    gd->switches()["WonBattle"] = ax::Value("YES");
    loadCommentaryWithText("Capture successful!");
    _frontMonster->sprite()->runAction(ax::FadeTo::create(0.5f, 0));

    ax::ValueMap& front    = monsterForDirection("Front")->getInstanceData();
    const std::string name = objc::str(at(front, "Name"));
    ax::ValueMap caught    = gd->generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(
        name, statOf(front, "LEVEL"), statOf(front, "GROWTH"), false);
    _captuedAMicromon = true;
    if (objc::count(at(gd->playerData(), "PlayerMobimon")) < 6)
    {
        // The party moves into a copy that includes the new monster, as in the original.
        ax::ValueVector party = *_localPlayerPartyData;
        party.push_back(ax::Value(caught));
        _multiplayerPartyCopy      = std::move(party);
        _localPlayerPartyData      = &_multiplayerPartyCopy;
        _capturedMicromonIsInParty = true;
        gd->setCapturedIsInParty(true);
    }
    else
    {
        gd->healMicromon(front);
        ax::Value& storage = gd->playerData()["Storage"];
        if (storage.getType() != ax::Value::Type::VECTOR)
            storage = ax::Value(ax::ValueVector());
        storage.asValueVector().push_back(ax::Value(caught));
        _capturedMicromonIsInParty = false;
        gd->setCapturedIsInParty(false);
    }
    if (gd->boolForSwitch("CanLeaveResearch"))
    {
        // The tutorial monster doesn't count towards the dex.
        if (objc::lowercaseString(at(front, "Name")) != "b002")
        {
            ax::Value& dex = gd->playerData()["CapturedMicromon"];
            if (dex.getType() != ax::Value::Type::VECTOR)
                dex = ax::Value(ax::ValueVector());
            if (!objc::containsObject(dex, at(front, "Name")))
                dex.asValueVector().push_back(at(front, "Name"));
        }
    }
    if (!_tutorial)
    {
        _enemyAI->healParty();
        saveBattleData();
    }
    schedule([this](float) { beginCaughtMonsterSequence(); }, 1.8f, "beginCaughtMonsterSequence");
}

// PORT: -[PROBattleScene failToCaptureMonster]  @ 0x00101fc0
void PROBattleScene::failToCaptureMonster()
{
    unschedule("failToCaptureMonster");
    loadCommentaryWithText("Failed to capture!");
    showInterface();
    setShown(_captureBase, false);
    setShown(_captureButton, false);
    setShown(_battleMenu, false);
    setShown(_staminaLabel, false);
    setShown(_staminaBarBackground, false);
    setShown(_staminaBar, false);
    _frontMonster->doRecallAnimation();
    _frontMonster->sprite()->runAction(
        ax::Sequence::create(ax::DelayTime::create(0.55f), ax::FadeTo::create(0.05f, 0xff), nullptr));
    reloadStatus(_backStatus, monsterForDirection("Back"));
    reloadStatus(_frontStatus, monsterForDirection("Front"));
    _turnManager->spendTurn();
    schedule([this](float) { executeTurn(); }, 0.35f, "executeTurn");
}

// PORT: -[PROBattleScene storeRevivalItemTempDataWithItem:]  @ 0x00102ab8
void PROBattleScene::storeRevivalItemTempDataWithItem(const std::string& item0)
{
    _tempRevivalItemBeingUsed = item0;
    for (const ax::Value& effectValue : itemEffects(item0))
    {
        const ax::ValueMap& effect = asMap(effectValue);
        if (objc::str(at(effect, "Type")) == "Revive")
        {
            _tempHPPercentageRecoveredWhenRevived      = objc::floatValue(at(effect, "HP_Percentage"));
            _tempStaminaPercentageRecoveredWhenRevived = objc::floatValue(at(effect, "Stamina_Percentage"));
            break;
        }
    }
}

// PORT: -[PROBattleScene getCaptureChancesUsingChipNamed:andElement:]  @ 0x0010748c
float PROBattleScene::getCaptureChancesUsingChipNamedAndElement(const std::string& named0, const std::string& element1)
{
    // The tutorial's chips always work.
    if (_tutorial)
        return 100.0f;
    return captureChancesUsingChipOfLevel(1);
}

// PORT: -[PROBattleScene reviveCancelled]  @ 0x001074b8
void PROBattleScene::reviveCancelled()
{
    _battleMenu->showPrimaryMenu();
}

// PORT: -[PROBattleScene itemCancelled]  @ 0x0010756c
void PROBattleScene::itemCancelled()
{
    _battleMenu->showPrimaryMenu();
}

// PORT: -[PROBattleScene isRevivalItem:]  @ 0x00107620
bool PROBattleScene::isRevivalItem(const std::string& item0)
{
    for (const ax::Value& effect : itemEffects(item0))
        if (objc::str(at(asMap(effect), "Type")) == "Revive")
            return true;
    return false;
}

// PORT: -[PROBattleScene isCaptureItem:]  @ 0x00107750
bool PROBattleScene::isCaptureItem(const std::string& item0)
{
    for (const ax::Value& effect : itemEffects(item0))
        if (objc::str(at(asMap(effect), "Type")) == "Capture")
            return true;
    return false;
}

// PORT: -[PROBattleScene chipElementForItem:]  @ 0x00107880
std::string PROBattleScene::chipElementForItem(const std::string& item0)
{
    for (const ax::Value& effect : itemEffects(item0))
        if (objc::str(at(asMap(effect), "Type")) == "Capture")
            return objc::str(at(asMap(effect), "Element"));
    return "ERROR";
}

// PORT: -[PROBattleScene hideInterfaceForCapture]  @ 0x00107da0
void PROBattleScene::hideInterfaceForCapture()
{
    setShown(_battleMenu, false);
    setShown(_backStatus, false);
    setShown(_staminaBar, false);
    setShown(_staminaLabel, false);
    setShown(_staminaBarBackground, false);
}

// PORT: -[PROBattleScene getBasicCaptureChance]  @ 0x0010a154
float PROBattleScene::getBasicCaptureChance()
{
    ax::ValueMap& data = _frontMonster->getInstanceData();
    const int maxHP    = statOf(data, "MAXHP");
    const int hp       = statOf(data, "HP");
    return static_cast<float>((15.0 - (15.0 / static_cast<double>(maxHP)) * static_cast<double>(hp)) + 15.0);
}

// PORT: -[PROBattleScene disableCaptureButton]  @ 0x0010a224
void PROBattleScene::disableCaptureButton()
{
    _captureButton->setEnabled(false);
    _captureButton->setOpacity(0x78);
}

// PORT: -[PROBattleScene enableCaptureButton]  @ 0x0010a264
void PROBattleScene::enableCaptureButton()
{
    if (_tutorial && _alreadyAttemptedToCapture)
    {
        _captureButton->setEnabled(false);
        _captureButton->setOpacity(0x78);
        return;
    }
    if (_captureAttempts < 3)
    {
        _captureButton->setEnabled(true);
        _captureButton->setOpacity(0xff);
    }
}

// PORT: -[PROBattleScene captureChancesUsingChipOfLevel:]  @ 0x0010b6b8
float PROBattleScene::captureChancesUsingChipOfLevel(int level0)
{
    // Base chance by monster category, for a level 1 and a level 2+ chip.
    const bool strong          = level0 >= 2;
    const std::string category = objc::uppercaseString(at(_frontMonster->getCoreData(), "Category"));
    float chance;
    if (category == "A")
        chance = strong ? 100.0f : 80.0f;
    else if (category == "B")
        chance = strong ? 100.0f : 70.0f;
    else if (category == "C")
        chance = 50.0f;
    else if (category == "E")
        chance = strong ? 30.0f : 10.0f;
    else if (category == "F")
        chance = strong ? 30.0f : 2.0f;
    else if (category == "G")
        chance = strong ? 30.0f : 1.0f;
    else
        chance = strong ? 30.0f : 20.0f;  // D, and anything unknown

    // A monster that is still healthy resists.
    ax::ValueMap& data = _frontMonster->getInstanceData();
    const float hp     = objc::floatValue(at(asMap(at(data, "Stats")), "HP"));
    const float maxHP  = objc::floatValue(at(asMap(at(data, "Stats")), "MAXHP"));
    if (static_cast<double>(hp) * (100.0 / static_cast<double>(maxHP)) > 30.0)
        chance *= 0.75f;
    return chance;
}

}  // namespace mm
