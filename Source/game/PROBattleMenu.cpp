#include "game/PROBattleMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleMenu init]  @ 0x001157e0
bool PROBattleMenu::init()
{
    if (!ax::Node::init())
        return false;
    _menuActive = false;
    _activeSkills.clear();
    _usingIPad = GameData::sharedData()->ipad();
    this->loadPrimaryMenu();
    schedule([this](float) { updateSkillButtonPress(); }, 0.1f, "updateSkillButtonPress");
    return true;
}

// PORT: -[PROBattleMenu updateSkillButtonPress]  @ 0x001158c8
void PROBattleMenu::updateSkillButtonPress()
{
    if (!_menuActive)
        return;
    // Skill buttons the active monster can't pay for (or that are being pressed) are dimmed.
    int index = 0;
    for (auto* child : _skillsMenu->getChildren())
    {
        const int i = index++;
        auto* item  = dynamic_cast<MenuItem*>(child);
        if (!item || i >= static_cast<int>(_activeSkills.size()))
            continue;
        auto* icon = item->getChildByTag(0xf);
        if (!icon)
            continue;
        if (item->isSelected())
        {
            icon->setOpacity(0x1e);
            continue;
        }
        const auto& skill = asMap(at(GameData::sharedData()->skillsData(), at(_activeSkills, i).asString()));
        const int cost    = at(skill, "EP").asInt();
        icon->setOpacity(battleScene()->backStamina() < cost ? 0x1e : 0xff);
    }
    // Items are unusable while the active monster carries a retribution buffer.
    if (battleScene()->backHasRetributionBuffer())
    {
        _itemsButton->setEnabled(false);
        _itemsButton->setOpacity(0x1e);
    }
    else
    {
        _itemsButton->setEnabled(true);
        _itemsButton->setOpacity(0xff);
    }
}

// PORT: -[PROBattleMenu disableAllButtonsExceptFor:]  @ 0x00115b84
void PROBattleMenu::disableAllButtonsExceptFor(const std::string& for0)
{
    GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, true);
    const std::string which = mm::lowercase(for0);

    const bool party = which == "party";
    _partyButton->setNormalImage(
        Sprite::create(party ? "PROBattleMenuTeamNormal.png" : "PROBattleMenuTeamDisabled.png"));
    _partyButton->setEnabled(party);

    const bool items = which == "items";
    _itemsButton->setNormalImage(Sprite::create(items ? "PROBattleMenuBagNormal.png" : "PROBattleMenuBagDisabled.png"));
    _itemsButton->setEnabled(items);

    const bool run = which == "run";
    _runButton->setNormalImage(Sprite::create(run ? "PROBattleMenuRunNormal.png" : "PROBattleMenuRunDisabled.png"));
    _runButton->setEnabled(run);

    if (which == "first_skill")
    {
        // Only the first skill slot stays usable.
        if (auto* first = dynamic_cast<MenuItem*>(_skillsMenu->getChildByTag(0)))
        {
            first->setOpacity(0xff);
            first->setEnabled(true);
            if (auto* icon = first->getChildByTag(0xf))
                icon->setOpacity(0xff);
        }
    }
    else
    {
        for (auto* child : _skillsMenu->getChildren())
        {
            child->setOpacity(100);
            if (auto* item = dynamic_cast<MenuItem*>(child))
                item->setEnabled(false);
            if (auto* icon = child->getChildByTag(0xf))
                icon->setOpacity(100);
        }
    }
}

