#include "game/PROBattleItemSelectorOLD.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleItemSelectorOLD init]  @ 0x0011df98
bool PROBattleItemSelectorOLD::init()
{
    if (!ax::Node::init())
        return false;
    _category  = "Consumable";
    _itemNames = ax::ValueVector();
    loadItemsMenu();
    loadCategoryMenu();
    loadBackMenu();
    schedule([this](float) { updateScrollBar(); }, 0.02f, "updateScrollBar");
    return true;
}

// PORT: -[PROBattleItemSelectorOLD loadItemsMenu]  @ 0x0011e074
void PROBattleItemSelectorOLD::loadItemsMenu()
{
    _itemNames.clear();
    if (_slotOverlay)
    {
        _slotOverlay->removeFromParentAndCleanup(true);
        _slotOverlay = nullptr;
    }
    if (_itemsMenu)
    {
        _scrollLayer->removeChild(_itemsMenu, true);
        _itemsMenu = nullptr;
    }
    if (_scrollLayer)
    {
        removeChild(_scrollLayer, true);
        _scrollLayer = nullptr;
    }
    if (_scrollBar)
    {
        removeChild(_scrollBar, true);
        _scrollBar = nullptr;
    }

    _itemsMenu = Menu::create();
    int index  = 0;
    for (auto& entry : GameData::sharedData()->itemsData())
    {
        const ax::ValueMap& item = asMap(entry.second);
        if (!objc::isEqualToString(at(item, "Category"), _category))
            continue;
        if (objc::intValue(at(item, "BattleUsable")) != 1)
            continue;
        if (objc::intValue(at(item, "Amount")) <= 0)
            continue;
        auto* slot      = slotForItemNamed(objc::str(at(item, "Name")));
        const Size size = slot->getContentSize();
        slot->setPosition(Vec2(240.0f, 320.0f - size.height * 0.5f - static_cast<float>(index) * size.height));
        _itemsMenu->addChild(slot, 0);
        slot->setTag(index);
        _itemNames.push_back(at(item, "Name"));
        index++;
    }

    _scrollLayer = mm::create<CCScrollLayer>(
        [&](CCScrollLayer* o) { return o->initWithLayersHeightOffsetAndBottomY({_itemsMenu}, 0, -320.0f); });
    _scrollLayer->setPosition(Vec2::ZERO);
    addChild(_scrollLayer, 0);

    _scrollBar = mm::create<PROScrollBar>([&](PROScrollBar* o) {
        return o->initWithBackgroundBarAndListHeight("PROBattleItemSelectorScrollbarBG.png",
                                                     "PROBattleItemSelectorScrollbarBar.png",
                                                     _scrollLayer->getLayerHeight());
    });
    _scrollBar->setPosition(Vec2(400.0f, 160.0f));
    addChild(_scrollBar, 1);
}

// PORT: -[PROBattleItemSelectorOLD loadCategoryMenu]  @ 0x0011e584
void PROBattleItemSelectorOLD::loadCategoryMenu()
{
    _categoryMenu = Menu::create();
    _categoryMenu->setPosition(Vec2::ZERO);
    // The original raises the menu's extra touch priority to 20 so it wins over the scroll layer.

    auto* items = MenuItemImage::create("PROBattleItemSelectorItems1.png", "PROBattleItemSelectorItems2.png",
                                        [this](ax::Object* sender) { itemsCategoryPressed(sender); });
    const ax::ValueMap& battle = GameData::sharedData()->tempBattleInformation();
    if (objc::intValue(at(battle, "BattleType")) == 0 && objc::isEqualToString(at(battle, "Shiny"), "NO"))
    {
        auto* chips = MenuItemImage::create("PROBattleItemSelectorChips1.png", "PROBattleItemSelectorChips2.png",
                                            [this](ax::Object* sender) { chipsCategoryPressed(sender); });
        chips->setPosition(Vec2(chips->getContentSize().width * 0.5f, 180.0f));
        _categoryMenu->addChild(chips);
    }
    items->setPosition(Vec2(items->getContentSize().width * 0.5f, 260.0f));
    _categoryMenu->addChild(items);
    addChild(_categoryMenu);
}

// PORT: -[PROBattleItemSelectorOLD loadBackMenu]  @ 0x0011e7e0
void PROBattleItemSelectorOLD::loadBackMenu()
{
    _backMenu = Menu::create();
    _backMenu->setPosition(Vec2::ZERO);

    auto* back = MenuItemImage::create("PROBattleSkillSelectorBack1.png", "PROBattleSkillSelectorBack2.png",
                                       [this](ax::Object* sender) { backButtonPressed(sender); });
    back->setPosition(
        Vec2(480.0f - back->getContentSize().width * 0.5f, 320.0f - back->getContentSize().height * 0.5f));
    _backMenu->addChild(back, 0);
    back->setScale(0.0f);
    back->runAction(ScaleTo::create(0.3f, 1.0f));
    addChild(_backMenu, 1);
}

