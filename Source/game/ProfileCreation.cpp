#include "game/ProfileCreation.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace
{
// Scale constants of the form (iPhone value, iPad-retina value).
float retinaScale(float phone, float retina)
{
    return mm::GameData::sharedData()->ipadRetina() ? retina : phone;
}

bool ipad()
{
    return mm::GameData::sharedData()->ipad();
}

float byDevice(float phone, float pad)
{
    return ipad() ? pad : phone;
}

mm::SpriteCharacter* makeAvatar(const char* file)
{
    return mm::create<mm::SpriteCharacter>([&](mm::SpriteCharacter* o) {
        return o->initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(file, true, "Down", "");
    });
}

// A pointing hand bobbing sideways over a gender button.
void addHandCursor(MenuItemImage* item)
{
    auto* hand = Sprite::create("HandCursor.png");
    hand->setAnchorPoint(Vec2(0.0f, 1.0f));
    hand->setPosition(Vec2(5.0f, item->getContentSize().height - byDevice(22.0f, 44.0f)));
    hand->setTag(0x309);
    item->addChild(hand, 1000);
    hand->runAction(
        RepeatForever::create(Sequence::create(MoveBy::create(0.4f, Vec2(byDevice(7.0f, 14.0f), 0.0f)),
                                               MoveBy::create(0.4f, Vec2(byDevice(-7.0f, -14.0f), 0.0f)), nullptr)));
}

void say(mm::DialogManager* dialog, const char* text)
{
    dialog->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(text, "Bottom", "", "", "");
}
}  // namespace

