#include "game/MLinkerParty.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The party is the save data's own list: the slots show, swap and release its entries.
ValueVector* partyList()
{
    auto& data = GameData::sharedData()->playerData();
    auto it    = data.find("PlayerMobimon");
    if (it != data.end() && it->second.getType() == Value::Type::VECTOR)
        return &it->second.asValueVector();
    return nullptr;
}

size_t partyCount()
{
    const ValueVector* party = partyList();
    return party ? party->size() : 0;
}

ValueMap* partyEntry(size_t index)
{
    ValueVector* party = partyList();
    if (party && index < party->size() && (*party)[index].getType() == Value::Type::MAP)
        return &(*party)[index].asValueMap();
    return nullptr;
}

bool isMode(const std::string& mode, const char* name)
{
    return lowercase(mode) == name;
}

void setItemsEnabled(Node* menu, bool enabled)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
    {
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(enabled);
    }
}

void setImages(MenuItemImage* button, const char* normal, const char* selected = nullptr)
{
    button->setNormalImage(Sprite::create(normal));
    if (selected)
        button->setSelectedImage(Sprite::create(selected));
}

// The four buttons at the right of the screen show their active ("100") or dim ("50") artwork.
void setButtonImages(MenuItemImage* info,
                     MenuItemImage* swap,
                     MenuItemImage* skills,
                     MenuItemImage* release,
                     bool infoOn,
                     bool swapOn,
                     bool skillsOn,
                     bool releaseOn)
{
    setImages(info, infoOn ? "MLinkerPartyInfo100.png" : "MLinkerPartyInfoNew50.png",
              infoOn ? "MLinkerPartyInfoNew50.png" : "MLinkerPartyInfoNew15.png");
    setImages(swap, swapOn ? "MLinkerPartySwap100.png" : "MLinkerPartySwap50.png",
              swapOn ? "MLinkerPartySwap50.png" : "MLinkerPartySwap15.png");
    setImages(skills, skillsOn ? "MLinkerPartySkills100.png" : "MLinkerPartySkills50.png",
              skillsOn ? "MLinkerPartySkills50.png" : "MLinkerPartySkills15.png");
    setImages(release, releaseOn ? "MLinkerPartyRelease100.png" : "MLinkerPartyRelease50.png",
              releaseOn ? "MLinkerPartyRelease50.png" : "MLinkerPartyRelease15.png");
}

Node* ancestor(Node* node, int generations)
{
    while (node && generations-- > 0)
        node = node->getParent();
    return node;
}

// Removes a node whose own action or button callback is still running: it stays alive until the end of
// the frame.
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

MLinkerParty::~MLinkerParty()
{
    // A prompt left open by the hatchery's switch chooser goes away with the screen.
    auto* gd = GameData::sharedData();
    if (gd->hasPrompt())
        gd->removePrompt();
}

ShoppingBars* MLinkerParty::linkerBars()
{
    auto* linker = dynamic_cast<MLinker*>(getParent());
    return linker ? linker->getBars() : nullptr;
}

void MLinkerParty::setLinkerComment(const std::string& text)
{
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
        linker->setComment(text);
}

// PORT: -[MLinkerParty initWithMode:andItem:]  @ 0x00180300
bool MLinkerParty::initWithModeAndItem(const std::string& mode0, const std::string& item1)
{
    if (!ax::Layer::init())
        return false;
    _tempMessageText.clear();
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _mode                          = mode0;
    _item                          = item1;
    _swapMode                      = false;
    _swapping                      = false;
    _waitingForItemTargetSelection = false;
    _stopEverything                = false;
    _usingIPad                     = GameData::sharedData()->ipad();
    _retrieveSwitchMode            = false;
    _enteredOnce                   = false;
    if (isMode(_mode, "retrieveswitch"))
        _retrieveSwitchMode = true;
    loadBackground();
    loadDialog();
    loadMenu();
    loadSlots();
    if (isMode(_mode, "item") || isMode(_mode, "deposit") || isMode(_mode, "retrieveswitch"))
    {
        // Choosing a monster for another screen leaves no use for the four action buttons.
        setImages(_infoButton, "MLinkerPartyInfoNew50.png");
        setImages(_swapButton, "MLinkerPartySwap50.png");
        setImages(_skillsButton, "MLinkerPartySkills50.png");
        setImages(_releaseButton, "MLinkerPartyRelease50.png");
        _releaseButton->setEnabled(false);
        _skillsButton->setEnabled(false);
        _swapButton->setEnabled(false);
        _infoButton->setEnabled(false);
        _releaseButton->setVisible(false);
        _skillsButton->setVisible(false);
        _swapButton->setVisible(false);
        _infoButton->setVisible(false);
    }
    return true;
}

// PORT: -[MLinkerParty onEnter]  @ 0x001806c4
void MLinkerParty::onEnter()
{
    ax::Layer::onEnter();
    if (_enteredOnce)
        return;
    if (_swapMode && !_swapping)
    {
        // Coming back while a swap was half done cancels it.
        if (_handCursor)
        {
            _handCursor->removeFromParentAndCleanup(true);
            _handCursor = nullptr;
        }
        if (auto* slot = _slotsMenu->getChildByTag(_selectedIndex))
            slot->removeChildByTag(100, true);
        _swapMode = false;
        _swapping = false;
        setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
        slotPressed(_slotsMenu->getChildByTag(_selectedIndex));
    }
    if (isMode(_mode, "item") || isMode(_mode, "deposit") || isMode(_mode, "retrieveswitch"))
    {
        if (!isMode(_mode, "retrieveswitch"))
            processItem();
    }
    else
    {
        if (!_skillsDialog && !_infoDialog && !_confirmationDialog)
            slotPressed(_slotsMenu->getChildByTag(0));
    }
    if (!isMode(_mode, "item"))
    {
        setLinkerComment(isMode(_mode, "retrieveswitch") ? "Select a micromon to switch with!"
                                                         : "Party menu. You can modify your party at the hatchery.");
    }
    if (_retrieveSwitchMode)
    {
        loadRetrieveSwitchDialog();
        schedule([this](float) { automaticallyRemoveRetrieveSwitchPrompt(); }, 2.0f,
                 "automaticallyRemoveRetrieveSwitchPrompt");
        loadHandCursorForSlotIndex(0);
        if (auto* slot = dynamic_cast<MenuItemImage*>(_slotsMenu->getChildByTag(0)))
            slot->setNormalImage(Sprite::create("MLinkerPartySlotSelectedNew.png"));
    }
    _enteredOnce = true;
}