// PORT: -[PROBattleItemSelectorOLD slotForItemNamed:]  @ 0x0011e998
ax::MenuItemImage* PROBattleItemSelectorOLD::slotForItemNamed(const std::string& named0)
{
    auto* slot = MenuItemImage::create("PROBattleItemSelectorSlot1.png", "PROBattleItemSelectorSlot2.png",
                                       [this](ax::Object* sender) { itemSlotPressed(sender); });
    slot->setPosition(Vec2::ZERO);

    const ax::ValueMap& item = asMap(at(GameData::sharedData()->itemsData(), named0));

    auto* icon = Sprite::create(objc::str(at(item, "Icon")));
    icon->setPosition(Vec2(icon->getContentSize().width * 0.5f, icon->getContentSize().height * 0.5f));
    slot->addChild(icon, 0);

    auto* name = Label::createWithSystemFont(named0, "Arial", 16.0f);
    name->setAnchorPoint(Vec2(0.0f, 0.5f));
    name->setPosition(Vec2(60.0f, 65.0f));
    name->setColor(Color3B(0, 0, 0));
    slot->addChild(name, 0);

    auto* amount =
        Label::createWithSystemFont(nsformat("Amount: %d", objc::intValue(at(item, "Amount"))), "Arial", 16.0f);
    amount->setAnchorPoint(Vec2(1.0f, 0.5f));
    amount->setPosition(Vec2(slot->getContentSize().width + -40.0f, 65.0f));
    amount->setColor(Color3B(0, 0, 0));
    slot->addChild(amount, 0);

    // The description is wrapped at 45 characters per line.
    std::vector<std::string> lines{""};
    const std::string description = objc::str(at(item, "Description"));
    size_t start                  = 0;
    while (true)
    {
        const size_t space = description.find(' ', start);
        const std::string word =
            description.substr(start, space == std::string::npos ? std::string::npos : space - start);
        if (word.length() + lines.back().length() > 45)
            lines.push_back("");
        lines.back() = lines.back() + " " + word;
        if (space == std::string::npos)
            break;
        start = space + 1;
    }
    for (size_t i = 0; i < lines.size(); i++)
    {
        auto* line = Label::createWithSystemFont(lines[i], "Arial", 11.0f);
        line->setAnchorPoint(Vec2(0.0f, 0.5f));
        line->setPosition(Vec2(70.0f, static_cast<float>(i) * -9.5f + 50.0f));
        line->setColor(Color3B(0, 0, 0));
        slot->addChild(line, 0);
    }
    return slot;
}

// PORT: -[PROBattleItemSelectorOLD itemSlotPressed:]  @ 0x0011ef4c
void PROBattleItemSelectorOLD::itemSlotPressed(ax::Object* pressed0)
{
    auto* slot        = static_cast<ax::Node*>(pressed0);
    _selectedItemSlot = slot;
    if (!slot->getChildren().contains(_slotOverlay))
    {
        if (_slotOverlay)
        {
            _slotOverlay->removeFromParentAndCleanup(true);
            _slotOverlay = nullptr;
        }
        _slotOverlay = Sprite::create("PROBattleItemSelectorSlotOverlay.png");
        _slotOverlay->setPosition(Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f));
        slot->addChild(_slotOverlay, 1000);
        _slotOverlay->runAction(RepeatForever::create(Sequence::create(
            ScaleTo::create(0.12f, 1.05f), ScaleTo::create(0.12f, 1.0f), DelayTime::create(0.7f), nullptr)));
    }
    else
    {
        loadConfirmationMenu();
    }
}

