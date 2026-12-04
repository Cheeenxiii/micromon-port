#include "game/MLinkerProfile.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int n)
{
    if (n == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (n == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

void setItemsEnabled(Menu* menu, bool enabled)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(enabled);
}
}  // namespace

// PORT: -[MLinkerProfile init]  @ 0x00176478
bool MLinkerProfile::init()
{
    if (!Layer::init())
        return false;
    _errorDialog = nullptr;
    // [self setIsTouchEnabled:YES]: a tap closes the error dialog.
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    _usingIPad = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[MLinkerProfile onEnter]  @ 0x00176524
void MLinkerProfile::onEnter()
{
    Layer::onEnter();
    loadBackground();
    loadCharacters();
    loadBadges();
    loadInfo();
    loadChangerMenu();
    if (auto* linker = mlinker())
        linker->setComment("Player profile.");
}

// PORT: -[MLinkerProfile loadBackground]  @ 0x001765d8
void MLinkerProfile::loadBackground()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _background   = Sprite::create("General_MLinkerDialog.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(Vec2(winSize().width, winSize().height * 0.5f - 3.0f * m));
    addChild(_background, 0);

    auto* elements = Sprite::create("MLinkerProfileElements.png");
    elements->setAnchorPoint(Vec2::ZERO);
    elements->setPosition(Vec2(20.0f * m, 12.0f * m));
    _background->addChild(elements, 0);
}

// PORT: -[MLinkerProfile loadCharacters]  @ 0x0017678c
void MLinkerProfile::loadCharacters()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    auto* gd      = GameData::sharedData();
    if (_playerCharacter)
    {
        _playerCharacter->removeFromParentAndCleanup(true);
        _playerCharacter = nullptr;
    }
    if (_petCharacter)
    {
        _petCharacter->removeFromParentAndCleanup(true);
        _petCharacter = nullptr;
    }

    const ValueMap& player = gd->playerData();
    const ValueMap& info   = gd->avatarsAndPetsInfo();
    const std::string avatarFile =
        objc::str(at(asMap(at(asMap(at(info, "Avatars")), objc::str(at(player, "CurrentAvatar")))), "File"));
    _playerCharacter = mm::create<SpriteCharacter>(
        [&](SpriteCharacter* o) { return o->initWithFileAndHorizontalMirrorAndDirection(avatarFile, true, "Down"); });
    _playerCharacter->setPosition(Vec2(52.0f * m, 185.0f * m));
    _playerCharacter->setScale(0.7f);
    _background->addChild(_playerCharacter, 0);

    const std::string pet = objc::str(at(player, "CurrentPet"));
    if (pet.empty())
        return;
    const std::string petFile = objc::str(at(asMap(at(asMap(at(info, "Pets")), pet)), "File"));
    _petCharacter             = mm::create<SpriteCharacter>(
        [&](SpriteCharacter* o) { return o->initWithFileAndHorizontalMirrorAndDirection(petFile, true, "Down"); });
    _petCharacter->setPosition(Vec2(178.0f * m, 185.0f * m));
    _petCharacter->setScale(0.7f);
    _background->addChild(_petCharacter, 0);
}

// PORT: -[MLinkerProfile loadBadges]  @ 0x00176aac
void MLinkerProfile::loadBadges()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _badgesMenu   = Menu::create();
    _badgesMenu->setPosition(Vec2::ZERO);
    _background->addChild(_badgesMenu, 0);

    // One certificate per badge, in a row; each badge is its own image.
    const ValueVector& badges = asList(at(GameData::sharedData()->playerData(), "Badges"));
    int i                     = 0;
    for (const auto& badge : badges)
    {
        const std::string file = objc::str(badge);
        auto* item = MenuItemImage::create(file, file, [this](ax::Object* sender) { badgePressed(sender); });
        item->setScale(0.7f);
        item->setPosition(Vec2(50.0f * m + i * (item->getContentSize().width + 12.0f * m), 116.0f * m));
        _badgesMenu->addChild(item, 0);
        item->setTag(i);
        ++i;
    }

    if (!badges.empty())
    {
        _badgeOverlay = Sprite::create("MLinkerProfileBadgeOverlay.png");
        _background->addChild(_badgeOverlay, 100);
        if (auto* first = _badgesMenu->getChildByTag(0))
            _badgeOverlay->setPosition(first->getPosition());
        else
            _badgeOverlay->setPosition(Vec2::ZERO);
        if (auto* linker = mlinker())
            linker->setComment(nsformat("Selected certificate number %d", 1));
    }
}