// PORT: -[MLinkerParty loadHandCursorForSlotIndex:]  @ 0x00180ba4
void MLinkerParty::loadHandCursorForSlotIndex(int index0)
{
    if (_handCursor)
    {
        _handCursor->removeFromParentAndCleanup(true);
        _handCursor = nullptr;
    }
    const auto& slots = _slotsMenu->getChildren();
    if (index0 < 0 || static_cast<size_t>(index0) >= slots.size())
        return;
    Node* slot  = slots.at(static_cast<ssize_t>(index0));
    _handCursor = Sprite::create("HandCursor.png");
    _handCursor->setAnchorPoint(Vec2(1.0f, 0.0f));
    slot->addChild(_handCursor, 1000);
    const float s = _usingIPad ? 2.0f : 1.0f;
    _handCursor->setPosition(Vec2(-2.0f * s, slot->getContentSize().height - 22.0f * s));
    _handCursor->runAction(RepeatForever::create(
        Sequence::create(MoveBy::create(0.4f, Vec2(7.0f, 0.0f)), MoveBy::create(0.4f, Vec2(-7.0f, 0.0f)), nullptr)));
}

// PORT: -[MLinkerParty loadBackground]  @ 0x00180da8
void MLinkerParty::loadBackground()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode() && !gd->ultraLowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    auto* black = Sprite::create("BlackScreen.png");
    black->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(black, 0);
    black->setOpacity(0xaa);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    auto* base = Sprite::create("General_ButtonBase.png");
    base->setAnchorPoint(Vec2(1.0f, 0.0f));
    base->setPosition(Vec2(winSize().width, _usingIPad ? 50.0f : 25.0f));
    addChild(base, 1);
}

// PORT: -[MLinkerParty loadDialog]  @ 0x00180ffc
void MLinkerParty::loadDialog()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
    _dialog = Sprite::create("MLinkerPartyBG.png");
    _dialog->setAnchorPoint(Vec2(1.0f, 0.5f));
    if (gd->iphone5())
    {
        _dialog->setPosition(Vec2(winSize().width - 150.0f, 154.0f));
    }
    else if (!_usingIPad)
    {
        _dialog->setPosition(Vec2(winSize().width - 100.0f, 154.0f));
    }
    else
    {
        _dialog->setPosition(Vec2(winSize().width - 270.0f, winSize().height * 0.5f - 12.0f));
    }
    addChild(_dialog, 0);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[MLinkerParty loadMenu]  @ 0x001812c0
void MLinkerParty::loadMenu()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _infoButton    = MenuItemImage::create("MLinkerPartyInfo100.png", "MLinkerPartyInfoNew50.png",
                                           [this](ax::Object*) { triggerInfo(); });
    _swapButton    = MenuItemImage::create("MLinkerPartySwap100.png", "MLinkerPartySwap50.png",
                                           [this](ax::Object*) { triggerSwap(); });
    _skillsButton  = MenuItemImage::create("MLinkerPartySkills100.png", "MLinkerPartySkills50.png",
                                           [this](ax::Object*) { triggerSkills(); });
    _releaseButton = MenuItemImage::create("MLinkerPartyRelease100.png", "MLinkerPartyRelease50.png",
                                           [this](ax::Object*) { triggerRelease(); });
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _releaseButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _skillsButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _swapButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _infoButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _menu = Menu::create(_infoButton, _swapButton, _skillsButton, _releaseButton, nullptr);
    _menu->setPosition(Vec2(winSize().width + (_usingIPad ? 10.0f : 5.0f), winSize().height * 0.5f));
    addChild(_menu, 1);
    _menu->alignItemsVerticallyWithPadding(8.0f);

    _backButton =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { triggerBack(); });
    _backButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _backButton->setPosition(Vec2(_usingIPad ? -10.0f : -5.0f, -_menu->getPositionY()));
    _menu->addChild(_backButton, 0);
    if (isMode(_mode, "item"))
    {
        _releaseButton->setEnabled(false);
        _skillsButton->setEnabled(false);
        _swapButton->setEnabled(false);
        _infoButton->setEnabled(false);
    }
}

// PORT: -[MLinkerParty loadSlots]  @ 0x0018175c
void MLinkerParty::loadSlots()
{
    auto* gd = GameData::sharedData();
    unschedule("loadSlots");
    if (_slotsMenu)
    {
        // The hand cursor is a child of one of the slots and goes away with them.
        _handCursor = nullptr;
        detach(_slotsMenu);
    }
    _slotsMenu = Menu::create();
    _slotsMenu->setPosition(Vec2::ZERO);
    _dialog->addChild(_slotsMenu, 0);
    const int s = _usingIPad ? 2 : 1;
    // Six slots in three rows of two; the ones past the party's size are empty.
    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 2; ++col)
        {
            const size_t index = static_cast<size_t>(row * 2 + col);
            MenuItemImage* slot;
            if (index < partyCount())
            {
                slot = MenuItemImage::create("MLinkerPartySlot1.png", "MLinkerPartySlot2.png",
                                             [this](ax::Object* sender) { slotPressed(sender); });
                slot->setTag(static_cast<int>(index));
                const ValueMap* monster = partyEntry(index);
                populateSlotWithMicromonData(slot, monster ? *monster : ValueMap());
            }
            else
            {
                if (gd->lowQualityMode())
                    Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
                slot = MenuItemImage::create("MLinkerPartyEmptySlot1.png", "MLinkerPartyEmptySlot1.png");
                if (gd->lowQualityMode())
                    Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
            }
            const Size size = slot->getContentSize();
            slot->setPosition(Vec2(
                static_cast<float>(s * 85) + static_cast<float>(col) * (size.width + static_cast<float>(s * 12)),
                static_cast<float>(s * 195) - static_cast<float>(row) * (size.height + static_cast<float>(s * 3))));
            _slotsMenu->addChild(slot, 0);
        }
    }
    _swapMode = false;
    _swapping = false;
    if (!_stopEverything)
    {
        setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
        if (!isMode(_mode, "item") && !isMode(_mode, "deposit") && !isMode(_mode, "retrieveswitch"))
            slotPressed(_slotsMenu->getChildByTag(_selectedIndex));
    }
}

