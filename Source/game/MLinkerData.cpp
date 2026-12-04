#include "game/MLinkerData.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// True while the parent menu's "saved" banner is on screen; the buttons ignore presses until it goes away.
bool savedBannerShowing(Node* self)
{
    auto* linker = dynamic_cast<MLinker*>(self->getParent());
    return linker && linker->savedConfirmationDialog();
}

void showSavedBanner(Node* self)
{
    if (auto* linker = dynamic_cast<MLinker*>(self->getParent()))
        linker->showSavedConfirmationDialog();
}
}  // namespace

// PORT: -[MLinkerData init]  @ 0x00192264
bool MLinkerData::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadMenu();
    return true;
}

// PORT: -[MLinkerData onEnter]  @ 0x00192310
void MLinkerData::onEnter()
{
    ax::Layer::onEnter();
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
        linker->setComment("Save/Load menu.");
}

// PORT: -[MLinkerData loadBackground]  @ 0x0019236c
void MLinkerData::loadBackground()
{
    const Size ws = winSize();
    _background   = Sprite::create("General_MLinkerDialog.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(Vec2(ws.width, ws.height * 0.5f - (_usingIPad ? 6.0f : 3.0f)));
    addChild(_background, 0);

    auto* title = Sprite::create("MLinkerDataTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(
        Vec2(_usingIPad ? 30.0f : 15.0f, _background->getContentSize().height - (_usingIPad ? 26.0f : 13.0f)));
    _background->addChild(title, 0);
}

// PORT: -[MLinkerData loadMenu]  @ 0x00192558
void MLinkerData::loadMenu()
{
    // The full menu is always built; without a save only the Load button is greyed out (loadNoDataMenu is unused).
    GameData::sharedData()->savedGameExists();
    loadExistingDataMenu();
}

// PORT: -[MLinkerData loadNoDataMenu]  @ 0x001925a0
void MLinkerData::loadNoDataMenu()
{
    auto* item      = MenuItemImage::create("MLinkerDataEmpty1.png", "MLinkerDataEmpty2.png",
                                            [this](ax::Object*) { noDataButtonPressed(); });
    const Size size = _background->getContentSize();
    item->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    auto* menu = Menu::create(item, nullptr);
    menu->setPosition(Vec2::ZERO);
    _background->addChild(menu, 0);
    menu->setTag(10);
}

// PORT: -[MLinkerData loadExistingDataMenu]  @ 0x001926e0
void MLinkerData::loadExistingDataMenu()
{
    auto* gd       = GameData::sharedData();
    const float k  = _usingIPad ? 2.0f : 1.0f;
    const bool low = gd->lowQualityMode();
    if (low && !gd->ultraLowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    auto* box = Sprite::create("MLinkerDataExistingBox.png");
    if (low)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
    const Size bg = _background->getContentSize();
    box->setPosition(Vec2(bg.width * 0.5f, 145.0f * k));
    _background->addChild(box);

    // A small helper for the white info lines inside the box.
    auto addInfo = [&](const std::string& text, float x, float y) {
        auto* label = Label::createWithBMFont("KarnivoreRegular9White.fnt", text);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(x * k, y * k));
        label->setScale(1.0f);
        box->addChild(label, 0);
    };

    const bool saveExists = gd->savedGameExists();
    if (saveExists)
    {
        ValueMap saved         = gd->getSavedData();
        const ValueMap& player = asMap(at(saved, "PLAYERDATA"));
        const std::string name = at(player, "Name").asString();
        if (!gd->isNormalText(name))
        {
            // PORT: original uses CCLabelTTF "HiraKakuProN-W3" 11pt (system font); only the game's KKK.ttf is
            // available.
            auto* label = Label::createWithTTF(name, "KKK.ttf", 11.0f);
            label->setAnchorPoint(Vec2::ZERO);
            label->setPosition(Vec2(77.0f * k, 118.0f * k));
            label->setScale(1.0f);
            box->addChild(label, 0);
        }
        else
        {
            addInfo(nsformat("%@", name), 77.0f, 116.0f);
        }

        const std::string mapName = nsformat("%@", at(saved, "MAPNAME").asString());
        const Value& title        = at(asMap(at(gd->mapPropertyData(), mapName)), "Title");
        addInfo(title.getType() == Value::Type::NONE ? std::string("<NAME MISSING>") : title.asString(), 77.0f, 31.0f);

        addInfo(nsformat("%d", objc::intValue(at(player, "Gold"))), 77.0f, 75.0f);
        addInfo(nsformat("%d", objc::intValue(at(player, "SpecialGold"))), 77.0f, 53.0f);
        addInfo(nsformat("%d / 127", objc::count(at(player, "CapturedMicromon"))), 150.0f, 10.0f);

        const ValueMap& avatars = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
        const std::string avatarFile =
            at(asMap(at(avatars, at(player, "CurrentAvatar").asString())), "File").asString();
        auto* avatar = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
            return o->initWithFileAndHorizontalMirrorAndDirection(avatarFile, true, "Down");
        });
        avatar->setPosition(Vec2(215.0f * k, 85.0f * k));
        avatar->setScale(1.0f);
        box->addChild(avatar, 0);

        const std::string pet = at(player, "CurrentPet").asString();
        if (!pet.empty())
        {
            const ValueMap& pets      = asMap(at(gd->avatarsAndPetsInfo(), "Pets"));
            const std::string petFile = at(asMap(at(pets, pet)), "File").asString();
            auto* petSprite           = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
                return o->initWithFileAndHorizontalMirrorAndDirection(petFile, true, "Down");
            });
            petSprite->setPosition(Vec2(228.0f * k, 25.0f * k));
            petSprite->setScale(0.55f);
            box->addChild(petSprite, 0);
        }
    }
    else
    {
        _noDataFound = Sprite::create("General_NoDataFound.png");
        _noDataFound->setPosition(Vec2(bg.width * 0.5f, bg.height * 0.5f + (_usingIPad ? 20.0f : 10.0f)));
        _background->addChild(_noDataFound, 0);
    }

    auto* save = MenuItemImage::create("MLinkerDataSave1.png", "MLinkerDataSave2.png",
                                       [this](ax::Object*) { saveButtonPressed(); });
    save->setPosition(Vec2(53.0f * k, 50.0f * k));
    auto* load = MenuItemImage::create("MLinkerDataLoad1.png", "MLinkerDataLoad2.png",
                                       [this](ax::Object*) { loadButtonPressed(); });
    load->setPosition(Vec2(130.0f * k, 50.0f * k));
    if (!gd->savedGameExists())
    {
        load->setEnabled(false);
        load->setOpacity(100);
    }
    auto* fresh = MenuItemImage::create("MLinkerDataNew1.png", "MLinkerDataNew2.png",
                                        [this](ax::Object*) { newButtonPressed(); });
    fresh->setPosition(Vec2(215.0f * k, 50.0f * k));
    auto* menu = Menu::create(save, load, fresh, nullptr);
    menu->setPosition(Vec2::ZERO);
    _background->addChild(menu, 0);
    box->setTag(0x14);
    menu->setTag(0x1e);
}