namespace mm
{
// PORT: -[ProfileCreation init]  @ 0x0019dc44
bool ProfileCreation::init()
{
    if (!ax::Layer::init())
        return false;
    // [CCTextureCache startDisposalPoolNamed:@"profilecreation"]: no equivalent in Axmol.
    GameData::sharedData()->setTempBGMBeingPlayed("AvatarBGM.mp3");
    Audio::shared().playBackgroundMusic("AvatarBGM.mp3", true);
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Boy.plist");
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Girl.plist");
    loadBackground();
    loadBackIcons();
    loadHeader();
    loadBot();
    loadDialog();
    makeIntro();
    return true;
}

// PORT: -[ProfileCreation loadBackground]  @ 0x0019dde4
void ProfileCreation::loadBackground()
{
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setAnchorPoint(Vec2(0.5f, 0.5f));
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    background->setScale(byDevice(1.0f, 2.0f));
    addChild(background, 0);
}

// PORT: -[ProfileCreation loadBackIcons]  @ 0x0019df3c
void ProfileCreation::loadBackIcons()
{
    // A huge tiled copy of the texture that scrolls diagonally behind the screen.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
    _scrollingTexture->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation repositionScrollingTexture]  @ 0x0019e0f4
void ProfileCreation::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[ProfileCreation loadHeader]  @ 0x0019e1d0
void ProfileCreation::loadHeader()
{
    _header = Sprite::create("ProfileCreationHeader.png");
    _header->setAnchorPoint(Vec2(0.0f, 1.0f));
    _header->setPosition(Vec2(0.0f, winSize().height));
    addChild(_header, 20);
    // Three dots that fill in one by one next to the header title.
    _dots.clear();
    for (int i = 0; i < 3; ++i)
    {
        auto* dot = Sprite::create("ProfileCreationDot.png");
        dot->setPosition(ipad() ? Vec2(static_cast<float>(i * 8 + 0x18a), 20.0f)
                                : Vec2(static_cast<float>(i * 4 + 0xc5), 10.0f));
        _header->addChild(dot, 0);
        _dots.pushBack(dot);
        dot->setVisible(false);
    }
    auto* bottom = Sprite::create("ProfileCreationBottom.png");
    bottom->setAnchorPoint(Vec2::ZERO);
    bottom->setPosition(Vec2::ZERO);
    addChild(bottom, 20);
    schedule([this](float) { updateDots(); }, 0.8f, "updateDots");
    _header->setScale(retinaScale(1.0f, 2.0f));
    bottom->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation updateDots]  @ 0x0019e4d0
void ProfileCreation::updateDots()
{
    // Shows the next hidden dot; once all are shown, the next tick hides them again.
    int index = 0;
    for (auto* dot : _dots)
    {
        if (!dot->isVisible())
        {
            dot->setVisible(true);
            return;
        }
        if (index > 1)
        {
            for (auto* other : _dots)
                other->setVisible(false);
        }
        ++index;
    }
}

// PORT: -[ProfileCreation updateDots2]  @ 0x0019e64c
void ProfileCreation::updateDots2()
{
    int index = 0;
    for (auto* dot : _dots2)
    {
        if (!dot->isVisible())
        {
            dot->setVisible(true);
            return;
        }
        if (index > 12)
        {
            for (auto* other : _dots2)
                other->setVisible(false);
        }
        ++index;
    }
}

// PORT: -[ProfileCreation loadBot]  @ 0x0019e7c8
void ProfileCreation::loadBot()
{
    _bot = makeAvatar("B002");
    _bot->setPosition(Vec2(winSize().width * 0.5f + byDevice(-155.0f, -310.0f), byDevice(95.0f, 190.0f)));
    addChild(_bot, 20);
    _originalBotX = winSize().width * 0.5f - 12.0f;
    _bot->setScale(retinaScale(0.65f, 1.3f));
}

// PORT: -[ProfileCreation loadDialog]  @ 0x0019ea08
void ProfileCreation::loadDialog()
{
    _dialog = mm::create<DialogManager>();
    _dialog->setPosition(Vec2(0.0f, byDevice(30.0f, 60.0f)));
    addChild(_dialog, 10);
}

// PORT: -[ProfileCreation makeIntro]  @ 0x0019eaa8
void ProfileCreation::makeIntro()
{
    _introMode    = true;
    _introStep    = 0;
    _introMessage = Sprite::create("ProfileCreationIntroMessage.png");
    _introMessage->setPosition(Vec2(winSize().width * 0.5f, byDevice(245.0f, 610.0f)));
    addChild(_introMessage, 10);
    auto* start = MenuItemImage::create("ProfileCreationStart1.png", "ProfileCreationStart2.png",
                                        [this](ax::Object*) { afterIntro(); });
    start->setPosition(Vec2(winSize().width * 0.5f, byDevice(195.0f, 430.0f)));
    _introMenu = Menu::create(start, nullptr);
    _introMenu->setPosition(Vec2::ZERO);
    addChild(_introMenu, 10);
    say(_dialog, "Howdy stranger! My name is B002 *beep*. I'm here to help you get digitized.");
    // The start button stays dimmed until B002 has finished talking (see dismissDialog).
    start->setEnabled(false);
    start->setOpacity(100);
    _introMessage->setScale(retinaScale(1.0f, 2.0f));
    _introMessage->setScale(retinaScale(1.0f, 2.0f));
    _dots2.clear();
    for (int i = 0; i < 14; ++i)
    {
        auto* dot = Sprite::create("ProfileCreationDot.png");
        dot->setPosition(
            Vec2(static_cast<float>(i * 4 * (ipad() ? 2 : 1) + (ipad() ? 0x154 : 0xaa)), byDevice(19.0f, 38.0f)));
        _introMessage->addChild(dot, 0);
        _dots2.pushBack(dot);
        dot->setVisible(false);
    }
    schedule([this](float) { updateDots2(); }, 0.18f, "updateDots2");
}

// PORT: -[ProfileCreation afterIntro]  @ 0x0019efe0
void ProfileCreation::afterIntro()
{
    Audio::shared().playEffect("UI Select Option.wav");
    unschedule("updateDots2");
    _dots2.clear();
    _introMessage->removeFromParentAndCleanup(true);
    _introMenu->removeFromParentAndCleanup(true);
    doLogic();
}

// PORT: -[ProfileCreation dismissDialog]  @ 0x0019f0a8
void ProfileCreation::dismissDialog()
{
    if (_dialog->isActive())
        _dialog->clearExistingDialogs();
    if (!_introMode)
        return;
    switch (_introStep)
    {
    case 0:
        say(_dialog, "That way, you can walk<br>around the world called Pixekai *beep*.");
        break;
    case 1:
        say(_dialog, "In this world you will find all sorts of adventures, creatures, mysteries and excitement!");
        break;
    case 2:
        say(_dialog, "Ok! Let's get you started!");
        // Jumps to step 4 and is then incremented, so the "select your avatar" line (step 4) is never shown.
        _introStep = 4;
        break;
    case 3:
        break;
    case 4:
        say(_dialog, "Before we go on, let's select your avatar.");
        break;
    case 5:
        say(_dialog, "Keep in mind that you can change your avatar<br>within the game whenever you like *beep*!");
        break;
    default:
    {
        // B002 is done talking: the start button becomes usable.
        _introMode  = false;
        auto* start = static_cast<MenuItem*>(_introMenu->getChildren().at(0));
        start->setEnabled(true);
        start->setOpacity(0xff);
        break;
    }
    }
    _introStep += 1;
}

// PORT: -[ProfileCreation askForName]  @ 0x0019f238
void ProfileCreation::askForName()
{
    _textDialog = Sprite::create("ProfileCreationDialog.png");
    addChild(_textDialog, 2);
    _textBox = Sprite::create("ProfileCreationTextField.png");
    addChild(_textBox, 3);
    // HiraKakuProN-W3 is an iOS system font; other systems draw the name with their own sans font.
    _textField = TextField::create(Size(winSize().width * 0.5f + 80.0f, byDevice(30.0f, 60.0f)), "HiraKakuProN-W3",
                                   byDevice(19.0f, 38.0f));
    _textField->setMaxLength(14);
    _textField->setText("");
    _textBox->addChild(_textField, 10);
    auto* nameButton = MenuItemImage::create("ProfileCreationName1.png", "ProfileCreationName2.png",
                                             [this](ax::Object*) { nameButtonPressed(); });
    _nameMenu        = Menu::create(nameButton, nullptr);
    addChild(_nameMenu, 3);
    // "TAP HERE" shows inside the empty box until something is typed.
    _ghostName = Label::createWithSystemFont("TAP HERE", "Arial", byDevice(12.0f, 24.0f));
    _ghostName->setOpacity(0x78);
    _ghostName->setAnchorPoint(Vec2::ZERO);
    _ghostName->setColor(Color3B::BLACK);
    _textBox->addChild(_ghostName, 1);
    schedule([this](float) { checkForGhostName(); }, "checkForGhostName");
    _textDialog->setPosition(Vec2(winSize().width * 0.5f, byDevice(205.0f, 520.0f)));
    _textBox->setPosition(Vec2(winSize().width * 0.5f + byDevice(-50.0f, -100.0f), byDevice(203.0f, 518.0f)));
    // PORT: the original puts the field at y -4 (-8 on iPad), where CCTextField's own label layout sat inside the
    // box. The port's field centres its line, so it is placed with its centre on the box's grey area (15 points
    // up, 30 on iPad).
    _textField->setPosition(Vec2(byDevice(14.0f, 28.0f), 0.0f));
    nameButton->setPosition(Vec2(_textDialog->getPosition().x + byDevice(115.0f, 230.0f), byDevice(191.0f, 490.0f)));
    _nameMenu->setPosition(Vec2::ZERO);
    _ghostName->setPosition(Vec2(byDevice(15.0f, 30.0f), byDevice(7.5f, 12.5f)));
    _textDialog->setScale(retinaScale(1.0f, 2.0f));
    _textBox->setScale(retinaScale(1.0f, 2.0f));
    _nameMenu->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation askForGender]  @ 0x0019f968
void ProfileCreation::askForGender()
{
    Audio::shared().playEffect("UI Open Menu.wav");
    _genderDialog = Sprite::create("ProfileCreationDialog.png");
    addChild(_genderDialog, 2);
    auto* message = Sprite::create("ProfileCreationGenderMessage.png");
    _genderDialog->addChild(message, 0);
    _male       = MenuItemImage::create("ProfileCreationMale100.png", "ProfileCreationMale50.png",
                                        [this](ax::Object*) { pickMale(); });
    _female     = MenuItemImage::create("ProfileCreationFemale100.png", "ProfileCreationFemale50.png",
                                        [this](ax::Object*) { pickFemale(); });
    _genderMenu = Menu::create(_female, _male, nullptr);
    _genderMenu->alignItemsHorizontallyWithPadding(20.0f);
    addChild(_genderMenu, 10);
    // The buttons unfold vertically.
    _male->setScaleY(0.1f);
    _male->runAction(ScaleTo::create(0.4f, 1.0f, 1.0f));
    _female->setScaleY(0.1f);
    _female->runAction(ScaleTo::create(0.4f, 1.0f, 1.0f));
    auto* boy = makeAvatar("Boy");
    _male->addChild(boy, 1);
    auto* girl = makeAvatar("Girl");
    _female->addChild(girl, 1);
    auto* confirm = MenuItemImage::create("ProfileCreationName1.png", "ProfileCreationName2.png",
                                          [this](ax::Object*) { genderPicked(); });
    _genderMenu->addChild(confirm, 0);
    confirm->setEnabled(false);
    confirm->setOpacity(0x7f);
    confirm->setTag(10);
    boy->setTag(5);
    girl->setTag(5);
    // The boy is selected by default.
    GameData::sharedData()->playerData()["CurrentAvatar"] = Value("Boy");
    _chosenGender                                         = "male";
    _male->setNormalImage(Sprite::create("ProfileCreationMale100.png"));
    _male->setSelectedImage(Sprite::create("ProfileCreationMale50.png"));
    _female->setNormalImage(Sprite::create("ProfileCreationFemale50.png"));
    _female->setSelectedImage(Sprite::create("ProfileCreationFemale15.png"));
    boy->sprite()->setOpacity(0xff);
    girl->sprite()->setOpacity(0x7f);
    auto* continueButton = static_cast<MenuItem*>(_genderMenu->getChildByTag(10));
    continueButton->setEnabled(true);
    continueButton->setOpacity(0xff);
    // PORT: the original builds a repeating fade pulse (tag 0x22b) here but never runs it.
    _genderDialog->setPosition(Vec2(winSize().width * 0.5f, byDevice(230.0f, 520.0f)));
    message->setPosition(Vec2(_genderDialog->getContentSize().width * 0.5f, byDevice(67.0f, 134.0f)));
    _genderMenu->setPosition(Vec2(winSize().width * 0.5f, byDevice(100.0f, 200.0f)));
    boy->setPosition(
        Vec2(_male->getContentSize().width * 0.5f, _male->getContentSize().height * 0.5f + byDevice(-9.0f, -15.0f)));
    girl->setPosition(Vec2(_female->getContentSize().width * 0.5f,
                           _female->getContentSize().height * 0.5f + byDevice(-9.0f, -15.0f)));
    continueButton->setPosition(Vec2(0.0f, byDevice(95.0f, 230.0f)));
    _genderDialog->setOpacity(0);
    girl->playAnimationAndForced("Idle", true);
    boy->playAnimationAndForced("Run", true);
    _male->removeChildByTag(0x309, true);
    _female->removeChildByTag(0x309, true);
    addHandCursor(_male);
    _genderDialog->setScale(retinaScale(1.0f, 2.0f));
    _genderMenu->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation askForConfirmation]  @ 0x001a0624
void ProfileCreation::askForConfirmation()
{
    _confirmationDialog = Sprite::create("ProfileCreationDialog.png");
    addChild(_confirmationDialog, 2);
    auto* message = Sprite::create("ProfileCreationConfirmationMessage.png");
    _confirmationDialog->addChild(message, 0);
    auto* yes         = MenuItemImage::create("ProfileCreationName1.png", "ProfileCreationName2.png",
                                              [this](ax::Object*) { confirmYes(); });
    auto* no          = MenuItemImage::create("ProfileCreationCancel1.png", "ProfileCreationCancel2.png",
                                              [this](ax::Object*) { confirmNo(); });
    _confirmationMenu = Menu::create(yes, no, nullptr);
    _confirmationMenu->alignItemsHorizontallyWithPadding(50.0f);
    addChild(_confirmationMenu, 2);
    _confirmationDialog->setPosition(Vec2(winSize().width * 0.5f, byDevice(220.0f, 480.0f)));
    message->setPosition(Vec2(_confirmationDialog->getContentSize().width * 0.5f, byDevice(65.0f, 134.0f)));
    _confirmationMenu->setPosition(Vec2(winSize().width * 0.5f, byDevice(205.0f, 460.0f)));
    _confirmationMenu->setScale(retinaScale(1.0f, 2.0f));
    _confirmationDialog->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation checkForGhostName]  @ 0x001a09d0
void ProfileCreation::checkForGhostName()
{
    if (!_textField)
        return;
    // The original also copied the hidden UIKit field's text into the label here; mm::TextField's label is the
    // field itself, so only the placeholder needs updating.
    if (_ghostName)
        _ghostName->setVisible(_textField->text().empty());
}

// PORT: -[ProfileCreation updateTicker]  @ 0x001a0aa8
void ProfileCreation::updateTicker()
{
    // Nothing schedules this: the original blinked a "|" at the end of the label while the keyboard was up.
    // mm::TextField draws its own cursor.
}

// PORT: -[ProfileCreation showDetails]  @ 0x001a0c4c
void ProfileCreation::showDetails()
{
    _details        = Node::create();
    const bool male = lowercase(_chosenGender) == "male";
    auto* icon      = Sprite::create(male ? "ProfileCreationMale100.png" : "ProfileCreationFemale100.png");
    auto* avatar    = makeAvatar(male ? "Boy" : "Girl");
    const Size size = icon->getContentSize();
    avatar->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f + byDevice(-10.0f, -30.0f)));
    icon->addChild(avatar, 1);
    Node* nameLabel;
    if (!GameData::sharedData()->isNormalText(_chosenName))
    {
        nameLabel = Label::createWithSystemFont(_chosenName, "HiraKakuProN-W3", 11.0f);
        icon->addChild(nameLabel, 0);
        nameLabel->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f + byDevice(-17.0f, -34.0f)));
    }
    else
    {
        nameLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", _chosenName);
        icon->addChild(nameLabel, 0);
        nameLabel->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f + byDevice(-14.0f, -28.0f)));
    }
    _details->addChild(icon, 0);
    addChild(_details, 2);
    _details->setPosition(Vec2(winSize().width * 0.5f, byDevice(100.0f, 200.0f)));
    _details->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation pickMale]  @ 0x001a1370