// PORT: -[MLinkerParty loadRetrieveSwitchDialog]  @ 0x00181dbc
void MLinkerParty::loadRetrieveSwitchDialog()
{
    auto* gd = GameData::sharedData();
    gd->showPromptWithTextAndDarkScreen("Select a micromon to switch with!", true);
    _backButton->setEnabled(false);
    gd->setMenuToEnabledValue(_slotsMenu, false);
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[MLinkerParty populateSlot:WithMicromonData:]  @ 0x00181e80
void MLinkerParty::populateSlotWithMicromonData(ax::MenuItem* slot0, const ax::ValueMap& data1)
{
    const float s = _usingIPad ? 2.0f : 1.0f;
    // The stroke sits slightly below and left of the bar it frames.
    const Vec2 strokeOffset(3.0f * s, 2.0f * s);
    const ValueMap& stats = asMap(at(data1, "Stats"));

    const int maxHp = objc::intValue(at(stats, "MAXHP"));
    const int hp    = objc::intValue(at(stats, "HP"));
    auto* hpBar     = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartySlotHPBar.png", static_cast<float>(maxHp),
                                                   static_cast<float>(hp));
    });
    hpBar->setPosition(Vec2(76.0f * s, 45.0f * s));
    slot0->addChild(hpBar, 0x14);
    const double hpPercent = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
    if (hpPercent < 30.0)
        hpBar->bar()->setColor(Color3B(255, 0, 0));
    else if (hpPercent < 60.0)
        hpBar->bar()->setColor(Color3B(255, 255, 0));
    else
        hpBar->bar()->setColor(Color3B(0, 255, 0));
    auto* hpLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", hp, maxHp));
    hpLabel->setScale(0.7f);
    hpLabel->setAnchorPoint(Vec2::ZERO);
    hpLabel->setPosition(Vec2(77.0f * s, static_cast<float>(46.5 * static_cast<double>(s))));
    slot0->addChild(hpLabel, 0x14);
    auto* hpStroke = Sprite::create("MLinkerPartySlotBarStroke.png");
    hpStroke->setAnchorPoint(Vec2::ZERO);
    hpStroke->setPosition(hpBar->getPosition() - strokeOffset);
    slot0->addChild(hpStroke, 0x19);
    hpBar->setTag(0x3e9);
    hpLabel->setTag(0x7d1);

    const int maxEp = objc::intValue(at(stats, "MAXEP"));
    const int ep    = objc::intValue(at(stats, "EP"));
    auto* epBar     = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartySlotEPBar.png", static_cast<float>(maxEp),
                                                   static_cast<float>(ep));
    });
    epBar->setPosition(Vec2(76.0f * s, 27.0f * s));
    slot0->addChild(epBar, 0x14);
    auto* epLabel = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", ep, maxEp));
    epLabel->setScale(0.7f);
    epLabel->setAnchorPoint(Vec2::ZERO);
    epLabel->setPosition(Vec2(77.0f * s, static_cast<float>(28.5 * static_cast<double>(s))));
    slot0->addChild(epLabel, 0x14);
    auto* epStroke = Sprite::create("MLinkerPartySlotBarStroke.png");
    epStroke->setAnchorPoint(Vec2::ZERO);
    epStroke->setPosition(epBar->getPosition() - strokeOffset);
    slot0->addChild(epStroke, 0x19);
    epBar->setTag(0x3ea);
    epLabel->setTag(0x7d2);

    const int nextExp = objc::intValue(at(stats, "NEXTEXP"));
    const int exp     = objc::intValue(at(stats, "EXP"));
    auto* expBar      = mm::create<PROBar>([&](PROBar* o) {
        return o->initWithFileAndMaxAndCurrent("MLinkerPartySlotEXPBar.png", static_cast<float>(nextExp),
                                                    static_cast<float>(exp));
    });
    expBar->setPosition(Vec2(56.0f * s, static_cast<float>(9.5 * static_cast<double>(s))));
    slot0->addChild(expBar, 0x14);

    auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", at(data1, "Nickname").asString());
    nickname->setScale(0.7f);
    nickname->setAnchorPoint(Vec2::ZERO);
    nickname->setPosition(Vec2(5.0f * s, 58.0f * s));
    slot0->addChild(nickname, 0x14);

    auto* level = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats, "LEVEL"))));
    level->setScale(0.7f);
    level->setAnchorPoint(Vec2::ZERO);
    level->setPosition(Vec2(118.0f * s, 58.0f * s));
    slot0->addChild(level, 0x14);

    auto* growth = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats, "GROWTH"))));
    growth->setScale(0.7f);
    growth->setAnchorPoint(Vec2::ZERO);
    growth->setPosition(Vec2(121.0f * s, 12.0f * s));
    slot0->addChild(growth, 0x14);

    auto* elementBox = Sprite::create("MLinkerPartySlotElementBox.png");
    elementBox->setAnchorPoint(Vec2(1.0f, 0.0f));
    elementBox->setPosition(Vec2(52.0f * s, 8.0f * s));
    slot0->addChild(elementBox, 10);

    auto* icon = Sprite::create(nsformat("%@_ATB.png", at(data1, "Name").asString()));
    icon->setPosition(Vec2(29.0f * s, 32.0f * s));
    icon->setScale(1.08f);
    slot0->addChild(icon, 5);

    const ValueMap& info = asMap(at(GameData::sharedData()->mobimon(), at(data1, "Name").asString()));
    auto* element        = Sprite::create(nsformat("%@_ElementIcon.png", objc::str(at(info, "Element"))));
    element->setPosition(Vec2(8.0f * s, 8.0f * s));
    element->setScale(0.35f);
    elementBox->addChild(element, 0);
}

