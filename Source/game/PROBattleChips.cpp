#include "game/PROBattleChips.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 1)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8);
    else if (n == 6)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    else if (n == 7)
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
}

// Chip kinds by slot: standard, super, golden (the master chip).
const char* const kSlotImages[3] = {"PROBattleChipsNormal", "PROBattleChipsSuper", "PROBattleChipsMaster"};
const char* const kChipNames[3]  = {"Standard Chip", "Super Chip", "Golden Chip"};

// Shows every child, or only the black backdrop (tag 10) when `onlyBackdrop` is set.
void showChildren(ax::Node* node, bool onlyBackdrop)
{
    for (auto* child : node->getChildren())
        child->setVisible(!onlyBackdrop || child->getTag() == 10);
}
}  // namespace

// PORT: -[PROBattleChips initWithChanceForA:andChanceForB:andCategory:]  @ 0x001b7f78
bool PROBattleChips::initWithChanceForAAndChanceForBAndCategory(float a0, float b1, const std::string& category2)
{
    if (!ax::Layer::init())
        return false;
    // [self setIsTouchEnabled:YES]: a tap dismisses the "no chips" message.
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _usingIPad = GameData::sharedData()->ipad();
    // Capture chances of the standard and super chip; the golden chip always captures.
    _chances = {Value(a0), Value(b1), Value(100.0f)};
    _chanceLabels.clear();
    _loadedOnce = false;
    _category   = category2;
    return true;
}

// PORT: -[PROBattleChips onEnter]  @ 0x001b8130
void PROBattleChips::onEnter()
{
    ax::Layer::onEnter();
    if (!_loadedOnce)
    {
        loadSlots();
        loadCurrencies();
        loadBackButton();
        loadBackground();
        loadChances();
        _timeCalculated = 0;
        schedule([this](float) { randomizeChanceLabels(); }, 0.05f, "randomizeChanceLabels");
        _loadedOnce = true;
    }
    else if (_notEnoughDiamondsDialog)
    {
        // Back from the diamond shop.
        dismissNotEnoughDiamondsDialog();
    }
}

// PORT: -[PROBattleChips loadBackground]  @ 0x001b822c
void PROBattleChips::loadBackground()
{
    const bool lowQuality = GameData::sharedData()->lowQualityMode();
    if (lowQuality)
        setAlphaFormat(6);
    auto* black = Sprite::create("General_BlackScreen.png");
    if (lowQuality)
        setAlphaFormat(7);
    black->setAnchorPoint(Vec2::ZERO);
    black->setPosition(Vec2::ZERO);
    addChild(black, 0);
    black->setOpacity(255);
    black->setTag(10);

    if (battleScene()->tutorial())
        return;

    auto* topBar = Sprite::create("PROBattleChipsTopBar.png");
    topBar->setAnchorPoint(Vec2(0.0f, 1.0f));
    if (!GameData::sharedData()->iphone5())
        topBar->setPosition(Vec2(_usingIPad ? -80.0f : -40.0f, winSize().height));
    else
        topBar->setPosition(Vec2(0.0f, winSize().height));
    addChild(topBar, 1);

    auto* commentary = Sprite::create("PROBattleCommentaryBG.png");
    commentary->setAnchorPoint(Vec2(1.0f, 0.0f));
    const Size cancelSize = _cancelButton ? _cancelButton->getContentSize() : Size::ZERO;
    commentary->setPosition(Vec2(winSize().width - cancelSize.width + (_usingIPad ? 2.0f : 1.0f), 0.0f));
    addChild(commentary, 100);

    auto* hint = Label::createWithBMFont("KarnivoreBlack22.fnt", "Better chips have a greater capture ratio!");
    hint->setAnchorPoint(Vec2::ZERO);
    const float unit = _usingIPad ? 2.0f : 1.0f;
    hint->setPosition(Vec2(unit * 5.0f, unit));
    addChild(hint, 101);
    hint->setTag(100);
}

