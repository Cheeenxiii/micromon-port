#include "game/BackpackItemDialog.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
const ValueMap& itemInfo(const std::string& name)
{
    return asMap(at(GameData::sharedData()->itemsData(), name));
}

const ValueVector& itemEffects(const std::string& name)
{
    return asList(at(itemInfo(name), "Effects"));
}

// True if one of the item's effects has this type (compared lowercased).
bool hasEffectType(const std::string& item, const std::string& lowerType)
{
    for (const Value& effect : itemEffects(item))
    {
        if (lowercase(at(asMap(effect), "Type").asString()) == lowerType)
            return true;
    }
    return false;
}

// The party entries of the save data, which the item effects change in place.
std::vector<ValueMap*> partyEntries()
{
    std::vector<ValueMap*> party;
    auto& data = GameData::sharedData()->playerData();
    auto it    = data.find("PlayerMobimon");
    if (it != data.end() && it->second.getType() == Value::Type::VECTOR)
    {
        for (Value& entry : it->second.asValueVector())
        {
            if (entry.getType() == Value::Type::MAP)
                party.push_back(&entry.asValueMap());
        }
    }
    return party;
}

// Removes a dialog the caller is still running inside of. The node stays alive until the end of the
// frame, so the code that called into it can finish.
template <class T>
void detach(T*& node)
{
    if (node)
    {
        node->retain();
        node->removeFromParentAndCleanup(true);
        node->autorelease();
        node = nullptr;
    }
}
}  // namespace