// PORT: -[PROBattleMenu loadPrimaryMenu]  @ 0x00115f8c
void PROBattleMenu::loadPrimaryMenu()
{
    const Size ws  = winSize();
    const float sc = _usingIPad ? 2.0f : 1.0f;

    _primaryPanel = Sprite::create("PROBattlePrimaryMenuPanel.png");
    _primaryPanel->setAnchorPoint(Vec2(1.0f, 0.0f));
    _primaryPanel->setPosition(Vec2(ws.width, _usingIPad ? 34.0f : 17.0f));
    addChild(_primaryPanel, 0);
    _primaryPanel->setTag(0x19);

    _primaryMenu = Menu::create();
    _primaryMenu->setPosition(Vec2::ZERO);

    _itemsButton = MenuItemImage::create("PROBattleMenuBagDisabled.png", "PROBattleMenuBagPressed.png",
                                         [this](ax::Object* sender) { primaryButtonPressed(sender); });
    _runButton   = MenuItemImage::create("PROBattleMenuRunDisabled.png", "PROBattleMenuRunPressed.png",
                                         [this](ax::Object* sender) { primaryButtonPressed(sender); });
    _partyButton = MenuItemImage::create("PROBattleMenuTeamDisabled.png", "PROBattleMenuTeamPressed.png",
                                         [this](ax::Object* sender) { partyButtonPressed(sender); });
    _itemsButton->setTag(0xb);
    _runButton->setTag(0xc);
    _partyButton->setTag(0xd);
    _primaryMenu->addChild(_partyButton, 0);
    _primaryMenu->addChild(_itemsButton, 0);
    _primaryMenu->addChild(_runButton, 0);
    _primaryMenu->alignItemsHorizontallyWithPadding(1.0f);
    _primaryMenu->setPosition(Vec2(ws.width - 70.0f * sc, -150.0f * sc));
    addChild(_primaryMenu, 1);
    GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, false);

    // The party button sits half a point lower than the layout puts it.
    const Vec2 partyPos = _partyButton->getPosition();
    _partyButton->setPosition(Vec2(partyPos.x, partyPos.y - 0.5f));
    this->showPrimaryMenu();

    _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagDisabled.png"));
    _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamDisabled.png"));
    _runButton->setNormalImage(Sprite::create("PROBattleMenuRunDisabled.png"));
    _menuActive = false;
}

// PORT: -[PROBattleMenu loadPartySelectorWithMode:]  @ 0x001163dc
void PROBattleMenu::loadPartySelectorWithMode(const std::string& mode0)
{
    auto* tutorial = battleScene()->tutorial();
    if (tutorial && tutorial->step() == 0x12)
    {
        tutorial->nextStep();
        _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
    }
    if (_partySelector)
    {
        _partySelector->removeFromParentAndCleanup(true);
        _partySelector = nullptr;
    }
    _partySelector =
        mm::create<PROBattlePartySelector>([&](PROBattlePartySelector* o) { return o->initWithMode(mode0); });
    _partySelector->setPosition(Vec2::ZERO);
    _partySelector->setTag(0x4bc);
    addChild(_partySelector, 10);

    const std::string lower = mm::lowercase(mode0);
    if (lower == "forced")
        GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, false);
    if (lower == "commonitem")
    {
        _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagDisabled.png"));
        _runButton->setNormalImage(Sprite::create("PROBattleMenuRunDisabled.png"));
    }
    if (lower == "commonitem" || lower == "revive")
        _partyButton->setEnabled(true);

    tutorial = battleScene()->tutorial();
    if (tutorial && tutorial->step() == 0x13)
    {
        _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
        const Size ws  = winSize();
        const float sc = _usingIPad ? 2.0f : 1.0f;
        tutorial->createSpriteWithFileAtWithMovementAndTag("TutorialArrow2.png",
                                                           Vec2(ws.width - 120.0f * sc, 260.0f * sc), 0x354, 2);
    }
}

// PORT: -[PROBattleMenu loadItemSelector]  @ 0x001167ec
void PROBattleMenu::loadItemSelector()
{
    _itemSelector = mm::create<PROBattleItemSelector>();
    _itemSelector->setPosition(Vec2::ZERO);
    addChild(_itemSelector, 10);
    GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, true);
    // Only the bag button stays pressable, to close the selector again.
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xb))->setEnabled(true);
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xc))->setEnabled(false);
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xd))->setEnabled(false);
    this->modifyMenuWithEnabledValue(_skillsMenu, false);
    _itemsButton->setEnabled(true);
    _menuActive = true;
}

