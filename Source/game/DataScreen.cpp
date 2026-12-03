#include "game/DataScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace
{
using mm::GameData;

// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum used here (1 = RGBA8888, 7 = RGB5A1).
void setPixelFormat(int n)
{
    Texture2D::setDefaultAlphaPixelFormat(n == 1 ? backend::PixelFormat::RGBA8 : backend::PixelFormat::RGB5A1);
}

bool ipad()
{
    return GameData::sharedData()->ipad();
}

float retinaScale()
{
    return GameData::sharedData()->ipadRetina() ? 2.0f : 1.0f;  // DAT_0019942c / DAT_00199430 (same values everywhere)
}

// Label helper: BMFont label at the left/bottom with the 0.6 scale used for the slot info.
Label* infoLabel(const std::string& text, float x, float y)
{
    auto* label = Label::createWithBMFont("Karnivore24.fnt", text);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(x, y));
    label->setScale(0.6f);
    return label;
}
}  // namespace

namespace mm
{
// PORT: -[DataScreen init]  @ 0x0019905c
bool DataScreen::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"datascreen"]: no equivalent.
    loadBG();
    loadButtons();
    schedule([this](float) { shouldCallSupport(); }, 4.0f, "shouldCallSupport");
    _callSupport = false;
    return true;
}

// PORT: -[DataScreen shouldCallSupport]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DataScreen::shouldCallSupport()
{
  this->unschedule("shouldCallSupport");
  _callSupport = 1;
  return;
}

// PORT: -[DataScreen onEnter]
// PORT-AUTO: tools/codegen/transpile.py (review)
void DataScreen::onEnter()
{
  ax::Layer::onEnter();
  auto IVar1 = GameData::sharedData();
  (IVar1)->setGameState(1);
  return;
}