// PORT: -[BackpackItemDialog initWithItem:]  @ 0x001337d0
bool BackpackItemDialog::initWithItem(const std::string& item0)
{
    if (!ax::Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _item      = item0;
    _usingIPad = GameData::sharedData()->ipad();
    determineUsability();
    determineDiscardbility();
    loadDialog();
    loadItemIcon();
    loadItemName();
    loadItemDescription();
    loadItemQuantity();
    loadActionButtons();
    return true;
}

// PORT: -[BackpackItemDialog determineUsability]  @ 0x001338f4
void BackpackItemDialog::determineUsability()
{
    _canUse = objc::boolValue(at(itemInfo(_item), "MapUsable"));
}

// PORT: -[BackpackItemDialog determineDiscardbility]  @ 0x00133978
void BackpackItemDialog::determineDiscardbility()
{
    _canDiscard          = true;
    const Value& discard = at(itemInfo(_item), "CanDiscard");
    if (discard.getType() != Value::Type::NONE)
        _canDiscard = objc::boolValue(discard);
}

// PORT: -[BackpackItemDialog loadDialog]  @ 0x00133a48
void BackpackItemDialog::loadDialog()
{
    _dialog = Sprite::create("BackpackItemDialog.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_dialog, 0);
}

// PORT: -[BackpackItemDialog loadItemIcon]  @ 0x00133b4c
void BackpackItemDialog::loadItemIcon()
{
    auto* icon = Sprite::create(at(itemInfo(_item), "Icon").asString());
    icon->setAnchorPoint(Vec2(0.0f, 1.0f));
    icon->setPosition(
        Vec2(_usingIPad ? 44.0f : 22.0f, _dialog->getContentSize().height - (_usingIPad ? 50.0f : 25.0f)));
    _dialog->addChild(icon, 0);
}

// PORT: -[BackpackItemDialog loadItemName]  @ 0x00133c9c
void BackpackItemDialog::loadItemName()
{
    auto* name = Label::createWithBMFont("KarnivoreBlack22.fnt", lowercase(at(itemInfo(_item), "Name").asString()));
    name->setAnchorPoint(Vec2(0.0f, 1.0f));
    name->setPosition(
        Vec2(_usingIPad ? 190.0f : 95.0f, _dialog->getContentSize().height - (_usingIPad ? 14.0f : 7.0f)));
    _dialog->addChild(name, 0);
}

// PORT: -[BackpackItemDialog loadItemDescription]  @ 0x00133e08
void BackpackItemDialog::loadItemDescription()
{
    // The description is wrapped into lines of about 20 characters.
    const std::vector<std::string> words = split(at(itemInfo(_item), "Description").asString(), " ");
    std::vector<std::string> lines{""};
    for (const std::string& word : words)
    {
        if (lines.back().size() + word.size() > 19)
            lines.push_back("");
        lines.back() = nsformat("%@ %@", lines.back(), word);
    }
    const int s = _usingIPad ? 2 : 1;
    int y       = 0x48;
    for (const std::string& line : lines)
    {
        auto* label = Label::createWithBMFont("Karnivore24.fnt", line);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(static_cast<float>(s * 0x30), static_cast<float>(s * y)));
        label->setScale(0.9f);
        _dialog->addChild(label, 0);
        setPaddingForLabelTo(label, _usingIPad ? 16.0f : 8.0f);
        y -= 12;
    }
}

// PORT: -[BackpackItemDialog setPaddingForLabel:to:]  @ 0x00134140
void BackpackItemDialog::setPaddingForLabelTo(ax::Label* label0, float to1)
{
    // The original walks the CCLabelBMFont's character sprites (its children) and puts each one
    // `to` points right of the previous one, keeping its y: the text gets a fixed advance per
    // character. Axmol exposes the character sprites through getLetter(). A character without a
    // sprite (a space) still takes its slot.
    const int count = label0->getStringLength();
    if (count < 2)
        return;
    Sprite* first = label0->getLetter(0);
    float prevX   = first ? first->getPositionX() : 0.0f;
    for (int i = 1; i < count; ++i)
    {
        const float x = prevX + to1;
        if (Sprite* cur = label0->getLetter(i))
            cur->setPosition(Vec2(x, cur->getPositionY()));
        prevX = x;
    }
}

// PORT: -[BackpackItemDialog loadItemQuantity]  @ 0x00134260
void BackpackItemDialog::loadItemQuantity()
{
    auto* quantity =
        Label::createWithBMFont("Akashi24.fnt", nsformat("%d", objc::intValue(at(itemInfo(_item), "Amount"))));
    quantity->setAnchorPoint(Vec2(0.5f, 0.0f));
    quantity->setPosition(
        Vec2(_usingIPad ? 320.0f : 160.0f, _dialog->getContentSize().height - (_usingIPad ? 108.0f : 54.0f)));
    _dialog->addChild(quantity, 0);
}

// PORT: -[BackpackItemDialog loadActionButtons]  @ 0x001343fc
void BackpackItemDialog::loadActionButtons()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _dialog->addChild(_menu, 0);
    loadUseButton();
    loadDiscardButton();
    loadBackButton();
}

// PORT: -[BackpackItemDialog loadUseButton]  @ 0x001344b0
void BackpackItemDialog::loadUseButton()
{
    auto* use     = MenuItemImage::create("BackpackItemDialogUse1.png", "BackpackItemDialogUse2.png",
                                          [this](ax::Object*) { useItem(); });
    const float s = _usingIPad ? 2.0f : 1.0f;
    use->setPosition(Vec2(47.0f * s, 16.0f * s));
    _menu->addChild(use, 0);
    use->setEnabled(_canUse);
    use->setOpacity(_canUse ? 255 : 100);
}

// PORT: -[BackpackItemDialog loadDiscardButton]  @ 0x001345b8
void BackpackItemDialog::loadDiscardButton()
{
    auto* discard = MenuItemImage::create("BackpackItemDialogDiscard1.png", "BackpackItemDialogDiscard2.png",
                                          [this](ax::Object*) { discardItem(); });
    const float s = _usingIPad ? 2.0f : 1.0f;
    discard->setPosition(Vec2(127.0f * s, 16.0f * s));
    _menu->addChild(discard, 0);
    discard->setEnabled(_canDiscard);
    discard->setOpacity(_canDiscard ? 255 : 100);
}