// PORT: -[PROBattleMenu loadSkillsMenuWithSkills:andPassive:]  @ 0x00116948
void PROBattleMenu::loadSkillsMenuWithSkillsAndPassive(const ax::ValueVector& skills0, const std::string& passive1)
{
    const float sc = _usingIPad ? 2.0f : 1.0f;
    _activeSkills.clear();
    _activeSkills.insert(_activeSkills.end(), skills0.begin(), skills0.end());
    if (_skillsMenu)
    {
        _skillsMenu->removeFromParentAndCleanup(true);
        _skillsMenu = nullptr;
    }
    if (_skillsPanel)
    {
        _skillsPanel->removeFromParentAndCleanup(true);
        _skillsPanel = nullptr;
    }
    _skillsMenu  = Menu::create();
    _skillsPanel = Sprite::create("PROBattleSkillsPanel.png");
    _skillsPanel->setAnchorPoint(Vec2::ZERO);
    _skillsPanel->setPosition(Vec2(0.0f, _usingIPad ? 32.0f : 16.0f));
    addChild(_skillsPanel, 4);
    addChild(_skillsMenu, 5);

    const int skillCount = static_cast<int>(skills0.size());
    for (int i = 0; i < 5; i++)
    {
        const char* normal;
        const char* selected;
        if (i < 4)
        {
            if (i < skillCount)
            {
                normal   = "PROBattleActiveSkillSlot1.png";
                selected = "PROBattleActiveSkillSlot2.png";
            }
            else
            {
                normal = selected = "PROBattleActiveSkillEmpty.png";
            }
        }
        else if (passive1.empty())
        {
            normal = selected = "PROBattlePassiveSkillEmpty.png";
        }
        else
        {
            normal   = "PROBattlePassiveSkillSlot1.png";
            selected = "PROBattlePassiveSkillSlot2.png";
        }
        auto* slot = MenuItemImage::create(normal, selected, [this](ax::Object* sender) { skillSlotChosen(sender); });
        _skillsMenu->addChild(slot, 0);
        slot->setTag(i);
        slot->setScale(0.9f);

        const Size slotSize = slot->getContentSize();
        if (i < skillCount)
        {
            const auto& skill = asMap(at(GameData::sharedData()->skillsData(), at(skills0, i).asString()));
            auto* icon        = Sprite::create(at(skill, "Icon").asString());
            icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
            icon->setScale(0.93f);
            slot->addChild(icon, 0);
            // The slot art itself stays invisible; the icon is what shows.
            setItemImagesOpacity(slot, 0);
            icon->setTag(0xf);
            if (mm::lowercase(at(skills0, i).asString()) == "piercing drill")
            {
                // Piercing drill is dimmed below half stamina. The first menu is built before it joins the
                // scene: the original then read 0 / 0 from nil, and the drill stays lit.
                if (PROBattleScene* scene = battleScene())
                {
                    const double maxStamina = scene->backMaxStamina();
                    const double stamina    = scene->backStamina();
                    if ((100.0 / maxStamina) * stamina < 50.0)
                        icon->setOpacity(0x1e);
                }
            }
        }
        if (i == 4)
        {
            if (passive1.empty())
                break;
            const auto& passive = asMap(at(GameData::sharedData()->passiveSkillsData(), passive1));
            auto* icon          = Sprite::create(at(passive, "Icon").asString());
            icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
            icon->setScale(0.93f);
            slot->addChild(icon, 0);
        }
    }
    _skillsMenu->alignItemsHorizontallyWithPadding(1.0f);
    _skillsMenu->setPosition(Vec2(115.0f * sc, 40.0f * sc));
    this->modifyMenuWithEnabledValue(_skillsMenu, false);
    if (!_menuActive)
    {
        for (auto* child : _skillsMenu->getChildren())
            if (auto* icon = child->getChildByTag(0xf))
                icon->setOpacity(100);
    }
}

