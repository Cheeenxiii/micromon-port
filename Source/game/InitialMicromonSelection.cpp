#include "game/InitialMicromonSelection.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GameData.h"
#include "game/PROBattleMonster.h"
#include "game/StarterScene.h"

using namespace ax;

namespace mm
{
namespace
{
// [[monster sprite] stopAllActions] ... the ultra low quality idle: a slow squash on a 0.45 scale.
void ultraLowQualityIdle(PROBattleMonster* monster)
{
    monster->sprite()->stopAllActions();
    monster->sprite()->setScale(0.45f);
    monster->sprite()->runAction(RepeatForever::create(Sequence::create(
        ScaleTo::create(0.5f, 0.45f, 0.46f), ScaleTo::create(0.8f, 0.45f, 0.45f), nullptr)));
}

// All the items of a menu (the menu only contains the slot buttons).
void setSlotsEnabled(Menu* menu, bool enabled)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(enabled);
}

// Removes a node from inside one of its own callbacks without freeing it while it is still on the stack
// (the original relied on the autorelease pool).
void removeSelfSafely(Node* node)
{
    if (!node)
        return;
    node->retain();
    node->removeFromParentAndCleanup(true);
    node->autorelease();
}
}  // namespace

// PORT: -[InitialMicromonSelection init]  @ 0x001a8630
bool InitialMicromonSelection::init()
{
    if (!ax::Layer::init())
        return false;
    // PORT: [[CCTextureCache sharedTextureCache] startDisposalPoolNamed:@"initialmicromonselection"] (custom pool): not needed.
    _index    = -1;
    _monsters = {"Vidri", "Finleon", "Glareon", "Gust", "Crystoise"};
    _usingIPad           = GameData::sharedData()->ipad();
    _showingStarterScene = false;
    _loadedOnce          = false;
    return true;
}

// PORT: -[InitialMicromonSelection onEnter]  @ 0x001a877c
void InitialMicromonSelection::onEnter()
{
    ax::Layer::onEnter();
    GameData::sharedData()->setGameState(1);
    if (_showingStarterScene)
        Director::getInstance()->popScene();
    if (!_loadedOnce)
    {
        _loadedOnce = true;
        loadBackground();
        loadDialog();
        loadSlots();
        schedule([this](float) { checkForSlotPress(); }, 0.03f, "checkForSlotPress");
        slotPressed(_slotsMenu->getChildren().at(0));
    }
}

// PORT: -[InitialMicromonSelection loadBackground]  @ 0x001a88cc
void InitialMicromonSelection::loadBackground()
{
    const Size ws = winSize();
    // The screenshot of the game that was taken before entering this screen.
    if (auto* shot = GameData::sharedData()->tempScreenshot())
        _background = Sprite::createWithTexture(shot);
    else
        _background = Sprite::create();
    _background->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_background, 0);

    auto* bg = Sprite::create("InitialMicromonSelectionBackground.png");
    bg->setAnchorPoint(Vec2::ZERO);
    bg->setPosition(Vec2::ZERO);
    addChild(bg, 1);
    if (_usingIPad)
        bg->setScale(1.3f);

    auto* header = Sprite::create("InitialMicromonSelectionHeader.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));  // (CGPoint)0x3f80000000000000: x 0, y 1
    header->setPosition(Vec2(0.0f, ws.height));
    addChild(header, 2);
}

// PORT: -[InitialMicromonSelection loadDialog]  @ 0x001a8b04
void InitialMicromonSelection::loadDialog()
{
    const Size ws = winSize();
    _dialog       = Sprite::create("InitialMicromonSelectionDialog.png");
    _dialog->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_dialog, 2);

    auto* tap = Sprite::create("InitialMicromonSelectionTap.png");
    tap->setPosition(Vec2(_dialog->getContentSize().width * 0.5f, _usingIPad ? 22.0f : 11.0f));
    _dialog->addChild(tap, 0);
    tap->runAction(RepeatForever::create(Sequence::create(FadeTo::create(0.3f, 100), FadeTo::create(0.3f, 255),
                                                          DelayTime::create(0.5f), nullptr)));
}