// PORT: -[PROBattleItemSelectorOLD loadConfirmationMenu]  @ 0x0011f158
void PROBattleItemSelectorOLD::loadConfirmationMenu()
{
    GameData::sharedData()->setMenuToEnabledValue(_itemsMenu, false);
    GameData::sharedData()->setMenuToEnabledValue(_backMenu, false);
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, false);
    _scrollLayer->setIsTouchEnabled(false);

    _confirmationBG = Sprite::create("PROBattleItemSelectorConfirmationBG.png");
    _confirmationBG->setPosition(Vec2(240.0f, 160.0f));
    addChild(_confirmationBG, 1000);

    _confirmationMenu = Menu::create();
    _confirmationMenu->setPosition(Vec2::ZERO);
    auto* yes =
        MenuItemImage::create("PROBattleItemSelectorConfirmationYes1.png", "PROBattleItemSelectorConfirmationYes2.png",
                              [this](ax::Object* sender) { confirmationMenuYes(sender); });
    auto* no =
        MenuItemImage::create("PROBattleItemSelectorConfirmationNo1.png", "PROBattleItemSelectorConfirmationNo2.png",
                              [this](ax::Object* sender) { confirmationMenuNo(sender); });

    const Size bg = _confirmationBG->getContentSize();
    yes->setPosition(Vec2(bg.width * 0.5f + 25.0f + yes->getContentSize().width * 0.5f, bg.height * 0.5f));
    no->setPosition(Vec2(bg.width * 0.5f - 25.0f - no->getContentSize().width * 0.5f, bg.height * 0.5f));
    _confirmationMenu->addChild(yes, 0);
    _confirmationMenu->addChild(no, 0);
    // The original sets this menu's extra touch priority to 200 so it sits above the item list.
    _confirmationBG->addChild(_confirmationMenu, 0);
}

// PORT: -[PROBattleItemSelectorOLD confirmationMenuYes:]  @ 0x0011f4ec
void PROBattleItemSelectorOLD::confirmationMenuYes(ax::Object* yes0)
{
    const int tag = _selectedItemSlot->getTag();
    battleMenu()->itemChosen(objc::str(_itemNames[tag]));
}

// PORT: -[PROBattleItemSelectorOLD confirmationMenuNo:]  @ 0x0011f560
void PROBattleItemSelectorOLD::confirmationMenuNo(ax::Object* no0)
{
    closeConfirmationMenu();
}

// PORT: -[PROBattleItemSelectorOLD closeConfirmationMenu]  @ 0x0011f570
void PROBattleItemSelectorOLD::closeConfirmationMenu()
{
    if (_confirmationMenu)
    {
        _confirmationMenu->removeFromParentAndCleanup(true);
        _confirmationMenu = nullptr;
    }
    if (_confirmationBG)
    {
        _confirmationBG->removeFromParentAndCleanup(true);
        _confirmationBG = nullptr;
    }
    GameData::sharedData()->setMenuToEnabledValue(_itemsMenu, true);
    GameData::sharedData()->setMenuToEnabledValue(_backMenu, true);
    GameData::sharedData()->setMenuToEnabledValue(_categoryMenu, true);
    _scrollLayer->setIsTouchEnabled(true);
    if (_slotOverlay)
    {
        _slotOverlay->removeFromParentAndCleanup(true);
        _slotOverlay = nullptr;
    }
}

// PORT: -[PROBattleItemSelectorOLD itemsCategoryPressed:]  @ 0x0011f694
void PROBattleItemSelectorOLD::itemsCategoryPressed(ax::Object* pressed0)
{
    if (_category != "Consumable")
    {
        _category = "Consumable";
        loadItemsMenu();
    }
}

// PORT: -[PROBattleItemSelectorOLD chipsCategoryPressed:]  @ 0x0011f6e4
void PROBattleItemSelectorOLD::chipsCategoryPressed(ax::Object* pressed0)
{
    if (_category != "Chip")
    {
        _category = "Chip";
        loadItemsMenu();
    }
}

// PORT: -[PROBattleItemSelectorOLD scrollLayerMoved:]  @ 0x0011f734
void PROBattleItemSelectorOLD::scrollLayerMoved(ax::Object* moved0)
{
    if (_scrollBar)
        _scrollBar->refreshWithListY(_scrollLayer ? static_cast<int>(_scrollLayer->getPositionY()) : 0);
}

// PORT: -[PROBattleItemSelectorOLD updateScrollBar]  @ 0x0011f798
void PROBattleItemSelectorOLD::updateScrollBar()
{
    if (_scrollBar)
        _scrollBar->refreshWithListY(_scrollLayer ? static_cast<int>(_scrollLayer->getPositionY()) : 0);
}

// PORT: -[PROBattleItemSelectorOLD backButtonPressed:]  @ 0x0011f7fc
void PROBattleItemSelectorOLD::backButtonPressed(ax::Object* pressed0)
{
    battleMenu()->itemSelectorBackButtonPressed();
}

// PORT: -[PROBattleItemSelectorOLD battleMenu]  @ 0x0011f824
PROBattleMenu* PROBattleItemSelectorOLD::battleMenu()
{
    return static_cast<PROBattleMenu*>(getParent());
}

// PORT: -[PROBattleItemSelectorOLD battleScene]  @ 0x0011f834
PROBattleScene* PROBattleItemSelectorOLD::battleScene()
{
    return static_cast<PROBattleScene*>(getParent()->getParent());
}

}  // namespace mm