// PORT: -[PROBattleMenu primaryButtonPressed:]  @ 0x00117050
void PROBattleMenu::primaryButtonPressed(ax::Object* pressed0)
{
    auto* scene = battleScene();
    if (scene->runningFromBattle())
        return;
    auto* tutorial = scene->tutorial();
    const int tag  = static_cast<Node*>(pressed0)->getTag();
    if (tutorial)
    {
        // The scripted tutorial only lets the button of the current step through.
        if (tag == 0xb)
        {
            if (tutorial->step() != 0x12 && tutorial->step() != 0x16)
                return;
        }
        else
        {
            if (tag != 0xc || tutorial->step() != 0x1c)
                return;
        }
        tutorial->nextStep();
    }
    if (_partySelector)
        return;
    if (!scene->tutorial() && !_menuActive)
        return;

    if (tag == 0xc)
    {
        if (at(scene->getBattleInformation(), "BattleType").asInt() != 0)
        {
            scene->cannotRunFromTrainerBattle();
            _menuActive = false;
            return;
        }
        Audio::shared().playEffect("UI Cursor.wav");
        this->modifyMenuWithEnabledValue(_skillsMenu, false);
        this->modifyMenuWithEnabledValue(_primaryMenu, false);
        scene->attemptToRun();
        _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagDisabled.png"));
        _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamDisabled.png"));
        this->glowOnButton(_runButton);
        _partyButton->setEnabled(false);
        _itemsButton->setEnabled(false);
        return;
    }
    if (tag != 0xb)
        return;

    if (scene->multiplayerBattle())
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (_itemSelector)
    {
        // Pressing the bag again closes the selector.
        Audio::shared().playEffect("UI Cursor.wav");
        static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xc))->setEnabled(true);
        static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xd))->setEnabled(true);
        if (!scene->multiplayerBattle())
            _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagNormal.png"));
        _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
        _runButton->setNormalImage(Sprite::create("PROBattleMenuRunNormal.png"));
        this->removeButtonGlow();
        this->modifyMenuWithEnabledValue(_skillsMenu, true);
        this->closeItemSelector();
        _partyButton->setEnabled(true);
        _runButton->setEnabled(true);
        return;
    }
    Audio::shared().playEffect("UI Back.wav");
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xc))->setEnabled(false);
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xd))->setEnabled(false);
    this->glowOnButton(_itemsButton);
    _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamDisabled.png"));
    _runButton->setNormalImage(Sprite::create("PROBattleMenuRunDisabled.png"));
    this->modifyMenuWithEnabledValue(_skillsMenu, false);
    this->loadItemSelector();
    _partyButton->setEnabled(false);
    _runButton->setEnabled(false);
}

// PORT: -[PROBattleMenu partyButtonPressed:]  @ 0x00117760
void PROBattleMenu::partyButtonPressed(ax::Object* pressed0)
{
    auto* scene = battleScene();
    if (scene->runningFromBattle())
        return;
    auto* tutorial = scene->tutorial();

    // Closes the party selector and restores the primary buttons.
    auto closeSelector = [&]() {
        Audio::shared().playEffect("UI Back.wav");
        static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xb))->setEnabled(true);
        static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xc))->setEnabled(true);
        this->modifyMenuWithEnabledValue(_skillsMenu, true);
        _partySelector->backButtonPressed();
        if (!scene->tutorial())
        {
            if (!scene->multiplayerBattle())
                _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagNormal.png"));
            _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
            _runButton->setNormalImage(Sprite::create("PROBattleMenuRunNormal.png"));
            _itemsButton->setEnabled(true);
            _runButton->setEnabled(true);
        }
        this->removeButtonGlow();
    };

    if (!tutorial)
    {
        if (_partySelector)
        {
            closeSelector();
            return;
        }
        if (!_menuActive)
            return;
    }
    else
    {
        if (tutorial->step() != 0x1a && tutorial->step() != 0x1b)
            return;
        tutorial->nextStep();
    }

    if (_partySelector)
    {
        closeSelector();
        return;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xb))->setEnabled(false);
    static_cast<MenuItem*>(_primaryMenu->getChildByTag(0xc))->setEnabled(false);
    this->modifyMenuWithEnabledValue(_skillsMenu, false);
    this->loadPartySelectorWithMode("Freedom");
    _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagDisabled.png"));
    this->glowOnButton(_partyButton);
    _runButton->setNormalImage(Sprite::create("PROBattleMenuRunDisabled.png"));
    _itemsButton->setEnabled(false);
    _runButton->setEnabled(false);
}

// PORT: -[PROBattleMenu showPrimaryMenu]  @ 0x00117dc4
void PROBattleMenu::showPrimaryMenu()
{
    _menuActive = true;
    _primaryMenu->stopAllActions();
    const Vec2 pos = _primaryMenu->getPosition();
    _primaryMenu->runAction(MoveTo::create(0.0f, Vec2(pos.x, _usingIPad ? 84.0f : 42.0f)));
    GameData::sharedData()->setMenuToEnabledValue(_skillsMenu, true);
    GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, true);
    // The first call comes from init, before the menu is in the scene; the original asked nil, which
    // answered NO.
    PROBattleScene* scene = battleScene();
    if (!scene || !scene->multiplayerBattle())
        _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagNormal.png"));
    _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
    _runButton->setNormalImage(Sprite::create("PROBattleMenuRunNormal.png"));
}

// PORT: -[PROBattleMenu hidePrimaryMenu]  @ 0x00117fec
void PROBattleMenu::hidePrimaryMenu()
{
    _menuActive = false;
    _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagDisabled.png"));
    _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamDisabled.png"));
    _runButton->setNormalImage(Sprite::create("PROBattleMenuRunDisabled.png"));
    for (auto* child : _skillsMenu->getChildren())
        if (auto* icon = child->getChildByTag(0xf))
            icon->setOpacity(100);
}