// PORT: -[InitialMicromonSelection loadSlots]  @ 0x001a8d58
void InitialMicromonSelection::loadSlots()
{
    auto* gd   = GameData::sharedData();
    _slotsMenu = Menu::create();
    const float k = _usingIPad ? 2.0f : 1.0f;
    int row = 0;
    int col = 0;
    for (int n = 0; n < (int)_monsters.size(); ++n)
    {
        const std::string& name = _monsters[n];
        auto* item = MenuItemImage::create("InitialMicromonSelectionSlot1.png", "InitialMicromonSelectionSlot1.png",
                                           [this](Object* sender) { slotPressed(static_cast<Node*>(sender)); });
        // Three slots per row; the second row is shifted right by 45.
        float x = k * (col * 94 + 53) + (row > 0 ? k * 45 : 0.0f);
        float y = (row * -82 + 150) * k;
        item->setPosition(Vec2(x, y));
        _slotsMenu->addChild(item, 0);

        auto* monster = mm::create<PROBattleMonster>([&](PROBattleMonster* o) {
            return o->initWithDataForInitialMicromonSelectionScreenAndDirection(
                gd->generateDataForMicromonWithLevelAndGrowthRate(name, 1, 0), "Front");
        });
        const Size is = item->getContentSize();
        monster->sprite()->setPosition(Vec2(is.width * 0.5f - (_usingIPad ? 12.0f : 6.0f),
                                            is.height * 0.5f - (_usingIPad ? 20.0f : 10.0f)));
        item->addChild(monster, 1);
        if (!gd->ultraLowQualityMode())
        {
            monster->sprite()->setScale(0.8f);
            monster->playIdleAnimation();
        }
        else
            ultraLowQualityIdle(monster);

        const std::string lname = lowercase(name);
        if (lname == "gust")
        {
            float dy = gd->ultraLowQualityMode() ? (_usingIPad ? 32.0f : 16.0f) : (_usingIPad ? 16.0f : 8.0f);
            monster->setPosition(Vec2(monster->getPosition().x, monster->getPosition().y + dy));
        }
        else if (lname == "crystoise")
            monster->setPosition(Vec2(monster->getPosition().x, monster->getPosition().y - (_usingIPad ? 6.0f : 3.0f)));

        auto* overlay = Sprite::create("InitialMicromonSelectionSlotOverlay.png");
        overlay->setPosition(Vec2(is.width * 0.5f + (_usingIPad ? 1.0f : 0.5f),
                                  is.height * 0.5f - (_usingIPad ? 2.0f : 1.0f)));
        item->addChild(overlay, 2);
        item->setTag(n);
        overlay->setScale(1.0f);

        if (col > 1)
        {
            ++row;
            col = 0;
        }
        else
            ++col;

        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", name);
        label->setPosition(Vec2(is.width * 0.5f, is.height - label->getContentSize().height * 0.5f));
        item->addChild(label, 1000);

        const std::string element = at(asMap(at(gd->mobimon(), name)), "Element").asString();
        auto* icon = Sprite::create(nsformat("%@_ElementIcon.png", element));
        icon->setPosition(Vec2(is.width - 10.0f * k, 8.0f * k));
        item->addChild(icon, 1000);
        icon->setScale(0.33f);
    }
    _slotsMenu->setPosition(Vec2::ZERO);
    _dialog->addChild(_slotsMenu, 0);
}