// PORT: -[PROBattleChips loadSlots]  @ 0x001b862c
void PROBattleChips::loadSlots()
{
    PROBattleTutorial* tutorial = battleScene()->tutorial();
    GameData* data              = GameData::sharedData();
    const int counts[3]         = {data->normalChips(), data->superChips(), data->masterChips()};

    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 1000);
    _slotsMenu = Menu::create();
    _slotsMenu->setPosition(Vec2::ZERO);
    addChild(_slotsMenu, 1000);

    const float unit    = _usingIPad ? 2.0f : 1.0f;
    const float labelY  = _usingIPad ? 316.0f : 158.0f;
    const int slotCount = tutorial ? 1 : 3;
    for (int i = 0; i < slotCount; ++i)
    {
        auto* slot =
            MenuItemImage::create(std::string(kSlotImages[i]) + ".png", std::string(kSlotImages[i]) + "Pressed.png",
                                  [this](ax::Object* sender) { slotPressed(sender); });
        slot->setTag(i);
        const float fi    = static_cast<float>(i);
        const float width = slot->getContentSize().width;
        const Size win    = winSize();
        if (data->iphone5())
            slot->setPosition(Vec2(fi * (width + 40.0f) + 125.0f, win.height * 0.5f + 20.0f));
        else if (!_usingIPad)
            slot->setPosition(Vec2(fi * (width + 25.0f) + 93.0f, win.height * 0.5f + 20.0f));
        else
            slot->setPosition(Vec2(fi * (width + 75.0f) + 200.0f, win.height * 0.5f + 40.0f));
        _slotsMenu->addChild(slot, 10000);

        const int chance = objc::intValue(_chances.at(i));
        const char* kind = i == 0 ? "STANDARD" : (i == 1 ? "SUPER" : "GOLDEN");

        // The kind and chance labels are laid out but stay hidden; the capture tag below is what shows.
        auto* kindLabel = Label::createWithBMFont("KarnivoreRegular18WhiteOutline.fnt", kind);
        kindLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
        slot->addChild(kindLabel, 0);
        kindLabel->setPosition(
            Vec2(slot->getContentSize().width * 0.5f + 22.0f * unit + (i == 0 ? -10.0f * unit : 0.0f), labelY));

        auto* chanceLabel = Label::createWithBMFont("KarnivoreRegular20WhiteOutline.fnt", nsformat("%d%%", chance));
        chanceLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
        slot->addChild(chanceLabel, 0);
        chanceLabel->setPosition(
            Vec2(slot->getContentSize().width * 0.5f - 22.0f * unit + (i == 0 ? -20.0f * unit : 0.0f), labelY));
        chanceLabel->setVisible(false);
        kindLabel->setVisible(false);

        std::string tag;
        if (i == 0)
            tag = at(asMap(at(data->supportData(), "NormalChipCaptureTags")), _category).asString();
        else if (i == 1)
            tag = at(asMap(at(data->supportData(), "SuperChipCaptureTags")), _category).asString();
        else
            tag = "100% capture";
        if (tutorial)
            tag = "SELECT A CHIP";
        auto* tagLabel = Label::createWithBMFont("KarnivoreRegular20WhiteOutline.fnt", nsformat("%@", tag));
        tagLabel->setAnchorPoint(Vec2(0.5f, 0.0f));
        slot->addChild(tagLabel, 0);
        tagLabel->setPosition(Vec2(slot->getContentSize().width * 0.5f, labelY));
        _chanceLabels.pushBack(chanceLabel);

        if (tutorial)
            slot->setPosition(Vec2(winSize().width * 0.5f, slot->getPosition().y));

        const int prices[3] = {data->normalChipPrice(), data->superChipPrice(), data->masterChipPrice()};
        const int count     = counts[i];
        const float buttonY = _usingIPad ? 190.0f : 70.0f;
        if (count < 1 && i > 1)
        {
            // Out of golden chips: the slot offers to buy one with diamonds.
            auto* more = MenuItemImage::create("PROBattleChipsMore1.png", "PROBattleChipsMore2.png",
                                               [this](ax::Object* sender) { getChipButtonPressed(sender); });
            more->setTag(i);
            more->setPosition(Vec2(slot->getPosition().x, buttonY));
            _menu->addChild(more, 0);

            auto* price = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d", prices[i]));
            price->setPosition(Vec2(82.0f * unit, 21.0f * unit));
            price->setScale(0.9f);
            more->addChild(price, 0);
            price->setColor(Color3B::WHITE);

            auto* diamond = Sprite::create("General_Diamond.png");
            diamond->setPosition(Vec2(56.0f * unit, 22.0f * unit));
            diamond->setScale(0.9f);
            more->addChild(diamond, 10);
        }
        else
        {
            auto* use = MenuItemImage::create("PROBattleChipsUse1.png", "PROBattleChipsUse2.png",
                                              [this](ax::Object* sender) { useChipButtonPressed(sender); });
            use->setTag(i);
            use->setPosition(Vec2(slot->getPosition().x, buttonY));
            _menu->addChild(use, 0);

            auto* owned = Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%d", count));
            owned->setPosition(Vec2(78.0f * unit, 22.0f * unit));
            owned->setScale(0.9f);
            use->addChild(owned, 0);
            owned->setColor(Color3B::WHITE);

            // A standard or super chip slot with none left is dimmed (the tap then shows the error).
            if (i < 2 && count < 1)
            {
                use->setOpacity(120);
                owned->setOpacity(120);
            }
        }
    }
}