void ProfileCreation::pickMale()
{
    _female->stopAllActions();
    _male->stopAllActions();
    Audio::shared().playEffect("UI Cursor.wav");
    _bot->stopAllActions();
    _bot->setPosition(Vec2(winSize().width + byDevice(-80.0f, -120.0f), byDevice(105.0f, 230.0f)));
    GameData::sharedData()->playerData()["CurrentAvatar"] = Value("Boy");
    _chosenGender                                         = "male";
    _male->setNormalImage(Sprite::create("ProfileCreationMale100.png"));
    _male->setSelectedImage(Sprite::create("ProfileCreationMale50.png"));
    _female->setNormalImage(Sprite::create("ProfileCreationFemale50.png"));
    _female->setSelectedImage(Sprite::create("ProfileCreationFemale15.png"));
    auto* boy  = static_cast<SpriteCharacter*>(_male->getChildByTag(5));
    auto* girl = static_cast<SpriteCharacter*>(_female->getChildByTag(5));
    boy->sprite()->setOpacity(0xff);
    girl->sprite()->setOpacity(0x7f);
    auto* continueButton = static_cast<MenuItem*>(_genderMenu->getChildByTag(10));
    continueButton->setEnabled(true);
    continueButton->setOpacity(0xff);
    boy->sprite()->stopActionByTag(0x22b);
    girl->sprite()->stopActionByTag(0x22b);
    // PORT: the original builds a repeating fade pulse (tag 0x22b) here but never runs it.
    girl->playAnimationAndForced("Idle", true);
    boy->playAnimationAndForced("Run", true);
    _male->removeChildByTag(0x309, true);
    _female->removeChildByTag(0x309, true);
    addHandCursor(_male);
}