// PORT: -[MLinkerData noDataButtonPressed]  @ 0x0019344c
void MLinkerData::noDataButtonPressed()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    if (auto* menu = _background->getChildByTag(10))
        menu->removeFromParentAndCleanup(true);
    GameData::sharedData()->saveGame();
    loadExistingDataMenu();
    showSavedBanner(this);
}

// PORT: -[MLinkerData loadButtonPressed]  @ 0x00193540
void MLinkerData::loadButtonPressed()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("UI Cursor.wav");
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(false);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(false);

    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* dialog  = Sprite::create("MLinkerLoadDialog.png");
    const Size bg = _background->getContentSize();
    dialog->setPosition(Vec2(bg.width * 0.5f + -2.0f, 180.0f * k));
    _background->addChild(dialog, 0);

    auto* yes = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png",
                                      [this](ax::Object*) { yesLoad(); });
    auto* no =
        MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png", [this](ax::Object*) { noLoad(); });
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2(bg.width * 0.5f, bg.height * 0.5f - 40.0f * k));
    _background->addChild(menu, 0);
    menu->alignItemsVerticallyWithPadding(20.0f * k);
    dialog->setTag(0x28);
    menu->setTag(0x32);
    _loadMode = true;
}

// PORT: -[MLinkerData saveButtonPressed]  @ 0x0019384c
void MLinkerData::saveButtonPressed()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("UI Cursor.wav");
    if (_noDataFound)
        _noDataFound->setVisible(false);
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(false);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(false);

    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* dialog  = Sprite::create("MLinkerOverwriteDialog.png");
    const Size bg = _background->getContentSize();
    dialog->setPosition(Vec2(bg.width * 0.5f + -2.0f, 180.0f * k));
    _background->addChild(dialog, 0);

    auto* yes  = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png",
                                       [this](ax::Object*) { yesOverwrite(); });
    auto* no   = MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png",
                                       [this](ax::Object*) { noOverwrite(); });
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2(bg.width * 0.5f, bg.height * 0.5f - 40.0f * k));
    _background->addChild(menu, 0);
    menu->alignItemsVerticallyWithPadding(20.0f * k);
    dialog->setTag(0x28);
    menu->setTag(0x32);
    _overwriteMode = true;
}