// PORT: -[PROBattleChips loadCurrencies]  @ 0x001b9404
void PROBattleChips::loadCurrencies()
{
    if (battleScene()->tutorial())
        return;
    _currencies = mm::create<PROBattleChipsCurrencies>();
    _currencies->setPosition(Vec2::ZERO);
    addChild(_currencies, 10);
}

// PORT: -[PROBattleChips loadBackButton]  @ 0x001b94bc
void PROBattleChips::loadBackButton()
{
    if (battleScene()->tutorial())
        return;
    _backMenu = Menu::create();
    _backMenu->setPosition(Vec2::ZERO);
    addChild(_backMenu, 10);
    _cancelButton =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { backButtonPressed(); });
    _cancelButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _cancelButton->setPosition(Vec2(winSize().width, 0.0f));
    _backMenu->addChild(_cancelButton, 0);
}

// PORT: -[PROBattleChips loadChances]  @ 0x001b9634
void PROBattleChips::loadChances()
{
    auto* bar = Sprite::create("PROBattleChipsChanceBar.png");
    bar->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 602.0f : 270.0f));
    addChild(bar, 100);
}

// PORT: -[PROBattleChips slotPressed:]  @ 0x001b9728
void PROBattleChips::slotPressed(ax::Object* pressed0)
{
    // Tapping a slot presses its use (or buy) button.
    if (auto* item = dynamic_cast<ax::MenuItem*>(_menu->getChildByTag(static_cast<ax::Node*>(pressed0)->getTag())))
        item->activate();
    GameData::sharedData()->setMenuToEnabledValue(_slotsMenu, false);
}

// PORT: -[PROBattleChips useChipButtonPressed:]  @ 0x001b97b4
void PROBattleChips::useChipButtonPressed(ax::Object* pressed0)
{
    const int tag       = static_cast<ax::Node*>(pressed0)->getTag();
    GameData* data      = GameData::sharedData();
    const int counts[3] = {data->normalChips(), data->superChips(), data->masterChips()};
    if (tag < 0 || tag > 2)
        return;
    const int count = counts[tag];

    if (tag == 2)
    {
        // A golden chip is only offered here after it was bought or owned; no stock check.
        data->consumeMasterChip();
    }
    else if (tag == 1)
    {
        if (count < 1)
        {
            Audio::shared().playEffect("UI Error.wav");
            showErrorSprite();
            return;
        }
        data->consumeSuperChip();
    }
    else
    {
        if (count < 1)
        {
            Audio::shared().playEffect("UI Error.wav");
            showErrorSprite();
            return;
        }
        data->consumeNormalChip();
        if (battleScene()->tutorial())
            battleScene()->tutorial()->killLastSprite();
    }

    Audio::shared().playEffect("UI Cursor.wav");
    battleScene()->attemptToCaptureMicromonWithChancesAndChipNamed(_chances.at(tag).asFloat(), kChipNames[tag]);
}