// PORT: -[BackpackItemDialog loadBackButton]  @ 0x001346c0
void BackpackItemDialog::loadBackButton()
{
    auto* back    = MenuItemImage::create("BackpackItemDialogCancel1.png", "BackpackItemDialogCancel2.png",
                                          [this](ax::Object*) { goBack(); });
    const float s = _usingIPad ? 2.0f : 1.0f;
    back->setPosition(Vec2(206.0f * s, 16.0f * s));
    _menu->addChild(back, 0);
}

// PORT: -[BackpackItemDialog useItem]  @ 0x00134788
void BackpackItemDialog::useItem()
{
    Audio::shared().playEffect("UI Cursor.wav");
    if (partyEntries().empty())
    {
        loadMessageWithText("Your party is empty!");
        return;
    }
    if (at(itemInfo(_item), "Target").asString() != "Party" || canItemBeUsedOnParty())
    {
        openPartyDialog();
        return;
    }
    _noOneNeedsThisItemMessage = true;
    loadMessageWithText("No one needs this item!");
}

// PORT: -[BackpackItemDialog discardItem]  @ 0x00134904
void BackpackItemDialog::discardItem()
{
    _dialog->setVisible(false);
    Audio::shared().playEffect("UI Cursor.wav");
    detach(_discardDialog);
    _discardDialog =
        mm::create<BackpackItemDiscardDialog>([&](BackpackItemDiscardDialog* o) { return o->initWithItem(_item); });
    _discardDialog->setPosition(Vec2::ZERO);
    addChild(_discardDialog, 1000);
    GameData::sharedData()->setMenuToEnabledValue(_menu, false);
}

// PORT: -[BackpackItemDialog goBack]  @ 0x00134a5c
void BackpackItemDialog::goBack()
{
    Audio::shared().playEffect("UI Back.wav");
    if (auto* scene = backpackScene())
        scene->cancelItemDialog();
}

// PORT: -[BackpackItemDialog discardDialogCancel]  @ 0x00134ac0
void BackpackItemDialog::discardDialogCancel()
{
    _dialog->setVisible(true);
    detach(_discardDialog);
    if (auto* scene = backpackScene())
        scene->cancelItemDialog();
}

// PORT: -[BackpackItemDialog discardDialogDiscarded]  @ 0x00134b34
void BackpackItemDialog::discardDialogDiscarded()
{
    detach(_discardDialog);
    if (auto* scene = backpackScene())
    {
        scene->refreshCategoryPages();
        scene->cancelItemDialog();
    }
}

// PORT: -[BackpackItemDialog partyDialogUsed]  @ 0x00134ba0
void BackpackItemDialog::partyDialogUsed() {}

// PORT: -[BackpackItemDialog partyDialogCancel]  @ 0x00134ba4
void BackpackItemDialog::partyDialogCancel()
{
    detach(_mLinker);
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
}

// PORT: -[BackpackItemDialog backpackScene]  @ 0x00134c10
Backpack* BackpackItemDialog::backpackScene()
{
    return dynamic_cast<Backpack*>(getParent());
}

// PORT: -[BackpackItemDialog canItemBeUsedOnParty]  @ 0x00134c20
bool BackpackItemDialog::canItemBeUsedOnParty()
{
    for (ValueMap* monster : partyEntries())
    {
        if (GameData::sharedData()->canItemBeUsedOnMicromonItemName(*monster, _item))
            return true;
    }
    return false;
}

// PORT: -[BackpackItemDialog openPartyDialog]  @ 0x00134d54
void BackpackItemDialog::openPartyDialog()
{
    // The party chooser is MLinker, which is an online-feature stub: initForItem fails, so no
    // chooser appears and the item cannot be used on a monster.
    _mLinker = mm::create<MLinker>([&](MLinker* o) { return o->initForItem(ValueVector{Value(_item)}); });
    if (!_mLinker)
        return;
    _mLinker->setPosition(Vec2::ZERO);
    addChild(_mLinker, 1000000);
}