// PORT: -[InitialMicromonSelection loadInfo]  @ 0x001a9730
void InitialMicromonSelection::loadInfo()
{
    auto* gd      = GameData::sharedData();
    const float k = _usingIPad ? 2.0f : 1.0f;
    const Size ws = winSize();

    auto* blocker = Sprite::create("InitialMicromonSelectionBackground.png");
    blocker->setAnchorPoint(Vec2::ZERO);
    blocker->setPosition(Vec2::ZERO);
    addChild(blocker, 5);
    blocker->setTag(5);

    setSlotsEnabled(_slotsMenu, false);

    _info = Sprite::create("InitialMicromonSelectionInfoDialog.png");
    _info->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_info, 10);

    const std::string name = _monsters.at(_index);
    auto* monster = mm::create<PROBattleMonster>([&](PROBattleMonster* o) {
        return o->initWithDataForInitialMicromonSelectionScreenAndDirection(
            gd->generateDataForMicromonWithLevelAndGrowthRate(name, 1, 0), "Front");
    });
    monster->sprite()->setPosition(Vec2(k * 0x30, k * 0xb2));
    if (!gd->ultraLowQualityMode())
    {
        monster->sprite()->setScale(1.0f);
        monster->playIdleAnimation();
    }
    else
        ultraLowQualityIdle(monster);
    _info->addChild(monster, 1);

    const std::string lname = lowercase(name);
    if (lname == "gust")
        monster->setPosition(Vec2(monster->getPosition().x, monster->getPosition().y + (_usingIPad ? 16.0f : 8.0f)));
    else if (lname == "crystoise")
        monster->setPosition(Vec2(monster->getPosition().x, monster->getPosition().y - (_usingIPad ? 6.0f : 3.0f)));

    auto* nameLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", name);
    nameLabel->setAnchorPoint(Vec2::ZERO);
    nameLabel->setPosition(Vec2(160.0f * k, 175.0f * k));
    _info->addChild(nameLabel, 0);

    // Position of the micromon in the dex ("SPOT"); when it is missing the index is the list length.
    const ValueVector& order = asList(at(gd->mobimon(), "MICROMON_ORDER"));
    int spot                 = 0;
    for (const auto& entry : order)
    {
        if (lowercase(entry.asString()) == lname)
            break;
        ++spot;
    }
    const char* prefix = "00";
    if (spot > 0x62)
        prefix = "";
    else if (spot > 8)
        prefix = "0";
    auto* numberLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%@%d", std::string(prefix), spot + 1));
    numberLabel->setAnchorPoint(Vec2::ZERO);
    numberLabel->setPosition(Vec2(120.0f * k, 198.0f * k));
    _info->addChild(numberLabel, 0);

    // Description, wrapped at 40 characters.
    // Quirk kept: the original splits on a run of 38 spaces, which the shipped descriptions do not contain,
    // so the whole text normally ends up on a single line.
    const ValueMap& micromon = asMap(at(gd->mobimon(), name));
    std::vector<std::string> parts = split(at(micromon, "Description").asString(), std::string(38, ' '));
    std::vector<std::string> lines{""};
    for (const auto& part : parts)
    {
        if (lines.back().size() + part.size() > 0x28)
            lines.push_back("");
        lines.back() += nsformat(" %@", part);
    }
    int y = 0x66;
    for (const auto& line : lines)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", line);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(k * 0x15, k * y));
        _info->addChild(label, 0);
        label->setScale(0.63f);
        y -= 9;
    }

    const std::string element = at(micromon, "Element").asString();
    auto* elementLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", element);
    elementLabel->setAnchorPoint(Vec2::ZERO);
    elementLabel->setPosition(Vec2(monster->getPosition().x, _usingIPad ? 308.0f : 154.0f));
    _info->addChild(elementLabel, 2);

    auto* icon = Sprite::create(nsformat("%@_ElementIcon.png", element));
    icon->setPosition(Vec2(k * 0x4b, k * 0x9b));
    icon->setScale(0.5f);
    _info->addChild(icon, 2);

    auto* take = MenuItemImage::create("InitialMicromonSelectionInfoDialogTake1.png",
                                       "InitialMicromonSelectionInfoDialogTake2.png",
                                       [this](Object* sender) { takeButton(static_cast<Node*>(sender)); });
    auto* back = MenuItemImage::create("InitialMicromonSelectionInfoDialogBack1.png",
                                       "InitialMicromonSelectionInfoDialogBack2.png",
                                       [this](Object* sender) { backButton(static_cast<Node*>(sender)); });
    auto* menu = Menu::create(take, back, nullptr);
    menu->setPosition(Vec2(_info->getContentSize().width * 0.5f, _usingIPad ? 60.0f : 30.0f));
    _info->addChild(menu, 1);
    menu->alignItemsHorizontallyWithPadding(15.0f);
}

// PORT: -[InitialMicromonSelection loadConfirmation]  @ 0x001aa4a8
// (Never called by the original; its art, InitialMicromonSelectionConfirmationDialog*.png, is not in the assets.)
void InitialMicromonSelection::loadConfirmation()
{
    const Size ws = winSize();
    _blackScreen  = fullScreenSprite("BlackScreen.png");
    _blackScreen->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_blackScreen, 100);
    _blackScreen->setOpacity(0xbe);

    _confirmation = Sprite::create("InitialMicromonSelectionConfirmationDialog.png");
    _confirmation->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_confirmation, 0x65);

    auto* yes = MenuItemImage::create("InitialMicromonSelectionConfirmationDialogYes1.png",
                                      "InitialMicromonSelectionConfirmationDialogYes2.png",
                                      [this](Object*) { yesButton(); });
    auto* no  = MenuItemImage::create("InitialMicromonSelectionConfirmationDialogNo1.png",
                                      "InitialMicromonSelectionConfirmationDialogNo2.png",
                                      [this](Object*) { noButton(); });
    _confirmationMenu = Menu::create(yes, no, nullptr);
    _confirmationMenu->setPosition(Vec2(ws.width * 0.5f, _usingIPad ? 160.0f : 80.0f));
    _confirmationMenu->alignItemsHorizontallyWithPadding(_usingIPad ? 80.0f : 40.0f);
    addChild(_confirmationMenu, 0x66);
}