// PORT: -[MLinkerData newButtonPressed]  @ 0x00193b7c
void MLinkerData::newButtonPressed()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("UI Cursor.wav");
    if (_noDataFound)
        _noDataFound->setVisible(false);
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(false);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(false);

    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* dialog  = Sprite::create("MLinkerNewDialog.png");
    const Size bg = _background->getContentSize();
    dialog->setPosition(Vec2(bg.width * 0.5f + -2.0f, 180.0f * k));
    _background->addChild(dialog, 0);

    auto* yes = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png",
                                      [this](ax::Object*) { yesNew(); });
    auto* no =
        MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png", [this](ax::Object*) { noNew(); });
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2(bg.width * 0.5f, bg.height * 0.5f - 40.0f * k));
    _background->addChild(menu, 0);
    menu->alignItemsHorizontallyWithPadding(20.0f);
    dialog->setTag(0x28);
    menu->setTag(0x32);
    _newMode = true;
}

// PORT: -[MLinkerData yesOverwrite]  @ 0x00193e9c
void MLinkerData::yesOverwrite()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("LoadSaveSound.wav");
    GameData::sharedData()->saveGame();
    exitOverwriteMode();
    _background->removeChildByTag(0x14, true);
    _background->removeChildByTag(0x1e, true);
    if (_noDataFound)
    {
        _noDataFound->removeFromParentAndCleanup(true);
        _noDataFound = nullptr;
    }
    loadExistingDataMenu();
    showSavedBanner(this);
}

// PORT: -[MLinkerData noOverwrite]  @ 0x00193fd4
void MLinkerData::noOverwrite()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("NoDialog.wav");
    exitOverwriteMode();
}

// PORT: -[MLinkerData onOverwriteMode]  @ 0x00194050
bool MLinkerData::onOverwriteMode()
{
    return _overwriteMode;
}

// PORT: -[MLinkerData exitOverwriteMode]  @ 0x00194060
void MLinkerData::exitOverwriteMode()
{
    if (savedBannerShowing(this))
        return;
    _overwriteMode = false;
    _background->removeChildByTag(0x28, true);
    _background->removeChildByTag(0x32, true);
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(true);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(true);
    if (_noDataFound)
        _noDataFound->setVisible(true);
}

// PORT: -[MLinkerData yesLoad]  @ 0x00194138
void MLinkerData::yesLoad()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("LoadSaveSound.wav");
    GameData::sharedData()->setWillLoadSavedData(true);
    Director::getInstance()->popScene();
}

// PORT: -[MLinkerData noLoad]  @ 0x001941f8
void MLinkerData::noLoad()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("NoDialog.wav");
    exitLoadMode();
}

// PORT: -[MLinkerData onLoadMode]  @ 0x00194274
bool MLinkerData::onLoadMode()
{
    return _loadMode;
}

// PORT: -[MLinkerData exitLoadMode]  @ 0x00194284
void MLinkerData::exitLoadMode()
{
    if (savedBannerShowing(this))
        return;
    _loadMode = false;
    _background->removeChildByTag(0x28, true);
    _background->removeChildByTag(0x32, true);
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(true);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(true);
}

// PORT: -[MLinkerData yesNew]  @ 0x00194340
void MLinkerData::yesNew()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    GameData::sharedData()->setWillGoToTitleScreen(true);
    Director::getInstance()->popScene();
}

// PORT: -[MLinkerData noNew]  @ 0x00194400
void MLinkerData::noNew()
{
    if (savedBannerShowing(this))
        return;
    Audio::shared().playEffect("NoDialog.wav");
    exitNewMode();
}

// PORT: -[MLinkerData onNewMode]  @ 0x0019447c
bool MLinkerData::onNewMode()
{
    return _newMode;
}

// PORT: -[MLinkerData exitNewMode]  @ 0x0019448c
void MLinkerData::exitNewMode()
{
    if (savedBannerShowing(this))
        return;
    _newMode = false;
    _background->removeChildByTag(0x28, true);
    _background->removeChildByTag(0x32, true);
    if (auto* box = _background->getChildByTag(0x14))
        box->setVisible(true);
    if (auto* menu = _background->getChildByTag(0x1e))
        menu->setVisible(true);
    if (_noDataFound)
        _noDataFound->setVisible(true);
}

}  // namespace mm