// PORT: -[BackpackItemDialog loadPartyViewerWithMode:]  @ 0x00134df8
void BackpackItemDialog::loadPartyViewerWithMode(const std::string& mode0)
{
    detach(_mLinker);
    GameData::sharedData()->setMenuToEnabledValue(_menu, false);
}

// PORT: -[BackpackItemDialog loadMessageWithText:]  @ 0x00134e88
void BackpackItemDialog::loadMessageWithText(const std::string& text0)
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _message = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _message->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_message, 1000);

    auto* label     = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    const Size size = _message->getContentSize();
    const float s   = _usingIPad ? 2.0f : 1.0f;
    label->setPosition(Vec2(size.width * 0.5f - 6.0f * s, size.height * 0.5f + 11.0f * s));
    _message->addChild(label, 0);
    label->setScale(0.8f);
    label->setOpacity(0);
    _message->setOpacity(0);
    label->runAction(FadeTo::create(0.2f, 255));
    _message->runAction(FadeTo::create(0.2f, 255));

    gd->setMenuToEnabledValue(_menu, false);
    if (auto* scene = backpackScene())
        scene->disableMenu();
}

// PORT: -[BackpackItemDialog returningFromPartyScreen]  @ 0x00135224
void BackpackItemDialog::returningFromPartyScreen()
{
    detach(_mLinker);
    if (auto* scene = backpackScene())
        scene->itemWasUsed();
}

// PORT: -[BackpackItemDialog preInterpretItemNamed:]  @ 0x00135278
void BackpackItemDialog::preInterpretItemNamed(const std::string& named0)
{
    const std::string target = lowercase(at(itemInfo(named0), "Target").asString());
    const bool fromParty     = GameData::sharedData()->inventorySceneSource() == "party";
    if (target == "single")
    {
        // From the party screen the monster is already chosen, so no viewer opens.
        const char* mode;
        if (isHealingStaminaItem(named0))
            mode = "HPSTAMINA";
        else if (isHealingItem(named0))
            mode = "HP";
        else if (isStaminaItem(named0))
            mode = "STAMINA";
        else if (isRevivalItem(named0))
            mode = "REVIVE";
        else
            return;
        if (fromParty)
            return;
        loadPartyViewerWithMode(mode);
    }
    else if (target == "party")
    {
        interpretItemNamedOnMonsters(named0, partyEntries());
        loadMessageWithText(nsformat("%@ has been applied to the whole party!", named0));
    }
}

// PORT: -[BackpackItemDialog interpretItemNamed:onMonsters:]  @ 0x001354e8
void BackpackItemDialog::interpretItemNamedOnMonsters(const std::string& named0,
                                                      const std::vector<ax::ValueMap*>& monsters1)
{
    Audio::shared().playEffect("ReviveItem.wav");
    for (ValueMap* monster : monsters1)
        interpretItemOnMonsterDataCalled(*monster, named0);
    auto& items = GameData::sharedData()->itemsData();
    auto it     = items.find(named0);
    if (it != items.end() && it->second.getType() == Value::Type::MAP)
    {
        ValueMap& info = it->second.asValueMap();
        info["Amount"] = Value(objc::intValue(at(info, "Amount")) - 1);
    }
}