// PORT: -[InitialMicromonSelection slotPressed:]  @ 0x001aa7c0
void InitialMicromonSelection::slotPressed(ax::Node* pressed0)
{
    int tag = pressed0->getTag();
    if (_index == tag)
    {
        Audio::shared().playEffect("UI Select.wav");
        loadInfo();
    }
    else
    {
        Audio::shared().playEffect("UI Cursor.wav");
        _index = tag;
    }
    setAllSlotsToDefault();
    setSlotToSelected(tag);
}

// PORT: -[InitialMicromonSelection takeButton:]  @ 0x001aa87c
void InitialMicromonSelection::takeButton(ax::Node* button0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    removeSelfSafely(button0->getParent());
    yesButton();
}

// PORT: -[InitialMicromonSelection backButton:]  @ 0x001aa8f4
void InitialMicromonSelection::backButton(ax::Node* button0)
{
    Audio::shared().playEffect("UI Back.wav");
    removeSelfSafely(button0->getParent());
    if (_info)
    {
        _info->removeFromParentAndCleanup(true);
        _info = nullptr;
    }
    setSlotsEnabled(_slotsMenu, true);
    if (auto* blocker = getChildByTag(5))
        blocker->removeFromParentAndCleanup(true);
}

// PORT: -[InitialMicromonSelection yesButton]  @ 0x001aaa70
void InitialMicromonSelection::yesButton()
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd                = GameData::sharedData();
    const std::string& name = _monsters.at(_index);
    // [[playerData objectForKey:@"PlayerMobimon"] addObject:...] (a missing list would be a no-op).
    auto append = [&](const char* key, const Value& v) {
        auto it = gd->playerData().find(key);
        if (it != gd->playerData().end() && it->second.getType() == Value::Type::VECTOR)
            it->second.asValueVector().push_back(v);
    };
    append("PlayerMobimon", Value(gd->generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(name, 5, 10, false)));
    append("SeenMicromon", Value(name));
    append("CapturedMicromon", Value(name));
    _showingStarterScene = true;
    if (auto* scene = StarterScene::sceneWithName(name))
        Director::getInstance()->replaceScene(scene);
}

// PORT: -[InitialMicromonSelection noButton]  @ 0x001aac80
void InitialMicromonSelection::noButton()
{
    Audio::shared().playEffect("UI Back.wav");
    // (Any of these may never have been created; the original messaged nil.)
    auto remove = [](auto*& n) {
        if (n)
        {
            n->removeFromParentAndCleanup(true);
            n = nullptr;
        }
    };
    remove(_blackScreen);
    remove(_confirmation);
    remove(_confirmationMenu);
    remove(_info);
    setSlotsEnabled(_slotsMenu, true);
}

// PORT: -[InitialMicromonSelection checkForSlotPress]  @ 0x001aadf4
void InitialMicromonSelection::checkForSlotPress()
{
    // Dims the slot that is being touched (and everything on it).
    for (auto* child : _slotsMenu->getChildren())
    {
        auto* item = dynamic_cast<MenuItem*>(child);
        if (!item)
            continue;
        item->setOpacity(item->isSelected() ? 0x6e : 0xff);
        for (auto* sub : item->getChildren())
        {
            Node* target = sub;
            if (auto* monster = dynamic_cast<PROBattleMonster*>(sub))
                target = monster->sprite();
            target->setOpacity(item->getOpacity());
        }
    }
}

// PORT: -[InitialMicromonSelection setAllSlotsToDefault]  @ 0x001aaff0
void InitialMicromonSelection::setAllSlotsToDefault()
{
    for (auto* child : _slotsMenu->getChildren())
        if (auto* item = dynamic_cast<MenuItemSprite*>(child))
            item->setNormalImage(Sprite::create("InitialMicromonSelectionSlot1.png"));
}

// PORT: -[InitialMicromonSelection setSlotToSelected:]  @ 0x001ab0ec
void InitialMicromonSelection::setSlotToSelected(int selected0)
{
    if (auto* item = dynamic_cast<MenuItemSprite*>(_slotsMenu->getChildren().at(selected0)))
        item->setNormalImage(Sprite::create("InitialMicromonSelectionSlot2.png"));
}

// PORT: +[InitialMicromonSelection scene]  @ 0x001a85e0
ax::Scene* InitialMicromonSelection::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<InitialMicromonSelection>());
    return scene;
}

}  // namespace mm