// PORT: -[DataScreen loadBG]  @ 0x001991b0
void DataScreen::loadBG()
{
    // PORT: [AWScreenshot takeAsTexture] is not available yet, so tempScreenshot is usually nullptr and the
    // background is an empty sprite (the black overlay still covers the screen).
    auto* gd  = GameData::sharedData();
    auto* tex = gd->tempScreenshot();
    auto* bg  = tex ? Sprite::createWithTexture(tex) : Sprite::create();
    bg->setAnchorPoint(Vec2::ZERO);
    bg->setPosition(Vec2::ZERO);
    addChild(bg, 0);

    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(1);
    auto* overlay = Sprite::create("DataScreenBlackOverlay.png");
    overlay->setAnchorPoint(Vec2::ZERO);
    overlay->setPosition(Vec2::ZERO);
    addChild(overlay, 1);
    _dialog = Sprite::create("DataScreenDialog.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_dialog, 2);
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(7);
    // Quirk kept: the scale is applied to the overlay, not the dialog.
    overlay->setScale(retinaScale());
}

// PORT: -[DataScreen loadButtons]  @ 0x00199434
void DataScreen::loadButtons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setPixelFormat(1);
    _menu = Menu::create();
    if (!gd->savedGameExists())
    {
        auto* none = Sprite::create("General_NoDataFound.png");
        float half = _dialog ? _dialog->getContentSize().width * 0.5f : 0.0f;
        none->setPosition(Vec2(half, ipad() ? 340.0f : 170.0f));
        _dialog->addChild(none, 0);
    }
    else
    {
        ValueMap saved           = gd->getSavedData();
        const ValueMap& player   = asMap(at(saved, "PLAYERDATA"));
        const std::string name   = at(player, "Name").asString();
        Node* nameLabel;
        if (!gd->isNormalText(name))
        {
            // PORT: original uses CCLabelTTF "HiraKakuProN-W3" 11pt (system font); only the game's KKK.ttf is available.
            auto* l = Label::createWithTTF(nsformat("%@", name), "KKK.ttf", 11.0f);
            l->setAnchorPoint(Vec2::ZERO);
            l->setPosition(ipad() ? Vec2(190.0f, 394.0f) : Vec2(90.0f, 197.0f));
            nameLabel = l;
        }
        else
        {
            nameLabel = infoLabel(nsformat("%@", name), ipad() ? 190.0f : 90.0f, ipad() ? 385.0f : 197.0f);
        }
        _dialog->addChild(nameLabel, 0);

        // Map title
        const std::string mapName = nsformat("%@", at(saved, "MAPNAME").asString());
        const Value& title        = at(asMap(at(gd->mapPropertyData(), mapName)), "Title");
        std::string titleText     = title.getType() == Value::Type::NONE ? std::string("<NAMEMISSING>") : title.asString();
        _dialog->addChild(infoLabel(titleText, ipad() ? 190.0f : 90.0f, ipad() ? 220.0f : 114.0f), 0);

        _dialog->addChild(infoLabel(nsformat("%d", at(player, "Gold").asInt()), ipad() ? 190.0f : 90.0f,
                                    ipad() ? 322.0f : 162.0f),
                          0);
        _dialog->addChild(infoLabel(nsformat("%d", at(player, "SpecialGold").asInt()), ipad() ? 190.0f : 90.0f,
                                    ipad() ? 288.0f : 147.0f),
                          0);

        if (player.find("SupportCode") != player.end())
        {
            // PORT: original uses CCLabelTTF "Arial"; only the game's KKK.ttf is available.
            auto* support = Label::createWithTTF(nsformat("Support: %@", at(player, "SupportCode").asString()), "KKK.ttf",
                                                 ipad() ? 22.0f : 11.0f);
            support->setAnchorPoint(Vec2(1.0f, 0.0f));
            support->setPosition(Vec2(winSize().width - (ipad() ? 12.0f : 6.0f), ipad() ? 4.0f : 2.0f));
            addChild(support, 10);
        }

        // Captured / total. PORT: the format was ambiguous in the lifted code ("%d,%d" | "%d / %d" | "%d:%d");
        // "%d / %d" with (captured, total) chosen.
        int total    = static_cast<int>(gd->mobimon().size());
        int captured = static_cast<int>(asList(at(player, "CapturedMicromon")).size());
        _dialog->addChild(infoLabel(nsformat("%d / %d", captured, total), ipad() ? 190.0f : 90.0f,
                                    ipad() ? 255.0f : 130.0f),
                          0);

        auto* avatar = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
            const ValueMap& avatars = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
            const std::string file =
                at(asMap(at(avatars, at(player, "CurrentAvatar").asString())), "File").asString();
            return o->initWithFileAndHorizontalMirrorAndDirection(file, true, "Down");
        });
        if (avatar)
        {
            avatar->setPosition(ipad() ? Vec2(458.0f, 335.0f) : Vec2(238.0f, 170.0f));
            avatar->setScale(1.0f);
            _dialog->addChild(avatar, 0);
        }
    }

    auto* start = MenuItemImage::create("DataScreenStart1.png", "DataScreenStart2.png", [this](ax::Object*) { loadGame(); });
    _menu->addChild(start, 0);
    if (!gd->savedGameExists())
    {
        start->setEnabled(false);
        start->setOpacity(50);
    }
    auto* newItem = MenuItemImage::create("DataScreenNew1.png", "DataScreenNew2.png", [this](ax::Object*) { newGame(); });
    _menu->addChild(newItem, 0);
    _menu->alignItemsVerticallyWithPadding(5.0f);
    float half = _dialog ? _dialog->getContentSize().width * 0.5f : 0.0f;
    _menu->setPosition(Vec2(half, ipad() ? 110.0f : 50.0f));
    _dialog->addChild(_menu, 3);
    _dialog->setScale(retinaScale());
    if (GameData::sharedData()->lowQualityMode())
        setPixelFormat(7);
}

