#include "game/MLinker.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The original switches the default texture format to 4444 (6), 8888 (1) or 5551 (7) around
// sprite creation on low-quality devices.
void setAlphaFormat(int format)
{
    switch (format)
    {
    case 6:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
        break;
    case 1:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
        break;
    default:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
        break;
    }
}
}  // namespace

MLinker::~MLinker()
{
    AX_SAFE_RELEASE(_buttonOverlay);
}

// The original enables touches on the layer in every init variant.
void MLinker::enableTouches()
{
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
}

// PORT: -[MLinker updateTrainerTimers]  @ 0x00173e40
void MLinker::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[MLinker checkForSupport]  @ 0x00173ea0
void MLinker::checkForSupport()
{
    GameData::sharedData()->checkForSupport();
    unschedule("checkForSupport");
}

// PORT: -[MLinker init]  @ 0x00173eec
bool MLinker::init()
{
    if (!ax::Layer::init())
        return false;
    enableTouches();
    _usingIPad = GameData::sharedData()->ipad();
    // [CCTextureCache startDisposalPoolNamed:@"mlinker"]: Axmol has no disposal pools.
    loadBars();
    loadBackground();
    loadMenu();
    loadBackButton();
    setComment("MLINKER MAIN MENU.");
    _itemMode = false;
    _savedBGM = GameData::sharedData()->tempBGMBeingPlayed();
    return true;
}

// PORT: -[MLinker initForItem:]  @ 0x00174098
bool MLinker::initForItem(const std::string& item0)
{
    if (!ax::Layer::init())
        return false;
    enableTouches();
    _usingIPad = GameData::sharedData()->ipad();
    loadBars();
    loadBackground();
    loadMenu();
    loadBackButton();
    loadPartyDialogWithModeAndItem("Item", item0);
    _itemMode = true;
    _savedBGM = GameData::sharedData()->tempBGMBeingPlayed();
    return true;
}

// PORT: -[MLinker initForDeposit]  @ 0x001741fc
bool MLinker::initForDeposit()
{
    if (!ax::Layer::init())
        return false;
    enableTouches();
    _usingIPad = GameData::sharedData()->ipad();
    loadBars();
    loadBackground();
    loadMenu();
    loadBackButton();
    setComment("MLINKER MAIN MENU.");
    loadPartyDialogWithModeAndItem("Deposit", "");
    _itemMode = true;
    _savedBGM = GameData::sharedData()->tempBGMBeingPlayed();
    return true;
}

// PORT: -[MLinker initForRetrieveSwitch]  @ 0x00174378
bool MLinker::initForRetrieveSwitch()
{
    if (!ax::Layer::init())
        return false;
    enableTouches();
    _usingIPad = GameData::sharedData()->ipad();
    loadBars();
    loadBackground();
    loadMenu();
    loadBackButton();
    setComment("MLINKER MAIN MENU.");
    loadPartyDialogWithModeAndItem("RetrieveSwitch", "");
    _itemMode = true;
    _savedBGM = GameData::sharedData()->tempBGMBeingPlayed();
    return true;
}