// PORT: -[ProfileCreation pickFemale]  @ 0x001a19e8
void ProfileCreation::pickFemale()
{
    _female->stopAllActions();
    _male->stopAllActions();
    Audio::shared().playEffect("UI Cursor.wav");
    _bot->stopAllActions();
    _bot->setPosition(Vec2(byDevice(50.0f, 80.0f), byDevice(105.0f, 230.0f)));
    GameData::sharedData()->playerData()["CurrentAvatar"] = Value("Girl");
    _chosenGender                                         = "female";
    _female->setNormalImage(Sprite::create("ProfileCreationFemale100.png"));
    _female->setSelectedImage(Sprite::create("ProfileCreationFemale50.png"));
    _male->setNormalImage(Sprite::create("ProfileCreationMale50.png"));
    _male->setSelectedImage(Sprite::create("ProfileCreationMale15.png"));
    auto* boy  = static_cast<SpriteCharacter*>(_male->getChildByTag(5));
    auto* girl = static_cast<SpriteCharacter*>(_female->getChildByTag(5));
    boy->sprite()->setOpacity(0x7f);
    girl->sprite()->setOpacity(0xff);
    auto* continueButton = static_cast<MenuItem*>(_genderMenu->getChildByTag(10));
    continueButton->setEnabled(true);
    continueButton->setOpacity(0xff);
    boy->sprite()->stopActionByTag(0x22b);
    girl->sprite()->stopActionByTag(0x22b);
    // PORT: the original builds a repeating fade pulse (tag 0x22b) here but never runs it.
    girl->playAnimationAndForced("Run", true);
    boy->playAnimationAndForced("Idle", true);
    _male->removeChildByTag(0x309, true);
    _female->removeChildByTag(0x309, true);
    // The cursor is measured on the male button but attached to the female one, as in the original.
    auto* hand = Sprite::create("HandCursor.png");
    hand->setAnchorPoint(Vec2(0.0f, 1.0f));
    hand->setPosition(Vec2(5.0f, _male->getContentSize().height - byDevice(22.0f, 44.0f)));
    hand->setTag(0x309);
    _female->addChild(hand, 1000);
    hand->runAction(
        RepeatForever::create(Sequence::create(MoveBy::create(0.4f, Vec2(byDevice(7.0f, 14.0f), 0.0f)),
                                               MoveBy::create(0.4f, Vec2(byDevice(-7.0f, -14.0f), 0.0f)), nullptr)));
}