// PORT: -[PROBattleChips getChipButtonPressed:]  @ 0x001b9ab4
void PROBattleChips::getChipButtonPressed(ax::Object* pressed0)
{
    const int tag      = static_cast<ax::Node*>(pressed0)->getTag();
    GameData* data     = GameData::sharedData();
    const int gold     = data->gold();
    const int diamonds = data->diamonds();
    if (tag == 2)
    {
        const int price = data->masterChipPrice();
        if (price <= diamonds)
        {
            Audio::shared().playEffect("UI Select Option.wav");
            data->addDiamonds(-price);
            useChipButtonPressed(pressed0);
            return;
        }
        Audio::shared().playEffect("UI Error.wav");
        showNotEnoughDiamondsDialog();
        return;
    }
    int price;
    if (tag == 1)
        price = data->superChipPrice();
    else if (tag == 0)
        price = data->normalChipPrice();
    else
        return;
    if (price <= gold)
    {
        Audio::shared().playEffect("UI Select Option.wav");
        data->addGold(-price);
        useChipButtonPressed(pressed0);
        return;
    }
    Audio::shared().playEffect("UI Error.wav");
    showNotEnoughGoldDialog();
}

// PORT: -[PROBattleChips backButtonPressed]  @ 0x001b9c90
void PROBattleChips::backButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    battleScene()->cancelChipsSelector();
}

// PORT: -[PROBattleChips showNotEnoughGoldDialog]  @ 0x001b9cf4
void PROBattleChips::showNotEnoughGoldDialog()
{
    if (_notEnoughGoldDialog)
        dismissNotEnoughGoldDialog();
    showChildren(this, true);

    _notEnoughGoldDialog = Sprite::create("PROBattleChipsNotEnoughGold.png");
    const Size win       = winSize();
    _notEnoughGoldDialog->setPosition(Vec2(win.width * 0.5f, win.height * 0.5f + 10.0f));
    addChild(_notEnoughGoldDialog, 20000);

    auto* ok         = MenuItemImage::create("PROBattleChipsNotEnoughGoldOk1.png", "PROBattleChipsNotEnoughGoldOk2.png",
                                             [this](ax::Object*) { dismissNotEnoughGoldDialog(); });
    const float unit = _usingIPad ? 2.0f : 1.0f;
    ok->setPosition(Vec2(225.0f * unit, -17.0f * unit));
    auto* menu = Menu::create(ok, nullptr);
    menu->setPosition(Vec2::ZERO);
    _notEnoughGoldDialog->addChild(menu, 0);
}

// PORT: -[PROBattleChips dismissNotEnoughGoldDialog]  @ 0x001b9fd0
void PROBattleChips::dismissNotEnoughGoldDialog()
{
    Audio::shared().playEffect("UI Cursor.wav");
    if (_notEnoughGoldDialog)
    {
        _notEnoughGoldDialog->removeFromParentAndCleanup(true);
        _notEnoughGoldDialog = nullptr;
    }
    showChildren(this, false);
}

// PORT: -[PROBattleChips showNotEnoughDiamondsDialog]  @ 0x001ba0f8
void PROBattleChips::showNotEnoughDiamondsDialog()
{
    if (_notEnoughDiamondsDialog)
        dismissNotEnoughDiamondsDialog();
    showChildren(this, true);

    _notEnoughDiamondsDialog = Sprite::create("PROBattleChipsNotEnoughDiamonds.png");
    const Size win           = winSize();
    _notEnoughDiamondsDialog->setPosition(Vec2(win.width * 0.5f, win.height * 0.5f + (_usingIPad ? 20.0f : 10.0f)));
    addChild(_notEnoughDiamondsDialog, 20000);

    const float unit = _usingIPad ? 2.0f : 1.0f;
    auto* yes =
        MenuItemImage::create("PROBattleChipsNotEnoughDiamondsYes1.png", "PROBattleChipsNotEnoughDiamondsYes2.png",
                              [this](ax::Object*) { yesGetMoreDiamonds(); });
    yes->setPosition(Vec2(350.0f * unit, -17.0f * unit));
    auto* no = MenuItemImage::create("PROBattleChipsNotEnoughDiamondsNo1.png", "PROBattleChipsNotEnoughDiamondsNo2.png",
                                     [this](ax::Object*) { noGetMoreDiamonds(); });
    no->setPosition(Vec2(240.0f * unit, -17.0f * unit));
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2::ZERO);
    _notEnoughDiamondsDialog->addChild(menu, 0);
}