// PORT: -[MLinkerProfile loadInfo]  @ 0x00176e80
void MLinkerProfile::loadInfo()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    auto* gd      = GameData::sharedData();
    // The mobimon table holds three entries that are not monsters.
    const int total    = static_cast<int>(gd->mobimon().size()) - 3;
    const int captured = static_cast<int>(asList(at(gd->playerData(), "CapturedMicromon")).size());
    double percent     = static_cast<float>((100.0 / total) * captured);
    if (total <= captured)
        percent = 100.0;
    auto* collection = labelWithTextAtAndSizeAndColorAndAnchor(
        nsformat("Monster collection (%d/%d): %.2f%%", captured, total, percent), Vec2(32.0f * m, 50.0f * m), 14.0f,
        Color3B::WHITE, Vec2::ZERO);
    _background->addChild(collection);

    const std::string favorite = objc::str(at(gd->playerData(), "FavoriteMicromon"));
    auto* favoriteLabel        = labelWithTextAtAndSizeAndColorAndAnchor(
        nsformat("Favorite micromon: %@", favorite.empty() ? std::string("None") : favorite),
        Vec2(32.0f * m, 34.0f * m), 14.0f, Color3B::WHITE, Vec2::ZERO);
    _background->addChild(favoriteLabel);
}

// PORT: -[MLinkerProfile loadChangerMenu]  @ 0x00177120
void MLinkerProfile::loadChangerMenu()
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    _changerMenu  = Menu::create();
    _changerMenu->setPosition(Vec2::ZERO);
    _background->addChild(_changerMenu, 1000);
    // Tag 0 changes the avatar, tag 1 the pet.
    for (int i = 0; i < 2; ++i)
    {
        auto* button = MenuItemImage::create("MLinkerProfileChangeCharacter1.png", "MLinkerProfileChangeCharacter2.png",
                                             [this](ax::Object* sender) { changeMenuButtonPressed(sender); });
        button->setPosition(Vec2((0x66 + 0x80 * i) * m, 0xbe * m));
        button->setTag(i);
        _changerMenu->addChild(button, 0);
    }
}

// PORT: -[MLinkerProfile badgePressed:]  @ 0x00177278
void MLinkerProfile::badgePressed(ax::Object* pressed0)
{
    Audio::shared().playEffect("UI Cursor.wav");
    auto* badge = static_cast<Node*>(pressed0);
    _badgeOverlay->setPosition(badge ? badge->getPosition() : Vec2::ZERO);
    if (auto* linker = mlinker())
        linker->setComment(nsformat("Selected certificate number %d", badge->getTag() + 1));
}

// PORT: -[MLinkerProfile changeMenuButtonPressed:]  @ 0x00177368
void MLinkerProfile::changeMenuButtonPressed(ax::Object* pressed0)
{
    const int tag    = static_cast<Node*>(pressed0)->getTag();
    auto* gd         = GameData::sharedData();
    auto openChanger = [&](int mode, const char* comment) {
        Audio::shared().playEffect("UI Open Menu.wav");
        const Vec2 at = _background ? _background->getPosition() : Vec2::ZERO;
        _changer      = mm::create<MLinkerProfileChanger>(
            [&](MLinkerProfileChanger* o) { return o->initWithModeWithBackgroundPosition(mode, at); });
        if (auto* linker = mlinker())
            linker->setComment(comment);
    };
    if (tag == 0)
    {
        openChanger(0, "Change player's avatar.");
    }
    else if (tag == 1)
    {
        if (asList(at(gd->playerData(), "Pets")).empty())
        {
            Audio::shared().playEffect("UI Error.wav");
            showErrorDialogWithText("You don't have any pets yet!");
            // Everything behind the dialog is locked until it is dismissed.
            setItemsEnabled(_changerMenu, false);
            setItemsEnabled(_badgesMenu, false);
        }
        else
        {
            openChanger(1, "Change player's pet.");
        }
    }
    if (_changer)
    {
        _changer->setPosition(Vec2::ZERO);
        addChild(_changer, 1000);
        _background->setVisible(false);
    }
}