// PORT: -[ProfileCreation genderPicked]  @ 0x001a1fbc
void ProfileCreation::genderPicked()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _genderDialog->removeFromParentAndCleanup(true);
    _genderMenu->removeFromParentAndCleanup(true);
    _bot->stopAllActions();
    _bot->runAction(MoveTo::create(0.6f, Vec2(_originalBotX, 160.0f)));
    doLogic();
}

// PORT: -[ProfileCreation nameButtonPressed]  @ 0x001a20b8
void ProfileCreation::nameButtonPressed()
{
    // An empty name is refused.
    if (_textField->text().empty())
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    unschedule("checkForGhostName");
    _ghostName->removeFromParentAndCleanup(true);
    Audio::shared().playEffect("UI Select Option.wav");
    _chosenName                                  = _textField->text();
    GameData::sharedData()->playerData()["Name"] = Value(_chosenName);
    _textField->resign();
    _textBox->removeFromParentAndCleanup(true);
    _nameMenu->removeFromParentAndCleanup(true);
    _textDialog->removeFromParentAndCleanup(true);
    _bot->runAction(JumpTo::create(0.75f, Vec2(winSize().width * 0.5f - 12.0f, winSize().height * 0.5f), 100.0f, 1));
    _bot->runAction(ScaleTo::create(0.75f, retinaScale(1.0f, 2.0f)));
    doLogic();
    Audio::shared().playEffect("UI Cursor.wav");
}