// PORT: -[BackpackItemDialog interpretItemOnMonsterData:called:]  @ 0x00135680
void BackpackItemDialog::interpretItemOnMonsterDataCalled(ax::ValueMap& data0, const std::string& called1)
{
    auto statsIt    = data0.find("Stats");
    ValueMap* stats = (statsIt != data0.end() && statsIt->second.getType() == Value::Type::MAP)
                          ? &statsIt->second.asValueMap()
                          : nullptr;
    for (const Value& entry : itemEffects(called1))
    {
        const ValueMap& effect = asMap(entry);
        const std::string type = at(effect, "Type").asString();
        if (type == "HEALHP" || type == "HEALSTAMINA")
        {
            if (!stats)
                continue;
            const bool hp       = type == "HEALHP";
            const char* current = hp ? "HP" : "EP";
            const char* maximum = hp ? "MAXHP" : "MAXEP";
            int value           = objc::intValue(at(effect, "Value")) + objc::intValue(at(*stats, current));
            const int limit     = objc::intValue(at(*stats, maximum));
            if (limit < value)
                value = limit;
            (*stats)[current] = Value(value);
        }
        else if (type == "HEALSTATUS")
        {
            // Removes the status effects with the given name from the monster.
            const std::string status = at(effect, "Value").asString();
            auto effectsIt           = data0.find("Effects");
            if (effectsIt == data0.end() || effectsIt->second.getType() != Value::Type::VECTOR)
                continue;
            ValueVector& active = effectsIt->second.asValueVector();
            for (auto it = active.begin(); it != active.end();)
            {
                if (at(asMap(*it), "Name").asString() == status)
                    it = active.erase(it);
                else
                    ++it;
            }
        }
        else if (type == "Revive")
        {
            if (!stats || objc::intValue(at(*stats, "HP")) > 0)
                continue;
            const int maxHp               = objc::intValue(at(*stats, "MAXHP"));
            const int maxEp               = objc::intValue(at(*stats, "MAXEP"));
            const float hpPercentage      = objc::floatValue(at(effect, "HP_Percentage"));
            const float staminaPercentage = objc::floatValue(at(effect, "Stamina_Percentage"));
            (*stats)["HP"]                = Value(static_cast<int>(static_cast<float>(maxHp / 100.0 * hpPercentage)));
            (*stats)["EP"] = Value(static_cast<int>(static_cast<float>(maxEp / 100.0 * staminaPercentage)));
        }
    }
}

// PORT: -[BackpackItemDialog isRevivalItem:]  @ 0x00135c90
bool BackpackItemDialog::isRevivalItem(const std::string& item0)
{
    return hasEffectType(item0, "revive");
}

// PORT: -[BackpackItemDialog isHealingItem:]  @ 0x00135dd4
bool BackpackItemDialog::isHealingItem(const std::string& item0)
{
    return hasEffectType(item0, "healhp");
}

// PORT: -[BackpackItemDialog isStaminaItem:]  @ 0x00135f18
bool BackpackItemDialog::isStaminaItem(const std::string& item0)
{
    return hasEffectType(item0, "healstamina");
}

// PORT: -[BackpackItemDialog isHealingStaminaItem:]  @ 0x0013605c
bool BackpackItemDialog::isHealingStaminaItem(const std::string& item0)
{
    return isHealingItem(item0) && isStaminaItem(item0);
}

// PORT: -[BackpackItemDialog messageDismissed]  @ 0x001360a0
void BackpackItemDialog::messageDismissed()
{
    // The "no one needs this item" message leaves the item list as it was.
    const bool noOneNeedsIt = _noOneNeedsThisItemMessage;
    auto* scene             = backpackScene();
    if (!scene)
        return;
    if (!noOneNeedsIt)
        scene->refreshCategoryPages();
    scene->cancelItemDialog();
}

// PORT: -[BackpackItemDialog monsterChosenForItemUsage:]  @ 0x001360f8
void BackpackItemDialog::monsterChosenForItemUsage(ax::ValueMap& usage0)
{
    interpretItemNamedOnMonsters(_item, {&usage0});
    if (GameData::sharedData()->inventorySceneSource() != "party")
        detach(_mLinker);
}

// PORT: -[BackpackItemDialog ccTouchesEnded:withEvent:]  @ 0x001361b8
void BackpackItemDialog::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_message)
        return;
    _message->removeFromParentAndCleanup(true);
    _message = nullptr;
    messageDismissed();
}

}  // namespace mm