// PORT: -[DataScreen newGameWarning]  @ 0x0019a224
void DataScreen::newGameWarning()
{
    if (_newGameMenu)
        _newGameMenu->removeFromParentAndCleanup(true);
    if (_newGameDialog)
        _newGameDialog->removeFromParentAndCleanup(true);
    Audio::shared().playEffect("UI Error.wav");
    _menu->setVisible(false);
    _newGameDialog = Sprite::create("DataScreenWarning.png");
    float half     = _dialog ? _dialog->getContentSize().width * 0.5f : 0.0f;
    _newGameDialog->setPosition(Vec2(half, ipad() ? 155.0f : 75.0f));
    _dialog->addChild(_newGameDialog, 0);
    _newGameMenu = Menu::create();
    _newGameMenu->setPosition(Vec2::ZERO);
    _dialog->addChild(_newGameMenu, 0);
    auto* yes = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png", [this](ax::Object*) { yesNew(); });
    auto* no  = MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png", [this](ax::Object*) { noNew(); });
    if (ipad())
    {
        yes->setPosition(Vec2(463.0f, 70.0f));
        no->setPosition(Vec2(115.0f, 70.0f));
    }
    else
    {
        yes->setPosition(Vec2(215.0f, 35.0f));
        no->setPosition(Vec2(75.0f, 35.0f));
    }
    _newGameMenu->addChild(yes, 0);
    _newGameMenu->addChild(no, 0);
}

// PORT: -[DataScreen newGame]  @ 0x0019a53c
void DataScreen::newGame()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _menu->setVisible(false);
    auto* gd = GameData::sharedData();
    if (!gd->savedGameExists())
    {
        yesNew();
        return;
    }
    // (the original's "MLinkerNewDialog.png" branch is dead here: a saved game exists)
    _newGameDialog = Sprite::create("DataScreenPreWarning.png");
    float half     = _dialog ? _dialog->getContentSize().width * 0.5f : 0.0f;
    _newGameDialog->setPosition(Vec2(half, ipad() ? 155.0f : 75.0f));
    _dialog->addChild(_newGameDialog, 0);
    _newGameMenu = Menu::create();
    _newGameMenu->setPosition(Vec2::ZERO);
    _dialog->addChild(_newGameMenu, 0);
    // The "Yes" button leads to the overwrite warning when a save exists.
    auto* yes = MenuItemImage::create("MLinkerOverwriteYes1.png", "MLinkerOverwriteYes2.png", [this](ax::Object*) { newGameWarning(); });
    auto* no  = MenuItemImage::create("MLinkerOverwriteNo1.png", "MLinkerOverwriteNo2.png", [this](ax::Object*) { noNew(); });
    if (ipad())
    {
        yes->setPosition(Vec2(463.0f, 70.0f));
        no->setPosition(Vec2(115.0f, 70.0f));
    }
    else
    {
        yes->setPosition(Vec2(215.0f, 35.0f));
        no->setPosition(Vec2(75.0f, 35.0f));
    }
    _newGameMenu->addChild(yes, 0);
    _newGameMenu->addChild(no, 0);
}

// PORT: -[DataScreen yesNew]  @ 0x0019a8c0
void DataScreen::yesNew()
{
    Audio::shared().playEffect("LoadSaveSound.wav");
    GameData::sharedData()->deleteGame();
    GameData::sharedData()->resetAllData();
    Director::getInstance()->replaceScene(StoryTeller::scene());
    if (_newGameMenu)
        _newGameMenu->setVisible(false);
    GameData::sharedData()->downloadPromoData();
}

// PORT: -[DataScreen noNew]  @ 0x0019a9d8
void DataScreen::noNew()
{
    Audio::shared().playEffect("NoDialog.wav");
    if (_newGameDialog)
        _newGameDialog->removeFromParentAndCleanup(true);
    if (_newGameMenu)
        _newGameMenu->removeFromParentAndCleanup(true);
    _newGameDialog = nullptr;
    _newGameMenu   = nullptr;
    _menu->setVisible(true);
}

// PORT: -[DataScreen loadGame]  @ 0x0019aa84
void DataScreen::loadGame()
{
    Audio::shared().playEffect("LoadSaveSound.wav");
    Director::getInstance()->replaceScene(LoadingScreen::scene());
    _menu->setVisible(false);
    GameData::sharedData()->downloadPromoData();
    if (!GameData::sharedData()->waited6SecondsInTitleScreen())
        return;
    GameData::sharedData()->setWaited6SecondsInTitleScreen(false);
    GameData::sharedData()->checkForSupport();
}

// PORT: +[DataScreen scene]  @ 0x0019900c
ax::Scene* DataScreen::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<DataScreen>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