// PORT: -[MLinker onEnter]  @ 0x001744f4
void MLinker::onEnter()
{
    ax::Layer::onEnter();
    auto* gd = GameData::sharedData();
    gd->restorePartyBackup();
    gd->setPartyBackup(ValueVector{});
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    // Coming back from a sub-screen that changed the music: restore the map's track.
    if (gd->tempBGMBeingPlayed() != _savedBGM)
    {
        Audio::shared().playBackgroundMusic(_savedBGM, true);
        gd->setTempBGMBeingPlayed(_savedBGM);
    }
    gd->setGameState(1);
    if (!_itemMode)
        setComment("MLINKER MAIN MENU.");
    if (_bars)
        _bars->updateData();
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[MLinker onExit]  @ 0x001746f8
void MLinker::onExit()
{
    ax::Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[MLinker loadBars]  @ 0x00174744
void MLinker::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForMLinker(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 100);
}

// PORT: -[MLinker loadBackground]  @ 0x001747d4
void MLinker::loadBackground()
{
    const Size ws = winSize();

    // The frozen map behind the menu.
    auto* tex  = GameData::sharedData()->tempScreenshot();
    auto* shot = tex ? Sprite::createWithTexture(tex) : Sprite::create();
    shot->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(shot, 0);

    const bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        setAlphaFormat(6);
    _blackBackground = Sprite::create("General_BlackScreen.png");
    _blackBackground->setAnchorPoint(Vec2::ZERO);
    _blackBackground->setPosition(Vec2(0.0f, 0.0f));
    addChild(_blackBackground, 1);

    _commentBar = Sprite::create("General_CommentBar.png");
    _commentBar->setAnchorPoint(Vec2(1.0f, 0.0f));
    const float backWidth = Sprite::create("General_Back1.png")->getContentSize().width;
    _commentBar->setPosition(Vec2((ws.width - backWidth) + 1.0f, 0.0f));
    addChild(_commentBar, 2);

    _title = Sprite::create("MLinkerTitle.png");
    _title->setAnchorPoint(Vec2(0.0f, 1.0f));
    _title->setPosition(Vec2(6.0f, ws.height - (_usingIPad ? 12.0f : 6.0f)));
    addChild(_title, 1000);

    if (low)
        setAlphaFormat(7);
}

// PORT: -[MLinker loadMenu]  @ 0x00174b68
void MLinker::loadMenu()
{
    auto* gd      = GameData::sharedData();
    const Size ws = winSize();
    const float k = _usingIPad ? 2.0f : 1.0f;
    if (gd->lowQualityMode())
        setAlphaFormat(6);
    _menuBox = Sprite::create("MLinkerMenuBox.png");
    if (!_usingIPad)
        _menuBox->setPosition(Vec2(105.0f, 160.0f));
    else
        _menuBox->setPosition(Vec2(210.0f, ws.height * 0.5f));
    addChild(_menuBox, 3);

    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _menuBox->addChild(_menu, 4);

    static const char* const names[] = {"MLinkerMenuProfile", "MLinkerMenuParty",  "MLinkerMenuSettings",
                                        "MLinkerMenuPedia",   "MLinkerMenuOnline", "MLinkerMenuData"};
    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 2; ++col)
        {
            const int index = row * 2 + col;
            auto* item = MenuItemImage::create(nsformat("%@1.png", names[index]), nsformat("%@2.png", names[index]),
                                               [this](ax::Object* sender) { menuButtonPressed(sender); });
            item->setTag(index);
            static const float rowY[] = {198.0f, 118.0f, 35.0f};
            item->setPosition(Vec2((col == 0 ? 46.0f : 146.0f) * k, rowY[row] * k));
            _menu->addChild(item, 0);
        }
    }
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[MLinker loadBackButton]  @ 0x00174f88
void MLinker::loadBackButton()
{
    auto* menu = Menu::create();
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 3);
    _backButton =
        MenuItemImage::create("General_Back1.png", "General_Back2.png", [this](ax::Object*) { backButtonPressed(); });
    _backButton->setAnchorPoint(Vec2(1.0f, 0.0f));
    _backButton->setPosition(Vec2(winSize().width, 0.0f));
    menu->addChild(_backButton, 0);
}

// PORT: -[MLinker loadProfileDialog]  @ 0x001750c4
void MLinker::loadProfileDialog()
{
    _profileDialog = mm::create<MLinkerProfile>();
    addChild(_profileDialog, 10);
    _activeDialog = _profileDialog;
}

// PORT: -[MLinker loadDatabaseDialog]  @ 0x00175144
void MLinker::loadDatabaseDialog()
{
    _databaseDialog = mm::create<MLinkerDatabase>();
    addChild(_databaseDialog, 10);
    _activeDialog = _databaseDialog;
}

// PORT: -[MLinker loadSettingsDialog]  @ 0x001751c4
void MLinker::loadSettingsDialog()
{
    _settingsDialog = mm::create<MLinkerSettings>();
    addChild(_settingsDialog, 10);
    _activeDialog = _settingsDialog;
}

// PORT: -[MLinker loadArenaDialog]  @ 0x00175244
void MLinker::loadArenaDialog()
{
    _arenaDialog = mm::create<MLinkerArena>();
    addChild(_arenaDialog, 10);
    _activeDialog = _arenaDialog;
}

// PORT: -[MLinker loadDataDialog]  @ 0x001752c4
void MLinker::loadDataDialog()
{
    _dataDialog = mm::create<MLinkerData>();
    addChild(_dataDialog, 10);
    _activeDialog = _dataDialog;
}

// PORT: -[MLinker loadPartyDialogWithMode:andItem:]  @ 0x00175344
void MLinker::loadPartyDialogWithModeAndItem(const std::string& mode0, const std::string& item1)
{
    if (objc::count(at(GameData::sharedData()->playerData(), "PlayerMobimon")) == 0)
    {
        loadMessageWithText("Your party is empty!");
        return;
    }
    _partyDialog = mm::create<MLinkerParty>([&](MLinkerParty* o) { return o->initWithModeAndItem(mode0, item1); });
    addChild(_partyDialog, 10);
    _activeDialog = _partyDialog;
    _menuBox->setVisible(false);
    _blackBackground->setVisible(false);
    _backButton->setVisible(false);
}