// PORT: -[MLinkerParty slotPressed:]  @ 0x00182a08
void MLinkerParty::slotPressed(ax::Object* pressed0)
{
    auto* gd = GameData::sharedData();
    if (_confirmationDialog || _message || _stopEverything)
        return;
    if (gd->hasPrompt())
    {
        // Tapping a slot while the switch prompt is up only dismisses the prompt.
        gd->removePrompt();
        _backButton->setEnabled(true);
        gd->setMenuToEnabledValue(_slotsMenu, true);
        return;
    }
    auto* pressedNode  = dynamic_cast<Node*>(pressed0);
    const unsigned tag = static_cast<unsigned>(pressedNode ? pressedNode->getTag() : 0);
    if (isMode(_mode, "deposit"))
    {
        // The hatchery takes the chosen monster out of the party.
        auto* den = dynamic_cast<HatcheryList*>(ancestor(this, 2));
        if (den)
            den->denDepositMicromonAtIndexFromParty(static_cast<int>(tag));
        return;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    if (!_waitingForItemTargetSelection)
    {
        if (!_swapMode)
        {
            for (size_t i = 0; i < partyCount(); ++i)
            {
                if (auto* slot = dynamic_cast<MenuItemImage*>(_slotsMenu->getChildByTag(static_cast<int>(i))))
                    slot->setNormalImage(Sprite::create("MLinkerPartySlot1.png"));
            }
            auto* chosen = dynamic_cast<MenuItemImage*>(_slotsMenu->getChildByTag(static_cast<int>(tag)));
            if (!_retrieveSwitchMode && chosen)
                chosen->setNormalImage(Sprite::create("MLinkerPartySlotSelectedNew.png"));
            _selectedIndex = static_cast<int>(tag);
            loadHandCursorForSlotIndex(static_cast<int>(tag));
            if (_retrieveSwitchMode)
            {
                // The monster in the chosen slot trades places with the one taken out of the den.
                auto& data         = gd->playerData();
                auto storageIt     = data.find("Storage");
                ValueVector* party = partyList();
                if (storageIt != data.end() && storageIt->second.getType() == Value::Type::VECTOR && party)
                {
                    ValueVector& storage  = storageIt->second.asValueVector();
                    const size_t denIndex = static_cast<size_t>(gd->hatcheryRetrieveSwitchIndex());
                    if (denIndex < storage.size() && tag < party->size())
                        std::swap(storage[denIndex], (*party)[tag]);
                }
                loadSlots();
                Audio::shared().playEffect("UI Select Option.wav");
                gd->setMenuToEnabledValue(_slotsMenu, false);
                _backButton->setEnabled(false);
                if (auto* bars = linkerBars())
                    bars->disable();
                schedule([this](float) { finishRetrieveSwitch(); }, 0.75f, "finishRetrieveSwitch");
                loadHandCursorForSlotIndex(static_cast<int>(tag));
                for (size_t i = 0; i < partyCount(); ++i)
                {
                    if (auto* slot = dynamic_cast<MenuItemImage*>(_slotsMenu->getChildByTag(static_cast<int>(i))))
                        slot->setNormalImage(Sprite::create("MLinkerPartySlot1.png"));
                }
                if (auto* slot = dynamic_cast<MenuItemImage*>(_slotsMenu->getChildByTag(static_cast<int>(tag))))
                    slot->setNormalImage(Sprite::create("MLinkerPartySlotSelectedNew.png"));
            }
        }
        else if (tag < partyCount() && tag != static_cast<unsigned>(_selectedIndex) && !_swapping)
        {
            // Swapping: the two entries trade places in the party and their slots slide over each other
            // before the slots are rebuilt.
            ValueVector* party = partyList();
            std::swap((*party)[static_cast<size_t>(_selectedIndex)], (*party)[tag]);
            Node* from = _slotsMenu->getChildByTag(_selectedIndex);
            if (from)
                from->removeChildByTag(100, true);
            Node* to = _slotsMenu->getChildByTag(static_cast<int>(tag));
            if (from && to)
            {
                from->runAction(Sequence::create(MoveTo::create(0.25f, to->getPosition()),
                                                 CallFunc::create([this] { loadSlots(); }), nullptr));
                to->runAction(MoveTo::create(0.25f, from->getPosition()));
            }
            _selectedIndex = static_cast<int>(tag);
            _swapping      = true;
        }
        if (!isMode(_mode, "item"))
            return;
        // Choosing a monster for an item leaves the four action buttons dim.
        setImages(_infoButton, "MLinkerPartyInfoNew50.png");
        setImages(_swapButton, "MLinkerPartySwap50.png");
        setImages(_skillsButton, "MLinkerPartySkills50.png");
        setImages(_releaseButton, "MLinkerPartyRelease50.png");
    }
    else
    {
        _selectedIndex    = static_cast<int>(tag);
        ValueMap* monster = partyEntry(tag);
        if (monster && gd->canItemBeUsedOnMicromonItemName(*monster, _item))
        {
            loadConfirmationDialogWithTextAndYesAndNoAndItemName(
                nsformat("Apply %@ on %@?", _item, lowercase(at(*monster, "Nickname").asString())),
                [this] { applyItemOnSelectedMonster(); }, [this] { closeConfirmationDialog(); }, _item);
            return;
        }
        Audio::shared().playEffect("UI Error.wav");
        loadMessageWithText("This micromon doesn't need this item!");
    }
}

// PORT: -[MLinkerParty finishRetrieveSwitch]  @ 0x00183538
void MLinkerParty::finishRetrieveSwitch()
{
    unschedule("finishRetrieveSwitch");
    Audio::shared().playEffect("UI Back.wav");
    if (auto* den = dynamic_cast<HatcheryList*>(ancestor(this, 2)))
        den->denFinishedRetrieveSwitch();
}

// PORT: -[MLinkerParty automaticallyRemoveRetrieveSwitchPrompt]  @ 0x001835c0
void MLinkerParty::automaticallyRemoveRetrieveSwitchPrompt()
{
    unschedule("automaticallyRemoveRetrieveSwitchPrompt");
    auto* gd = GameData::sharedData();
    if (!gd->hasPrompt())
        return;
    gd->removePrompt();
    _backButton->setEnabled(true);
    gd->setMenuToEnabledValue(_slotsMenu, true);
}

// PORT: -[MLinkerParty triggerInfo]  @ 0x00183680
void MLinkerParty::triggerInfo()
{
    if (_swapMode)
        return;
    Audio::shared().playEffect("UI Open Menu.wav");
    if (ValueMap* monster = partyEntry(static_cast<size_t>(_selectedIndex)))
        loadPartyInfoWithData(*monster);
    setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, false, false, false);
}