// PORT: -[ProfileCreation confirmYes]  @ 0x001a244c
void ProfileCreation::confirmYes()
{
    Audio::shared().playEffect("UI Select Option.wav");
    _confirmed = true;
    _confirmationDialog->removeFromParentAndCleanup(true);
    _details->removeFromParentAndCleanup(true);
    _confirmationMenu->removeFromParentAndCleanup(true);
    auto* loading = Sprite::create("General_Loading.png");
    loading->setAnchorPoint(Vec2(1.0f, 0.0f));
    loading->setPosition(Vec2(winSize().width, 0.0f));
    addChild(loading, 0x1e);
    loading->setOpacity(0);
    loading->runAction(Sequence::create(FadeIn::create(0.3f), DelayTime::create(0.1f),
                                        CallFunc::create([this] { goToMap(); }), nullptr));
    SpriteFrameCache::getInstance()->removeSpriteFrames();
    loading->setScale(retinaScale(1.0f, 2.0f));
}

// PORT: -[ProfileCreation confirmNo]  @ 0x001a26dc
void ProfileCreation::confirmNo()
{
    Audio::shared().playEffect("UI Back.wav");
    _confirmed = false;
    _confirmationDialog->removeFromParentAndCleanup(true);
    _details->removeFromParentAndCleanup(true);
    _confirmationMenu->removeFromParentAndCleanup(true);
    _step = 0;
    doLogic();
}