// PORT: -[PROBattleChips yesGetMoreDiamonds]  @ 0x001ba454
void PROBattleChips::yesGetMoreDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    GameData::sharedData()->setMenuToEnabledValue(_slotsMenu, true);
    // Real-money purchases are free in this port; PremiumShop is not ported yet.
    if (auto* scene = PremiumShop::sceneForBuyingDiamonds())
        ax::Director::getInstance()->pushScene(scene);
}

// PORT: -[PROBattleChips noGetMoreDiamonds]  @ 0x001ba520
void PROBattleChips::noGetMoreDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    GameData::sharedData()->setMenuToEnabledValue(_slotsMenu, true);
    dismissNotEnoughDiamondsDialog();
}

// PORT: -[PROBattleChips dismissNotEnoughDiamondsDialog]  @ 0x001ba5b0
void PROBattleChips::dismissNotEnoughDiamondsDialog()
{
    if (_notEnoughDiamondsDialog)
    {
        _notEnoughDiamondsDialog->removeFromParentAndCleanup(true);
        _notEnoughDiamondsDialog = nullptr;
    }
    showChildren(this, false);
}

// PORT: -[PROBattleChips battleScene]  @ 0x001ba6a4
PROBattleScene* PROBattleChips::battleScene()
{
    return dynamic_cast<PROBattleScene*>(getParent());
}

// PORT: -[PROBattleChips showErrorSprite]  @ 0x001ba6b4
void PROBattleChips::showErrorSprite()
{
    _errorSprite   = Sprite::create("General_BlackScreen.png");
    const Size win = winSize();
    _errorSprite->setPosition(Vec2(win.width * 0.5f, win.height * 0.5f));
    addChild(_errorSprite, 20000);

    GameData* data = GameData::sharedData();
    if (data->lowQualityMode() && !data->ultraLowQualityMode())
        setAlphaFormat(1);
    auto* dialog = Sprite::create("MicroWheelFinishDialog.png");
    if (data->lowQualityMode())
        setAlphaFormat(7);
    const Size backdrop = _errorSprite->getContentSize();
    dialog->setPosition(Vec2(backdrop.width * 0.5f, backdrop.height * 0.5f));
    _errorSprite->addChild(dialog, 0);

    auto* label           = Label::createWithBMFont("KarnivoreRegular9White.fnt", "You don't have any chips!");
    const Size dialogSize = dialog->getContentSize();
    label->setPosition(Vec2(dialogSize.width * 0.5f, dialogSize.height * 0.5f));
    dialog->addChild(label, 0);

    // The slots and buttons stay disabled until a tap removes the message.
    for (auto* child : _menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(false);
    if (_cancelButton)
        _cancelButton->setEnabled(false);
    if (_currencies)
        _currencies->disable();
}

// PORT: -[PROBattleChips killErrorSprite]  @ 0x001baabc
void PROBattleChips::killErrorSprite()
{
    _errorSprite->removeFromParentAndCleanup(true);
    _errorSprite = nullptr;
    for (auto* child : _menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(true);
    if (_cancelButton)
        _cancelButton->setEnabled(true);
    if (_currencies)
        _currencies->enable();
}

// PORT: -[PROBattleChips randomizeChanceLabels]  @ 0x001bac00
void PROBattleChips::randomizeChanceLabels()
{
    // The chances spin through random numbers for 0.65 s, then settle on the real ones.
    _timeCalculated = static_cast<float>(static_cast<double>(_timeCalculated) + 0.05);
    if (static_cast<double>(_timeCalculated) >= 0.65)
    {
        unschedule("randomizeChanceLabels");
        for (ssize_t i = 0; i < _chanceLabels.size(); ++i)
            _chanceLabels.at(i)->setString(nsformat("%d%%", objc::intValue(_chances.at(i))));
    }
    else
    {
        for (auto* label : _chanceLabels)
            label->setString(nsformat("%d%%", static_cast<int>(randomUniform(100))));
    }
}

// PORT: -[PROBattleChips ccTouchesEnded:withEvent:]  @ 0x001bae48
void PROBattleChips::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_errorSprite)
        return;
    killErrorSprite();
    GameData::sharedData()->setMenuToEnabledValue(_slotsMenu, true);
}

}  // namespace mm