// PORT: -[MLinkerProfile mlinker]  @ 0x001777cc
MLinker* MLinkerProfile::mlinker()
{
    return dynamic_cast<MLinker*>(getParent());
}

// PORT: -[MLinkerProfile labelWithText:at:andSize:andColor:andAnchor:]  @ 0x001777e0
ax::Label* MLinkerProfile::labelWithTextAtAndSizeAndColorAndAnchor(const std::string& text0,
                                                                   const ax::Vec2& at1,
                                                                   float size2,
                                                                   const ax::Color3B& color3,
                                                                   const ax::Vec2& anchor4)
{
    auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    label->setAnchorPoint(anchor4);
    label->setPosition(at1);
    label->setColor(color3);
    // The font is 22 points; the size is given in points of the label.
    label->setScale(size2 * 0.045454547f);
    return label;
}

// PORT: -[MLinkerProfile changerIsActive]  @ 0x00177888
bool MLinkerProfile::changerIsActive()
{
    return _changer != nullptr;
}

// PORT: -[MLinkerProfile closeChanger]  @ 0x001778a0
void MLinkerProfile::closeChanger()
{
    if (!_changer)
        return;
    Audio::shared().playEffect("UI Back.wav");
    _changer->removeFromParentAndCleanup(true);
    _changer = nullptr;
    _background->setVisible(true);
    if (auto* linker = mlinker())
        linker->setComment("Player profile.");
    loadCharacters();
}

// PORT: -[MLinkerProfile getErrorDialog]  @ 0x0017796c
ax::Sprite* MLinkerProfile::getErrorDialog()
{
    return _errorDialog;
}

// PORT: -[MLinkerProfile showErrorDialogWithText:]  @ 0x0017797c
void MLinkerProfile::showErrorDialogWithText(const std::string& text0)
{
    const float m = _usingIPad ? 2.0f : 1.0f;
    auto* gd      = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _errorDialog = Sprite::create("General_Dialog.png");
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    _errorDialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_errorDialog, 1000);

    auto* label     = Label::createWithBMFont("KarnivoreBlack22.fnt", text0);
    const Size size = _errorDialog->getContentSize();
    label->setPosition(Vec2(size.width * 0.5f - 7.0f * m, size.height * 0.5f + 12.0f * m));
    _errorDialog->addChild(label, 0);
    label->setScale(0.7f);
    if (auto* linker = mlinker())
        if (auto* bars = linker->getBars())
            bars->disable();
}

// PORT: -[MLinkerProfile dismissErrorDialog]  @ 0x00177c60
void MLinkerProfile::dismissErrorDialog()
{
    if (_errorDialog)
        _errorDialog->removeFromParentAndCleanup(true);
    _errorDialog = nullptr;
    setItemsEnabled(_changerMenu, true);
    setItemsEnabled(_badgesMenu, true);
    if (auto* linker = mlinker())
        if (auto* bars = linker->getBars())
            bars->enable();
}

// PORT: -[MLinkerProfile ccTouchesEnded:withEvent:]  @ 0x00177e34
void MLinkerProfile::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_errorDialog)
        return;
    Audio::shared().playEffect("UI Cursor.wav");
    dismissErrorDialog();
}

}  // namespace mm