// PORT: -[MLinkerParty triggerSwap]  @ 0x001838cc
void MLinkerParty::triggerSwap()
{
    auto* gd = GameData::sharedData();
    if (partyCount() < 2)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadMessageWithText("You need at least 2 micromon!");
        setItemsEnabled(_menu, false);
        setItemsEnabled(_slotsMenu, false);
    }
    else if (!_swapMode)
    {
        Audio::shared().playEffect("UI Select.wav");
        _swapMode = true;
        setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, false, true, false, false);
        Node* slot = _slotsMenu->getChildByTag(_selectedIndex);
        if (gd->lowQualityMode())
            Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
        auto* overlay   = Sprite::create("MLinkerPartySlotSwap.png");
        const Size size = slot ? slot->getContentSize() : Size::ZERO;
        overlay->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
        if (slot)
            slot->addChild(overlay, 100);
        overlay->setTag(100);
        if (gd->lowQualityMode())
            Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    }
}

// PORT: -[MLinkerParty triggerSkills]  @ 0x00183e78
void MLinkerParty::triggerSkills()
{
    if (_swapMode)
        return;
    Audio::shared().playEffect("UI Select.wav");
    if (ValueMap* monster = partyEntry(static_cast<size_t>(_selectedIndex)))
        loadPartySkillsWitthData(*monster);
    setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, false, false, true, false);
}

// PORT: -[MLinkerParty triggerRelease]  @ 0x001840c4
void MLinkerParty::triggerRelease()
{
    if (partyCount() < 2)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadMessageWithText("You can't release your only micromon!");
        setItemsEnabled(_menu, false);
        setItemsEnabled(_slotsMenu, false);
    }
    else if (!_swapMode)
    {
        setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, false, false, false, true);
        Audio::shared().playEffect("UI Select.wav");
        ValueMap* monster = partyEntry(static_cast<size_t>(_selectedIndex));
        showReleaseConfirmationDialog(monster ? at(*monster, "Name").asString() : std::string());
    }
}

// PORT: -[MLinkerParty triggerBack]  @ 0x00184534
void MLinkerParty::triggerBack()
{
    Audio::shared().playEffect("UI Back.wav");
    if (isMode(_mode, "item"))
    {
        // The party chooser sits in the MLinker of the item dialog, which belongs to the backpack.
        if (auto* backpack = dynamic_cast<Backpack*>(ancestor(this, 3)))
            backpack->mlinkerPartyCancel();
        return;
    }
    if (isMode(_mode, "deposit"))
    {
        if (auto* den = dynamic_cast<HatcheryList*>(ancestor(this, 2)))
            den->denCancelMicromonDeposit();
        return;
    }
    if (_infoDialog || _skillsDialog)
    {
        if (_infoDialog)
        {
            _infoDialog->removeFromParentAndCleanup(true);
            _infoDialog = nullptr;
        }
        else
        {
            _skillsDialog->removeFromParentAndCleanup(true);
            _skillsDialog = nullptr;
        }
        _releaseButton->setEnabled(true);
        _skillsButton->setEnabled(true);
        _swapButton->setEnabled(true);
        _infoButton->setEnabled(true);
        modifyMenuWithEnabledValue(_slotsMenu, true);
        _dialog->setVisible(true);
        setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
        setLinkerComment("Party menu.");
        return;
    }
    if (!_swapMode)
    {
        if (!_retrieveSwitchMode)
        {
            if (auto* linker = dynamic_cast<MLinker*>(getParent()))
                linker->closePartyInfoDialog();
        }
        else if (auto* den = dynamic_cast<HatcheryList*>(ancestor(this, 2)))
        {
            den->denCancelMicromonRetrieveSwitch();
        }
        return;
    }
    if (_swapping)
        return;
    // Backing out of a swap that has not started.
    if (_handCursor)
    {
        _handCursor->removeFromParentAndCleanup(true);
        _handCursor = nullptr;
    }
    if (auto* slot = _slotsMenu->getChildByTag(_selectedIndex))
        slot->removeChildByTag(100, true);
    _swapMode = false;
    _swapping = false;
    setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
    slotPressed(_slotsMenu->getChildByTag(_selectedIndex));
}

// PORT: -[MLinkerParty loadPartyInfoWithData:]  @ 0x00184b4c
void MLinkerParty::loadPartyInfoWithData(ax::ValueMap& data0)
{
    if (_infoDialog)
    {
        _infoDialog->removeFromParentAndCleanup(true);
        _infoDialog = nullptr;
    }
    _infoDialog = mm::create<MLinkerPartyInfo>([&](MLinkerPartyInfo* o) { return o->initWithData(data0); });
    if (!_infoDialog)
        return;
    _infoDialog->setPosition(Vec2::ZERO);
    addChild(_infoDialog, 1000);
    _releaseButton->setEnabled(false);
    _skillsButton->setEnabled(false);
    _swapButton->setEnabled(false);
    _infoButton->setEnabled(false);
    modifyMenuWithEnabledValue(_slotsMenu, false);
    _dialog->setVisible(false);
}