// PORT: -[ProfileCreation goToMap]  @ 0x001a279c
void ProfileCreation::goToMap()
{
    ax::Director::getInstance()->replaceScene(Game::scene());
}

// PORT: -[ProfileCreation doLogic]  @ 0x001a27f4
void ProfileCreation::doLogic()
{
    // Each step moves B002 and opens the matching dialog: name, avatar, confirmation.
    switch (_step)
    {
    case 0:
        _bot->stopAllActions();
        _bot->runAction(JumpTo::create(
            0.8f, Vec2(winSize().width + byDevice(-70.0f, -125.0f), byDevice(200.0f, 520.0f)), 100.0f, 1));
        _bot->runAction(ScaleTo::create(0.8f, retinaScale(0.7f, 1.4f)));
        askForName();
        break;
    case 1:
        _bot->stopAllActions();
        _bot->runAction(
            MoveTo::create(0.8f, Vec2(winSize().width + byDevice(-80.0f, -120.0f), byDevice(105.0f, 230.0f))));
        askForGender();
        break;
    case 2:
        _bot->stopAllActions();
        _bot->runAction(MoveTo::create(0.4f, Vec2(byDevice(80.0f, 160.0f), byDevice(100.0f, 200.0f))));
        askForConfirmation();
        showDetails();
        break;
    default:
        break;
    }
    _step += 1;
    if (_step == 0)
        doLogic();
}

// PORT: +[ProfileCreation scene]  @ 0x0019dbf4
ax::Scene* ProfileCreation::scene()
{
    auto* scene = Scene::create();
    auto* layer = mm::create<ProfileCreation>();
    scene->addChild(layer);
    return scene;
}

}  // namespace mm