// PORT: -[PROBattleMenu modifyMenu:withEnabledValue:]  @ 0x00118194
void PROBattleMenu::modifyMenuWithEnabledValue(ax::Menu* menu0, bool value1)
{
    if (!menu0)
        return;
    for (auto* child : menu0->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(value1);
}

// PORT: -[PROBattleMenu runFailed]  @ 0x00118234
void PROBattleMenu::runFailed()
{
    if (!battleScene()->tutorial())
    {
        if (!battleScene()->multiplayerBattle())
            _itemsButton->setNormalImage(Sprite::create("PROBattleMenuBagNormal.png"));
        _partyButton->setNormalImage(Sprite::create("PROBattleMenuTeamNormal.png"));
        _runButton->setNormalImage(Sprite::create("PROBattleMenuRunNormal.png"));
    }
    this->removeButtonGlow();
}

// PORT: -[PROBattleMenu glowOnButton:]  @ 0x00118364
void PROBattleMenu::glowOnButton(ax::Node* button0)
{
    this->removeButtonGlow();
    _glow           = Sprite::create("PROBattleMenuSelectionBox.png");
    const Size size = button0->getContentSize();
    _glow->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    button0->addChild(_glow, 10);
    _glow->runAction(
        RepeatForever::create(Sequence::create(FadeTo::create(0.3f, 0x32), FadeTo::create(0.3f, 0xff), nullptr)));
}

// PORT: -[PROBattleMenu removeButtonGlow]  @ 0x001184e8
void PROBattleMenu::removeButtonGlow()
{
    if (!_glow)
        return;
    _glow->removeFromParentAndCleanup(true);
    _glow = nullptr;
}

// PORT: -[PROBattleMenu showBlackScreen]  @ 0x0011851c
void PROBattleMenu::showBlackScreen()
{
    const Size ws = winSize();
    _blackScreen  = Sprite::create("BlackScreen.png");
    _blackScreen->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_blackScreen, 5);
    _blackScreen->setOpacity(0);
    _blackScreen->runAction(FadeTo::create(0.35f, 0xc8));
}

// PORT: -[PROBattleMenu hideBlackScreen]  @ 0x00118670
void PROBattleMenu::hideBlackScreen()
{
    if (!_blackScreen)
        return;
    _blackScreen->runAction(
        Sequence::create(FadeTo::create(0.35f, 0), CallFuncN::create([this](Node* n) { removeSender(n); }), nullptr));
}

// PORT: -[PROBattleMenu skillSlotChosen:]  @ 0x00118728
void PROBattleMenu::skillSlotChosen(ax::Object* chosen0)
{
    auto* scene = battleScene();
    if (scene->runningFromBattle())
        return;
    const int slot = static_cast<Node*>(chosen0)->getTag();
    if (auto* tutorial = scene->tutorial())
    {
        if (tutorial->step() != 0xc && tutorial->step() != 0x14)
            return;
        if (slot != 0)
            return;
        tutorial->killLastSprite();
        tutorial->scheduleNextStep(3.1f);
    }
    if (slot < 4 && slot < static_cast<int>(_activeSkills.size()))
    {
        const std::string name = at(_activeSkills, slot).asString();
        const int cost         = at(asMap(at(GameData::sharedData()->skillsData(), name)), "EP").asInt();
        const int stamina = at(asMap(at(scene->getMonsterInstanceDataForDirection("Back"), "Stats")), "EP").asInt();
        if (stamina < cost)
        {
            Audio::shared().playEffect("UI Error.wav");
            return;
        }
        Audio::shared().playEffect("UI Cursor.wav");
        this->skillChosen(name);
        GameData::sharedData()->setMenuToEnabledValue(_primaryMenu, false);
        GameData::sharedData()->setMenuToEnabledValue(_skillsMenu, false);
    }
}

// PORT: -[PROBattleMenu skillChosen:]  @ 0x001189f0
void PROBattleMenu::skillChosen(const std::string& chosen0)
{
    this->hidePrimaryMenu();
    battleScene()->executeSkillNamedFrom(chosen0, "Back");
}