// PORT: -[MLinker menuButtonPressed:]  @ 0x00175494
void MLinker::menuButtonPressed(ax::Object* pressed0)
{
    if (_savedConfirmationDialog)
        return;
    if (_activeDialog)
    {
        // An open error box on the profile screen is dismissed first and the press is swallowed.
        if (auto* profile = dynamic_cast<MLinkerProfile*>(_activeDialog))
        {
            if (profile->getErrorDialog())
            {
                profile->dismissErrorDialog();
                return;
            }
        }
        _activeDialog->removeFromParentAndCleanup(true);
        _activeDialog = nullptr;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    auto* button = static_cast<Node*>(pressed0);
    switch (button->getTag())
    {
    case 0:
        loadProfileDialog();
        break;
    case 1:
        loadPartyDialogWithModeAndItem("MLinker", "");
        break;
    case 2:
        loadSettingsDialog();
        break;
    case 3:
        if (Scene* album = Album::scene())
            Director::getInstance()->pushScene(album);
        break;
    case 4:
        loadArenaDialog();
        break;
    case 5:
        loadDataDialog();
        break;
    default:
        break;
    }
    // The Pedia button opens its own scene, so it gets no highlight.
    if (button->getTag() == 3)
        return;
    loadButtonOverlayOnButton(button);
}

// PORT: -[MLinker loadButtonOverlayOnButton:]  @ 0x00175664
void MLinker::loadButtonOverlayOnButton(ax::Node* button0)
{
    if (!_buttonOverlay)
    {
        _buttonOverlay = Sprite::create("MLinkerMenuButtonOverlay.png");
        AX_SAFE_RETAIN(_buttonOverlay);
    }
    else
    {
        _buttonOverlay->removeFromParentAndCleanup(true);
    }
    const Size size = button0 ? button0->getContentSize() : Size::ZERO;
    _buttonOverlay->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    button0->addChild(_buttonOverlay, 100);
    _buttonOverlay->setVisible(true);
    _buttonOverlay->setOpacity(0xff);
    _buttonOverlay->stopAllActions();
    _buttonOverlay->runAction(
        RepeatForever::create(Sequence::create(FadeTo::create(0.5f, 0x7f), FadeTo::create(0.5f, 0xff), nullptr)));
}

// PORT: -[MLinker backButtonPressed]  @ 0x00175854
void MLinker::backButtonPressed()
{
    if (_savedConfirmationDialog)
        return;
    Audio::shared().playEffect("UI Back.wav");
    if (_itemMode)
        return;
    if (!_activeDialog)
    {
        Audio::shared().playEffect("UI Close Menu.wav");
        Director::getInstance()->popScene();
        return;
    }
    // A sub-screen with its own internal state steps back inside itself first.
    if (auto* profile = dynamic_cast<MLinkerProfile*>(_activeDialog))
    {
        if (profile->getErrorDialog())
        {
            profile->dismissErrorDialog();
            return;
        }
        if (profile->changerIsActive())
        {
            profile->closeChanger();
            return;
        }
    }
    else if (auto* data = dynamic_cast<MLinkerData*>(_activeDialog))
    {
        if (data->onOverwriteMode())
        {
            data->exitOverwriteMode();
            return;
        }
        if (data->onLoadMode())
        {
            data->exitLoadMode();
            return;
        }
        if (data->onNewMode())
        {
            data->exitNewMode();
            return;
        }
    }
    if (getChildren().contains(_activeDialog))
        removeChild(_activeDialog, true);
    _activeDialog = nullptr;
    if (_buttonOverlay)
        _buttonOverlay->setVisible(false);
    if (!_itemMode)
        setComment("MLINKER MAIN MENU.");
}

// PORT: -[MLinker modifyMenu:withEnabledValue:]  @ 0x00175ad8
void MLinker::modifyMenuWithEnabledValue(ax::Node* menu0, bool value1)
{
    if (!menu0)
        return;
    for (auto* child : menu0->getChildren())
    {
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(value1);
    }
}

// PORT: -[MLinker setComment:]  @ 0x00175b78
void MLinker::setComment(const std::string& comment0)
{
    if (!_comment)
    {
        _comment = Label::createWithBMFont("KarnivoreBlack22.fnt", comment0);
        _comment->setAnchorPoint(Vec2::ZERO);
        _comment->setPosition(Vec2(5.0f, 3.0f));
        addChild(_comment, 1000);
    }
    _comment->setString(comment0);
}

// PORT: -[MLinker activateMenu]  @ 0x00175c30
void MLinker::activateMenu()
{
    modifyMenuWithEnabledValue(_menu, true);
}

// PORT: -[MLinker deactivateMenu]  @ 0x00175c50
void MLinker::deactivateMenu()
{
    modifyMenuWithEnabledValue(_menu, false);
}

// PORT: -[MLinker activateBackMenu]  @ 0x00175c70
void MLinker::activateBackMenu()
{
    if (_backButton)
        _backButton->setEnabled(true);
}

// PORT: -[MLinker deactivateBackMenu]  @ 0x00175c90
void MLinker::deactivateBackMenu()
{
    if (_backButton)
        _backButton->setEnabled(false);
}

// PORT: -[MLinker closePartyInfoDialog]  @ 0x00175cb0
void MLinker::closePartyInfoDialog()
{
    if (!_partyDialog)
        return;
    _partyDialog->removeFromParentAndCleanup(true);
    _partyDialog  = nullptr;
    _activeDialog = nullptr;
    _menuBox->setVisible(true);
    _blackBackground->setVisible(true);
    if (_titleBar)
        _titleBar->setVisible(true);
    _commentBar->setVisible(true);
    _title->setVisible(true);
    _backButton->setVisible(true);
    if (_buttonOverlay)
        _buttonOverlay->setVisible(false);
    setComment("MLINKER MAIN MENU.");
}

// PORT: -[MLinker loadMessageWithText:]  @ 0x00175db4
void MLinker::loadMessageWithText(const std::string& text0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    const bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        setAlphaFormat(1);
    _message = Sprite::create("General_Dialog.png");
    if (low)
        setAlphaFormat(7);
    _message->setPosition(Vec2(winSize().width * 0.5f, 160.0f));
    addChild(_message, 1000);
    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    label->setScale(0.8f);
    label->setPosition(Vec2(285.0f, 175.0f));
    _message->addChild(label, 0);
    modifyMenuWithEnabledValue(_menu, false);
    if (_backButton)
        _backButton->setEnabled(false);
}

// PORT: -[MLinker closeMessageDialog]  @ 0x00175ff0
void MLinker::closeMessageDialog()
{
    Audio::shared().playEffect("UI Back.wav");
    if (_message)
    {
        _message->removeFromParentAndCleanup(true);
        _message = nullptr;
    }
    modifyMenuWithEnabledValue(_menu, true);
    if (_backButton)
        _backButton->setEnabled(true);
    if (_buttonOverlay)
    {
        _buttonOverlay->removeFromParentAndCleanup(true);
        AX_SAFE_RELEASE_NULL(_buttonOverlay);
    }
}

// PORT: -[MLinker getBackButton]  @ 0x001760c0
ax::MenuItemImage* MLinker::getBackButton()
{
    return _backButton;
}

// PORT: -[MLinker getMenu]  @ 0x001760d0
ax::Menu* MLinker::getMenu()
{
    return _menu;
}

// PORT: -[MLinker showSavedConfirmationDialog]  @ 0x001760e0
void MLinker::showSavedConfirmationDialog()
{
    if (_savedConfirmationDialog)
    {
        _savedConfirmationDialog->removeFromParentAndCleanup(true);
        _savedConfirmationDialog = nullptr;
    }
    const bool low = GameData::sharedData()->lowQualityMode();
    if (low)
        setAlphaFormat(1);
    _savedConfirmationDialog = Sprite::create("SaveSuccessful.png");
    if (low)
        setAlphaFormat(7);
    _savedConfirmationDialog->setAnchorPoint(Vec2(1.0f, 0.5f));
    const Size ws = winSize();
    _savedConfirmationDialog->setPosition(
        Vec2(ws.width - (_usingIPad ? 48.0f : 24.0f), ws.height * 0.5f + (_usingIPad ? 18.0f : 9.0f)));
    addChild(_savedConfirmationDialog, 100000);
    schedule([this](float) { closeSaveConfirmationDialog(); }, 1.5f, "closeSaveConfirmationDialog");
}

// PORT: -[MLinker closeSaveConfirmationDialog]  @ 0x00176314
void MLinker::closeSaveConfirmationDialog()
{
    if (_savedConfirmationDialog)
    {
        _savedConfirmationDialog->removeFromParentAndCleanup(true);
        _savedConfirmationDialog = nullptr;
    }
    unschedule("closeSaveConfirmationDialog");
}

// PORT: -[MLinker getBars]  @ 0x00176364
ShoppingBars* MLinker::getBars()
{
    return _bars;
}

// PORT: -[MLinker ccTouchesEnded:withEvent:]  @ 0x00176374
void MLinker::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    // Any touch dismisses the message box.
    if (!_message)
        return;
    closeMessageDialog();
}

// PORT: +[MLinker scene]  @ 0x00173df0
ax::Scene* MLinker::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<MLinker>());
    return scene;
}

}  // namespace mm