// PORT: -[MLinkerParty loadPartySkillsWitthData:]  @ 0x00184cbc
void MLinkerParty::loadPartySkillsWitthData(ax::ValueMap& data0)
{
    if (_skillsDialog)
    {
        _skillsDialog->removeFromParentAndCleanup(true);
        _skillsDialog = nullptr;
    }
    _skillsDialog = mm::create<MLinkerPartySkills>([&](MLinkerPartySkills* o) { return o->initWithData(data0); });
    if (!_skillsDialog)
        return;
    _skillsDialog->setPosition(Vec2::ZERO);
    addChild(_skillsDialog, 1000);
    _releaseButton->setEnabled(false);
    _skillsButton->setEnabled(false);
    _swapButton->setEnabled(false);
    _infoButton->setEnabled(false);
    modifyMenuWithEnabledValue(_slotsMenu, false);
    _dialog->setVisible(false);
}

// PORT: -[MLinkerParty processItem]  @ 0x00184e2c
void MLinkerParty::processItem()
{
    if (!itemIsForWholeParty())
    {
        setLinkerComment(nsformat("Select a micromon to apply %@.", _item));
        _waitingForItemTargetSelection = true;
        setLinkerComment("Please select a micromon to apply item.");
        return;
    }
    setLinkerComment(nsformat("Apply %@ on party?", _item));
    showHandCursorOnAllSlots();
    loadConfirmationDialogWithTextAndYesAndNoAndItemName(nsformat("Apply %@ on party?", _item), [this] {
        applyItemOnWholeParty();
    }, [this] { cancelUsageOfPartyWideItem(); }, _item);
}

// PORT: -[MLinkerParty itemIsForWholeParty]  @ 0x00184f6c
bool MLinkerParty::itemIsForWholeParty()
{
    const ValueMap& info = asMap(at(GameData::sharedData()->itemsData(), _item));
    return lowercase(objc::str(at(info, "Target"))) == "party";
}

// PORT: -[MLinkerParty loadMessageWithText:]  @ 0x00184ffc
void MLinkerParty::loadMessageWithText(const std::string& text0)
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _message = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _message->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    if (_usingIPad)
        _message->setScale(1.2f);
    addChild(_message, 1000);

    auto* label     = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    const Size size = _message->getContentSize();
    const float s   = _usingIPad ? 2.0f : 1.0f;
    label->setPosition(Vec2(size.width * 0.5f - 4.0f * s, size.height * 0.5f + 13.0f * s));
    label->setScale(0.68f);
    _message->addChild(label, 0);
    label->setOpacity(0);
    _message->setOpacity(0);
    label->runAction(FadeTo::create(0.2f, 255));
    _message->runAction(FadeTo::create(0.2f, 255));
    modifyMenuWithEnabledValue(_slotsMenu, false);
    _backButton->setEnabled(false);
    if (auto* bars = linkerBars())
        bars->disable();
}

// PORT: -[MLinkerParty ccTouchesEnded:withEvent:]  @ 0x001853e0
void MLinkerParty::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    auto* gd = GameData::sharedData();
    if (gd->hasPrompt())
    {
        gd->removePrompt();
        _backButton->setEnabled(true);
        gd->setMenuToEnabledValue(_slotsMenu, true);
        Audio::shared().playEffect("UI Cursor.wav");
    }
    if (!_message)
        return;
    // Tapping anywhere closes a message.
    setItemsEnabled(_menu, false);
    Audio::shared().playEffect("UI Back.wav");
    _message->removeFromParentAndCleanup(true);
    _message = nullptr;
    modifyMenuWithEnabledValue(_menu, true);
    modifyMenuWithEnabledValue(_slotsMenu, true);
    if (auto* bars = linkerBars())
        bars->enable();
    _backButton->setEnabled(true);
    if (_stopEverything)
    {
        // The item was used: back to the backpack.
        if (auto* dialog = dynamic_cast<BackpackItemDialog*>(ancestor(this, 2)))
            dialog->returningFromPartyScreen();
    }
}

// PORT: -[MLinkerParty modifyMenu:withEnabledValue:]  @ 0x001856ac
void MLinkerParty::modifyMenuWithEnabledValue(ax::Node* menu0, bool value1)
{
    setItemsEnabled(menu0, value1);
}