// PORT: -[PROBattleMenu monsterChosen:]  @ 0x00118a3c
void PROBattleMenu::monsterChosen(int chosen0)
{
    this->closePartySelector();
    this->hidePrimaryMenu();
    for (int i = 0; i < 3; i++)
        if (getChildByTag(0x4bc))
            removeChildByTag(0x4bc, true);
    auto* scene = battleScene();
    scene->replaceMonsterAtDirectionWithData("Back", scene->getLocalPlayerPartyData().at(chosen0).asValueMap());
    scene->setPartyMonsterIndex(chosen0);
    if (!scene->multiplayerBattle())
        return;
    ax::ValueMap message;
    message["Type"]  = Value("ReplaceFrontMonsterWithIndex");
    message["Index"] = Value(chosen0);
    OnlineBattleManager::sharedManager()->sendMessage(message);
}

// PORT: -[PROBattleMenu monsterChosenForRevival:]  @ 0x00118bf0
void PROBattleMenu::monsterChosenForRevival(int revival0)
{
    this->hidePrimaryMenu();
    auto* scene = battleScene();
    scene->reviveMonsterWithData(scene->getLocalPlayerPartyData().at(revival0).asValueMap());
}

// PORT: -[PROBattleMenu monsterChosenForItem:]  @ 0x00118c60
void PROBattleMenu::monsterChosenForItem(int item0)
{
    auto* scene = battleScene();
    if (auto* tutorial = scene->tutorial())
    {
        if (tutorial->step() == 0x13)
        {
            tutorial->killLastSprite();
            tutorial->scheduleNextStep(1.5f);
        }
    }
    this->hidePrimaryMenu();
    scene->monsterChosenForItem(scene->getLocalPlayerPartyData().at(item0).asValueMap());
}

// PORT: -[PROBattleMenu itemChosen:]  @ 0x00118d64
void PROBattleMenu::itemChosen(const std::string& chosen0)
{
    this->closeItemSelector();
    this->hidePrimaryMenu();
    battleScene()->executeItemNamedFrom(chosen0, "Back");
}

// PORT: -[PROBattleMenu partySelectorBackButtonPressed]
// PORT-AUTO
void PROBattleMenu::partySelectorBackButtonPressed()
{
    this->closePartySelector();
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_primaryMenu, '\x01');
    return;
}

// PORT: -[PROBattleMenu itemSelectorBackButtonPressed]
// PORT-AUTO
void PROBattleMenu::itemSelectorBackButtonPressed()
{
    this->closeItemSelector();
    auto IVar1 = GameData::sharedData();
    (IVar1)->setMenuToEnabledValue(_primaryMenu, '\x01');
    return;
}

// PORT: -[PROBattleMenu removeSender:]  @ 0x00118e74
void PROBattleMenu::removeSender(ax::Node* sender0)
{
    removeChild(sender0, true);
}

// PORT: -[PROBattleMenu battleScene]
// PORT-AUTO
PROBattleScene* PROBattleMenu::battleScene()
{
    auto IVar1 = this->getParent();
    return dynamic_cast<PROBattleScene*>(IVar1);
}

// PORT: -[PROBattleMenu closePartySelector]  @ 0x00118e98
void PROBattleMenu::closePartySelector()
{
    unschedule("closePartySelector");
    if (_partySelector)
        _partySelector->removeFromParentAndCleanup(true);
    _partySelector = nullptr;
    for (int i = 0; i < 3; i++)
        if (getChildByTag(0x4bc))
            removeChildByTag(0x4bc, true);
}

// PORT: -[PROBattleMenu closeItemSelector]  @ 0x00118f38
void PROBattleMenu::closeItemSelector()
{
    if (_itemSelector)
        removeChild(_itemSelector, true);
    _itemSelector = nullptr;
}

// PORT: -[PROBattleMenu getPrimaryMenu]
// PORT-AUTO
ax::Menu* PROBattleMenu::getPrimaryMenu()
{
    return _primaryMenu;
}

// PORT: -[PROBattleMenu getSkillsMenu]
// PORT-AUTO
ax::Menu* PROBattleMenu::getSkillsMenu()
{
    return _skillsMenu;
}

// PORT: -[PROBattleMenu getPartySelector]
// PORT-AUTO
PROBattlePartySelector* PROBattleMenu::getPartySelector()
{
    return _partySelector;
}

// PORT: -[PROBattleMenu getItemSelector]
// PORT-AUTO
PROBattleItemSelector* PROBattleMenu::getItemSelector()
{
    return _itemSelector;
}

}  // namespace mm