// PORT: -[MLinkerParty loadConfirmationDialogWithText:andYes:andNo:andItemName:]  @ 0x0018574c
void MLinkerParty::loadConfirmationDialogWithTextAndYesAndNoAndItemName(const std::string& text0,
                                                                        std::function<void()> yes1,
                                                                        std::function<void()> no2,
                                                                        const std::string& name3)
{
    auto* gd = GameData::sharedData();
    Audio::shared().playEffect("UI Cursor.wav");
    _yesSelector = yes1;
    _noSelector  = no2;
    if (gd->lowQualityMode() && !gd->ultraLowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _confirmationDialog = Sprite::create("MLinkerPartyItemConfirmationDialogBG.png");
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    _confirmationDialog->setAnchorPoint(Vec2(0.5f, 0.5f));
    _confirmationDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    if (_usingIPad)
        _confirmationDialog->setScale(1.2f);
    addChild(_confirmationDialog, 1000000);

    const float s = _usingIPad ? 2.0f : 1.0f;
    auto* yes     = MenuItemImage::create("HatcheryBuyDialogBuy1.png", "HatcheryBuyDialogBuy2.png",
                                          [yes1](ax::Object*) { yes1(); });
    auto* no      = MenuItemImage::create("HatcheryBuyDialogCancel1.png", "HatcheryBuyDialogCancel2.png",
                                          [no2](ax::Object*) { no2(); });
    auto* menu    = Menu::create(no, yes, nullptr);
    menu->setPosition(Vec2(_confirmationDialog->getContentSize().width * 0.5f + 50.0f * s, 110.0f * s));
    menu->alignItemsHorizontallyWithPadding(5.0f);
    _confirmationDialog->addChild(menu, 100);

    auto* text = Label::createWithBMFont("KarnivoreBlack22.fnt", lowercase(text0));
    text->setAnchorPoint(Vec2::ZERO);
    text->setPosition(Vec2(180.0f * s, 135.0f * s));
    text->setScale(0.7f);
    _confirmationDialog->addChild(text, 100);
    modifyMenuWithEnabledValue(_slotsMenu, false);

    auto* icon = Sprite::create(at(asMap(at(gd->itemsData(), name3)), "Icon").asString());
    icon->setPosition(Vec2(142.0f * s, 170.0f * s));
    _confirmationDialog->addChild(icon, 100);
    _backButton->setEnabled(false);

    auto* itemName = Label::createWithBMFont("KarnivoreBlack22.fnt", _item);
    itemName->setAnchorPoint(Vec2::ZERO);
    itemName->setPosition(Vec2(180.0f * s, 157.0f * s));
    _confirmationDialog->addChild(itemName, 100);
}

void MLinkerParty::spawnItemParticles(ax::Node* target, const ax::Color3B& color)
{
    if (!target)
        return;
    const int s = _usingIPad ? 2 : 1;
    // Position and the scatter use unsigned arithmetic, as the original does: a spark whose random
    // height falls under the margin wraps to a huge y and lands off screen.
    const uint32_t width  = static_cast<uint32_t>(static_cast<int>(target->getContentSize().width));
    const uint32_t height = static_cast<uint32_t>(static_cast<int>(target->getContentSize().height));
    for (int i = 0; i < 0x1e; ++i)
    {
        auto* spark      = Sprite::create("WhiteParticle.png");
        const uint32_t x = randomUniform(width);
        const uint32_t y = randomUniform(height) - static_cast<uint32_t>(0x1e * s);
        spark->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
        target->addChild(spark, 1000);
        spark->setOpacity(static_cast<uint8_t>(200 + randomUniform(56)));
        const uint32_t rise = static_cast<uint32_t>(s) * randomUniform(60) + static_cast<uint32_t>(0x3c * s);
        spark->runAction(MoveBy::create(1.5f, Vec2(0.0f, static_cast<float>(rise))));
        spark->runAction(
            Sequence::create(FadeOut::create(static_cast<float>(static_cast<double>(randomUniform(10)) * 0.05 + 1.0)),
                             CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
        spark->setScale(static_cast<float>(static_cast<double>(randomUniform(6)) * 0.1 + 0.5));
        spark->setColor(color);
    }
}

// PORT: -[MLinkerParty applyItemOnSelectedMonster]  @ 0x00185ce8
void MLinkerParty::applyItemOnSelectedMonster()
{
    auto* gd = GameData::sharedData();
    auto it  = gd->itemsData().find(_item);
    if (it != gd->itemsData().end() && it->second.getType() == Value::Type::MAP)
    {
        ValueMap& info = it->second.asValueMap();
        info["Amount"] = Value(objc::intValue(at(info, "Amount")) - 1);
    }
    ValueMap* monster = partyEntry(static_cast<size_t>(_selectedIndex));
    if (monster)
        gd->useItemOnMicromon(_item, *monster);
    _stopEverything = true;
    updateSlotBars();
    closeConfirmationDialog();
    _backButton->setEnabled(false);
    modifyMenuWithEnabledValue(_slotsMenu, false);
    _tempMessageText =
        nsformat("%@ applied on %@!", _item, monster ? at(*monster, "Nickname").asString() : std::string());
    schedule([this](float) { displayDelayedMessage(); }, 1.6f, "displayDelayedMessage");
    spawnItemParticles(_slotsMenu->getChildByTag(_selectedIndex), gd->useColorForItem(_item));
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[MLinkerParty applyItemOnWholeParty]  @ 0x00186338
void MLinkerParty::applyItemOnWholeParty()
{
    auto* gd = GameData::sharedData();
    auto it  = gd->itemsData().find(_item);
    if (it != gd->itemsData().end() && it->second.getType() == Value::Type::MAP)
    {
        ValueMap& info = it->second.asValueMap();
        info["Amount"] = Value(objc::intValue(at(info, "Amount")) - 1);
    }
    for (size_t i = 0; i < partyCount(); ++i)
    {
        if (ValueMap* monster = partyEntry(i))
            gd->useItemOnMicromon(_item, *monster);
        setLinkerComment(nsformat("Applying %@ on your whole party...", _item));
    }
    updateSlotBars();
    closeConfirmationDialog();
    const Color3B color = gd->useColorForItem(_item);
    // The hand cursors that marked every slot give way to the sparks.
    for (Node* slot : Vector<Node*>(_slotsMenu->getChildren()))
    {
        slot->removeChildByTag(0x1bc, true);
        spawnItemParticles(slot, color);
    }
    _tempMessageText = nsformat("Applied %@ on whole party!", _item);
    schedule([this](float) { displayDelayedMessage(); }, 1.7f, "displayDelayedMessage");
    _stopEverything = true;
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[MLinkerParty closeConfirmationDialog]  @ 0x00186a8c
void MLinkerParty::closeConfirmationDialog()
{
    detach(_confirmationDialog);
    modifyMenuWithEnabledValue(_slotsMenu, true);
    _backButton->setEnabled(true);
}

// PORT: -[MLinkerParty cancelUsageOfPartyWideItem]  @ 0x00186b00
void MLinkerParty::cancelUsageOfPartyWideItem()
{
    detach(_confirmationDialog);
    if (auto* dialog = dynamic_cast<BackpackItemDialog*>(ancestor(this, 2)))
        dialog->returningFromPartyScreen();
}

// PORT: -[MLinkerParty updateSlotBars]  @ 0x00186b60
void MLinkerParty::updateSlotBars()
{
    const auto& slots = _slotsMenu->getChildren();
    for (size_t i = 0; i < partyCount(); ++i)
    {
        if (i >= slots.size())
            break;
        Node* slot              = slots.at(static_cast<ssize_t>(i));
        const ValueMap& monster = *partyEntry(i);
        const ValueMap& stats   = asMap(at(monster, "Stats"));
        auto* hpBar             = dynamic_cast<PROBar*>(slot->getChildByTag(0x3e9));
        auto* epBar             = dynamic_cast<PROBar*>(slot->getChildByTag(0x3ea));
        const int maxHp         = objc::intValue(at(stats, "MAXHP"));
        const int hp            = objc::intValue(at(stats, "HP"));
        const double percent    = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
        const int maxEp         = objc::intValue(at(stats, "MAXEP"));
        const int ep            = objc::intValue(at(stats, "EP"));
        // The health bar fades to green, yellow or red over two seconds.
        uint8_t red   = 0xff;
        uint8_t green = 0;
        if (percent > 60.0)
        {
            red   = 0;
            green = 0xff;
        }
        else if (percent > 30.0)
        {
            green = 0xff;
        }
        if (hpBar)
        {
            hpBar->setCurrentTarget(static_cast<float>(hp));
            hpBar->bar()->stopAllActions();
            hpBar->bar()->runAction(TintTo::create(2.0f, red, green, 0));
        }
        if (epBar)
            epBar->setCurrentTarget(static_cast<float>(ep));
        if (auto* hpLabel = dynamic_cast<Label*>(slot->getChildByTag(0x7d1)))
            hpLabel->setString(nsformat("%d / %d", hp, maxHp));
        if (auto* epLabel = dynamic_cast<Label*>(slot->getChildByTag(0x7d2)))
            epLabel->setString(nsformat("%d / %d", ep, maxEp));
    }
}

// PORT: -[MLinkerParty displayDelayedMessage]  @ 0x00186f20
void MLinkerParty::displayDelayedMessage()
{
    unschedule("displayDelayedMessage");
    loadMessageWithText(_tempMessageText);
}

// PORT: -[MLinkerParty killSprite:]  @ 0x00186f68
void MLinkerParty::killSprite(ax::Node* sprite0)
{
    // Runs from the sparks' own action, so the sprite is freed after it returns.
    sprite0->retain();
    sprite0->removeFromParentAndCleanup(true);
    sprite0->autorelease();
}

// PORT: -[MLinkerParty showReleaseConfirmationDialog:]  @ 0x00186f7c
void MLinkerParty::showReleaseConfirmationDialog(const std::string& dialog0)
{
    auto* gd = GameData::sharedData();
    detach(_confirmationDialog);
    if (auto* bars = linkerBars())
        bars->disable();
    setItemsEnabled(_menu, false);
    setItemsEnabled(_slotsMenu, false);

    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _confirmationDialog = Sprite::create("HatcheryReleaseDialog.png");
    _confirmationDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_confirmationDialog, 10000);
    const float s = _usingIPad ? 2.0f : 1.0f;
    auto* menu    = Menu::create();
    menu->setPosition(Vec2::ZERO);
    _confirmationDialog->addChild(menu, 0);
    auto* yes = MenuItemImage::create("HatcheryBuyDialogBuy1.png", "HatcheryBuyDialogBuy2.png",
                                      [this](ax::Object*) { yesRelease(); });
    yes->setTag(0);
    yes->setPosition(Vec2(374.0f * s, 100.0f * s));
    menu->addChild(yes);
    auto* no = MenuItemImage::create("HatcheryBuyDialogCancel1.png", "HatcheryBuyDialogCancel2.png",
                                     [this](ax::Object*) { noRelease(); });
    no->setTag(1);
    no->setPosition(Vec2(264.0f * s, 100.0f * s));
    menu->addChild(no);

    auto* name = Label::createWithBMFont("KarnivoreBlack22.fnt", dialog0);
    name->setAnchorPoint(Vec2::ZERO);
    name->setPosition(Vec2(224.0f * s, 157.0f * s));
    _confirmationDialog->addChild(name, 1000);
    auto* portrait = Sprite::create(nsformat("%@_ATB.png", dialog0));
    portrait->setPosition(Vec2(169.0f * s, 183.0f * s));
    portrait->setScale(1.5f);
    _confirmationDialog->addChild(portrait, 100);
    if (gd->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[MLinkerParty yesRelease]  @ 0x00187598
void MLinkerParty::yesRelease()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_confirmationDialog);
    if (auto* bars = linkerBars())
        bars->enable();
    setItemsEnabled(_menu, true);
    // The released monster leaves the save data's party.
    if (ValueVector* party = partyList())
    {
        if (static_cast<size_t>(_selectedIndex) < party->size())
            party->erase(party->begin() + _selectedIndex);
    }
    loadSlots();
    setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
}

// PORT: -[MLinkerParty noRelease]  @ 0x001878f4
void MLinkerParty::noRelease()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_confirmationDialog);
    if (auto* bars = linkerBars())
        bars->enable();
    setItemsEnabled(_menu, true);
    setItemsEnabled(_slotsMenu, true);
    setButtonImages(_infoButton, _swapButton, _skillsButton, _releaseButton, true, true, true, true);
}

// PORT: -[MLinkerParty showHandCursorOnAllSlots]  @ 0x00187c7c
void MLinkerParty::showHandCursorOnAllSlots()
{
    const float s = _usingIPad ? 2.0f : 1.0f;
    for (Node* slot : Vector<Node*>(_slotsMenu->getChildren()))
    {
        // Empty slots have no tag; a tag is compared as an unsigned number.
        if (static_cast<unsigned>(slot->getTag()) >= partyCount())
            continue;
        auto* cursor = Sprite::create("HandCursor.png");
        cursor->setAnchorPoint(Vec2(1.0f, 0.0f));
        slot->addChild(cursor, 1000);
        cursor->setPosition(Vec2(-2.0f * s, slot->getContentSize().height - 22.0f * s));
        // The cursors flicker to mark that the item goes to the whole party.
        cursor->runAction(
            RepeatForever::create(Sequence::create(FadeTo::create(0.01f, 100), DelayTime::create(0.02f),
                                                   FadeTo::create(0.01f, 190), DelayTime::create(0.02f), nullptr)));
        cursor->setTag(0x1bc);
    }
}

}  // namespace mm
