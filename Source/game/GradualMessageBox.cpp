#include "game/GradualMessageBox.h"

#include "core/Audio.h"
#include "game/CreditsScene.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/IntroToGame.h"
#include "game/MicroWheel.h"
#include "game/PremiumShop.h"
#include "game/ProfileCreation.h"
#include "game/StoryTeller.h"

#include <typeinfo>

using namespace ax;

namespace mm
{
namespace
{
// File-scope counter `_use` of the original: bumped on every init, wraps to 1
// after 12. Nothing reads it in this class; kept for fidelity.
int s_use = 0;

// The 38-space placeholder string at 0x289258.
const char* const kSpaces38 = "                                      ";

// [self->bg getChildByTag:i] for the text lines (tags 0..5). nil-safe like ObjC.
Label* lineLabel(Sprite* bg, int tag)
{
    return bg ? dynamic_cast<Label*>(bg->getChildByTag(tag)) : nullptr;
}

std::u16string toUtf16(const std::string& s)
{
    std::u16string out;
    StringUtils::UTF8ToUTF16(s, out);
    return out;
}
}  // namespace

Node* GradualMessageBox::grandparent()
{
    Node* p = getParent();
    return p ? p->getParent() : nullptr;
}

// [[[self parent] parent] class] == [T class]: exact class match, as the original.
template <class T>
bool GradualMessageBox::grandparentIs()
{
    Node* gp = grandparent();
    return gp && typeid(*gp) == typeid(T);
}

// PORT: -[GradualMessageBox initAtPosition:andPortrait:andPortraitDirection:]  @ 0x000b6940
bool GradualMessageBox::initAtPositionAndPortraitAndPortraitDirection(const std::string& position0,
                                                                      const std::string& portrait1,
                                                                      const std::string& direction2)
{
    if (!Layer::init())
        return false;
    _preloaded = 0;
    _dialogPos = position0;
    _portrait  = portrait1;
    // Quirk kept: the direction argument is ignored, the portrait is always on the left.
    (void)direction2;
    _portraitDirection = "Left";
    s_use              = (s_use > 11) ? 1 : s_use + 1;

    // [self setIsTouchEnabled:YES] (standard touch delegate -> ccTouchesEnded:withEvent:).
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    // port: desktop input. Enter / Space act like a tap on the box.
    auto* keys         = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_ENTER || code == EventKeyboard::KeyCode::KEY_KP_ENTER ||
            code == EventKeyboard::KeyCode::KEY_SPACE)
            handleTapAt(Vec2::ZERO);
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);

    _written.clear();
    _active = false;
    _lines.clear();
    _enteredOnce = false;
    return true;
}

// PORT: -[GradualMessageBox getBG]  @ 0x000b6a78
ax::Sprite* GradualMessageBox::getBG()
{
    return _bg;
}

// PORT: -[GradualMessageBox onEnter]  @ 0x000b6a88
void GradualMessageBox::onEnter()
{
    ax::Layer::onEnter();
    if (!_enteredOnce)
    {
        GameData* gd       = GameData::sharedData();
        const bool iphone5 = gd->iphone5();
        std::string file   = iphone5 ? "NewDialogBoxBGLarge.png" : "NewDialogBoxBG.png";
        if (grandparentIs<ProfileCreation>())
            file = "ProfileCreationIntro.png";
        // cocos2d 1.x pixel formats 1 / 7 = RGBA8888 / RGB5A1.
        if (GameData::sharedData()->lowQualityMode())
            Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
        _bg = Sprite::create(file);
        if (GameData::sharedData()->lowQualityMode())
            Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
        _button = nullptr;

        const Size ws = winSize();
        if (lowercase(_dialogPos) == "bottom")
        {
            _bg->setPosition(Vec2(ws.width * 0.5f, _bg->getContentSize().height * 0.5f));
            _bg->setAnchorPoint(Vec2(0.5f, 0.5f));
        }
        else if (lowercase(_dialogPos) == "top")
        {
            _bg->setPosition(Vec2(ws.width * 0.5f, ws.height));
            _bg->setAnchorPoint(Vec2(0.5f, 1.0f));
        }
        else if (lowercase(_dialogPos) == "center")
        {
            _bg->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
        }

        if (grandparentIs<ProfileCreation>())
            _bg->setPosition(Vec2(_bg->getPositionX(), _bg->getPositionY() + 10.0f));
        addChild(_bg, 0);
        generateLabels();
        loadPortrait();
        loadNameLabel();

        if (!grandparentIs<Game>() && !grandparentIs<ProfileCreation>() && !grandparentIs<PremiumShop>() &&
            !grandparentIs<MicroWheel>() && !grandparentIs<CreditsScene>())
            _bg->setOpacity(0);
        if (GameData::sharedData()->hideDialogBackground())
            _bg->setOpacity(0);
        if (grandparentIs<StoryTeller>())
            _bg->setOpacity(0);
        if (grandparentIs<StoryTeller>())
            schedule([this](float) { write(); }, 0.07f, "write");
        _enteredOnce = true;
    }
    // ipadRetina ? 2.0 : 1.0 (floats at 0x000b71e0 / 0x000b71e4); the port uses the iPhone layout.
    if (_bg)
        _bg->setScale(1.0f);
}

// PORT: -[GradualMessageBox loadNameLabel]  @ 0x000b71e8
void GradualMessageBox::loadNameLabel()
{
    const char* font =
        GameData::sharedData()->currentLanguage() == 1 ? "AmericanCaptain30.fnt" : "KarnivoreBlack22.fnt";
    _nameLabel = Label::createWithBMFont(font, "");
    _nameLabel->setAnchorPoint(Vec2::ZERO);
    // iPhone: (17, 105); iPad was (25, 212).
    _nameLabel->setPosition(Vec2(17.0f, 105.0f));
    _nameLabel->setTag(1000);
    if (_bg)
        _bg->addChild(_nameLabel, 100);
}

// PORT: -[GradualMessageBox setName:]  @ 0x000b7318
void GradualMessageBox::setName(const std::string& name0)
{
    // The original lowercases the name (DialogManager passes it uppercased).
    if (_nameLabel)
        _nameLabel->setString(lowercase(name0));
}

// PORT: -[GradualMessageBox setPreloaded:]  @ 0x000b7354
void GradualMessageBox::setPreloaded(const std::string& preloaded0)
{
    // [param length]: UTF-16 length, as NSString.
    _preloaded = static_cast<int>(toUtf16(preloaded0).size());
}

// PORT: -[GradualMessageBox createButton]  @ 0x000b737c
void GradualMessageBox::createButton()
{
    GameData* gd = GameData::sharedData();
    if (gd->boolForSwitch("ForceToBuySilverEgg"))
        return;
    if (gd->shoppingTutorialStage() == 3 || gd->shoppingTutorialStage() == 20)
        return;

    _button = Sprite::create("MessageBoxButton1.png");
    if (_bg)
        _bg->addChild(_button, 1);
    _buttonIndex = 1;
    if (grandparentIs<StoryTeller>())
        _button->setVisible(false);
    if (grandparentIs<ProfileCreation>())
    {
        const Size bgS = _bg ? _bg->getContentSize() : Size::ZERO;
        const Size bS  = _button->getContentSize();
        _button->setPosition(Vec2(bgS.width - bS.width * 0.5f - 8.0f, -bgS.height));
    }
    if (GameData::sharedData()->hideDialogBackground())
        _button->setVisible(false);
    if (grandparentIs<Game>())
    {
        if (static_cast<Game*>(grandparent())->usingConfirmationBox())
            _button->setVisible(false);
    }
    if (grandparentIs<CreditsScene>())
        _button->setVisible(false);

    _button->runAction(RepeatForever::create(
        Sequence::create(ScaleTo::create(0.45f, 0.82f, 0.82f), ScaleTo::create(0.45f, 1.0f, 1.0f), nullptr)));
    schedule([this](float) { updateButton(); }, 0.5f, "updateButton");
}

// PORT: -[GradualMessageBox updateButton]  @ 0x000b7784
void GradualMessageBox::updateButton()
{
    // Only cycles the index; nothing reads it (the button frame never changes).
    if (grandparentIs<StoryTeller>())
        return;
    if (GameData::sharedData()->hideDialogBackground())
        return;
    _buttonIndex = (_buttonIndex > 1) ? 1 : _buttonIndex + 1;
}

// PORT: -[GradualMessageBox setPaddingForLabel:to:]  @ 0x000b781c
void GradualMessageBox::setPaddingForLabelTo(ax::Label* label0, float to1)
{
    // The original walks the CCLabelBMFont's character sprites (its children):
    // each one is placed `to` points right of the previous one, keeping its y.
    // Axmol exposes them through getLetter(). Not called anywhere in the game.
    if (!label0)
        return;
    Sprite* prev    = label0->getLetter(0);
    const int count = label0->getStringLength();
    for (int i = 1; i < count; ++i)
    {
        Sprite* cur       = label0->getLetter(i);
        const float prevX = prev ? prev->getPositionX() : 0.0f;
        if (cur)
            cur->setPosition(Vec2(prevX + to1, cur->getPositionY()));
        prev = cur;
    }
}

// PORT: -[GradualMessageBox generateLabels]  @ 0x000b793c
void GradualMessageBox::generateLabels()
{
    // iPhone values only (iPad: ProfileCreation x 145, offsets 35 / 90, line gap 14).
    const char* font =
        GameData::sharedData()->currentLanguage() == 1 ? "AmericanCaptain30.fnt" : "KarnivoreBlack22.fnt";
    for (int i = 0; i != 6; ++i)
    {
        Label* label = Label::createWithBMFont(font, kSpaces38);
        // cocos2d 1.x's CCLabelBMFont keeps its previous contentSize when set to
        // an empty string, so the height used below is the 38-space string's.
        const float labelH = label->getContentSize().height;
        label->setString("");
        label->setAnchorPoint(Vec2(0.0f, 0.5f));
        label->setTag(i);
        if (_bg)
            _bg->addChild(label, 0);
        label->setColor(Color3B(255, 255, 255));

        int topOffset = 50;
        float x;
        if (grandparentIs<StoryTeller>())
        {
            x = 25.0f;
        }
        else
        {
            x = 15.0f;
            if (grandparentIs<ProfileCreation>())
            {
                topOffset = 19;
                x         = 70.0f;
            }
        }
        const float bgH = _bg ? _bg->getContentSize().height : 0.0f;
        const float y   = (bgH - static_cast<float>(topOffset)) - static_cast<float>(i) * (labelH * 0.5f + 7.0f);
        label->setPosition(Vec2(x, y));
    }
    positionLabels();
}

// PORT: -[GradualMessageBox positionLabels]  @ 0x000b7c78
void GradualMessageBox::positionLabels()
{
    // Despite the name, this only places the "next" button.
    const Size bgS = _bg ? _bg->getContentSize() : Size::ZERO;
    if (!_button)
        return;  // setPosition: on nil
    const Size bS = _button->getContentSize();
    float x       = bgS.width - bS.width * 0.5f - 11.0f;
    float y       = bS.height * 0.5f + 8.0f;
    if (grandparentIs<StoryTeller>() && lowercase(_dialogPos) == "center")
    {
        x = bgS.width - bS.width * 0.5f - 8.0f;
        y = -bgS.height;
    }
    _button->setPosition(Vec2(x, y));
}

// PORT: -[GradualMessageBox autoComplete]  @ 0x000b7e88
void GradualMessageBox::autoComplete()
{
    unschedule("write");
    for (int i = 0; i != 6; ++i)
    {
        Label* label           = lineLabel(_bg, i);
        const std::string text = static_cast<size_t>(i) < _lines.size() ? at(_lines, static_cast<size_t>(i)).asString()
                                                                        : std::string(kSpaces38);
        if (label)
            label->setString(text);
    }
    _active = false;
    positionLabels();
}

// PORT: -[GradualMessageBox write]  @ 0x000b7f7c
void GradualMessageBox::write()
{
    Audio::shared().playEffect("DialogClick.wav");
    int steps = grandparentIs<StoryTeller>() ? 3 : 5;
    bool skip = false;
    if (_preloaded > 0)
    {
        steps += _preloaded;
        _preloaded = 0;
        if (steps < 1)
            skip = true;
    }
    if (!skip)
    {
        int pass = 0;
        do
        {
            // for (NSString* line in lines), i = index: append the next character
            // to the first line that isn't fully written, then start the next pass.
            for (size_t i = 0; i < _lines.size(); ++i)
            {
                const std::u16string line = toUtf16(at(_lines, i).asString());
                if (i >= _written.size())
                    break;  // port guard: setText keeps both arrays the same size
                std::u16string& written = _written[i];
                if (written.size() < line.size())
                {
                    written.push_back(line[written.size()]);  // appendFormat:@"%C"
                    if (Label* label = lineLabel(_bg, static_cast<int>(i)))
                    {
                        std::string utf8;
                        if (StringUtils::UTF16ToUTF8(written, utf8))
                            label->setString(utf8);
                    }
                    break;
                }
                if (i == _lines.size() - 1)
                {
                    unschedule("write");
                    _active = false;
                    if (!_button)
                        createButton();
                }
            }
            ++pass;
        } while (pass != steps);
    }
    positionLabels();
}

// PORT: -[GradualMessageBox setText:]  @ 0x000b82a4
void GradualMessageBox::setText(const ax::ValueVector& text0)
{
    _lines.clear();
    _active = true;
    _written.clear();
    _lines = text0;
    for (size_t i = 0; i < _lines.size(); ++i)
        _written.emplace_back();  // [NSMutableString stringWithString:@""]
    clearLabels();
    schedule([this](float) { write(); }, 0.05f, "write");
}

// PORT: -[GradualMessageBox clearLabels]  @ 0x000b8434
void GradualMessageBox::clearLabels()
{
    for (int i = 0; i != 6; ++i)
    {
        if (Label* label = lineLabel(_bg, i))
            label->setString("");
    }
}

// PORT: -[GradualMessageBox toggleVisible]  @ 0x000b8490
void GradualMessageBox::toggleVisible()
{
    if (!isVisible())
    {
        setVisible(true);
        return;
    }
    setVisible(false);
}

// PORT: -[GradualMessageBox show]  @ 0x000b84d4
void GradualMessageBox::show()
{
    toggleVisible();
}

// PORT: -[GradualMessageBox hide]  @ 0x000b84e4
void GradualMessageBox::hide()
{
    if (!_bg)
        return;
    _bg->setScale(1.0f);
    _bg->runAction(
        Sequence::create(ScaleTo::create(0.2f, 0.01f), CallFunc::create([this] { toggleVisible(); }), nullptr));
}

// PORT: -[GradualMessageBox changePosition:]  @ 0x000b85b4
void GradualMessageBox::changePosition(const std::string& position0)
{
    // Case-sensitive, unlike onEnter. Not called anywhere in the game.
    const Size ws  = winSize();
    const Size bgS = _bg ? _bg->getContentSize() : Size::ZERO;
    Vec2 p;
    if (position0 == "BOTTOM")
        p = Vec2(ws.width * 0.5f, bgS.height * 0.5f);
    else if (position0 == "TOP")
        // Quirk kept: the binary subtracts from winSize.width, not height.
        p = Vec2(ws.width * 0.5f, ws.width - bgS.height * 0.5f);
    else if (position0 == "CENTER")
        p = Vec2(ws.width * 0.5f, 160.0f);
    else
        return;
    if (_bg)
        _bg->setPosition(p);
}

// PORT: -[GradualMessageBox ccTouchesEnded:withEvent:]  @ 0x000b8814
void GradualMessageBox::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    (void)event1;
    // [touches anyObject] -> locationInView -> convertToGL: Axmol's getLocation() is already in GL space.
    const Vec2 location = ended0.empty() ? Vec2::ZERO : ended0.front()->getLocation();
    handleTapAt(location);
}

void GradualMessageBox::handleTapAt(const ax::Vec2& location)
{
    GameData* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() == 3 || gd->shoppingTutorialStage() == 20)
        return;
    // The original also compares the grandparent with StoryTeller here and ignores the result.
    const float limit = static_cast<float>(static_cast<int>(winSize().height));
    if (location.y < limit && !_active)
    {
        Node* gp = grandparent();
        if (grandparentIs<Game>())
            static_cast<Game*>(gp)->closeMessageBox();
        else if (grandparentIs<StoryTeller>())
            static_cast<StoryTeller*>(gp)->dismissDialog();
        else if (grandparentIs<ProfileCreation>())
            static_cast<ProfileCreation*>(gp)->dismissDialog();
        else if (grandparentIs<IntroToGame>())
            static_cast<IntroToGame*>(gp)->dismissDialog();
    }
}

// PORT: -[GradualMessageBox loadButton]  @ 0x000b8a7c
void GradualMessageBox::loadButton()
{
    // Empty in the original.
}

// PORT: -[GradualMessageBox loadPortrait]  @ 0x000b8a80
void GradualMessageBox::loadPortrait()
{
    if (_portrait.empty())
        return;
    if (isPortraitValid(_portrait) != true)
        return;
    if (_portraitSprite)
        removeChild(_portraitSprite, true);
    _portraitSprite = Sprite::create(_portrait);
    if (!_portraitSprite)
        return;  // port guard: missing file (the original would add nil)
    const Size cs         = _portraitSprite->getContentSize();
    const float y         = cs.height * 0.5f;
    const std::string dir = lowercase(_portraitDirection);
    if (dir == "left")
    {
        _portraitSprite->setPosition(Vec2(cs.width * 0.5f - 40.0f, y));
    }
    else if (dir == "center")
    {
        _portraitSprite->setPosition(Vec2(winSize().width * 0.5f, y));
    }
    else if (dir == "right")
    {
        _portraitSprite->setPosition(Vec2(winSize().width - cs.width * 0.5f + 40.0f, y));
        _portraitSprite->setFlippedX(true);
    }
    addChild(_portraitSprite, -1);
}

// PORT: -[GradualMessageBox isPortraitValid:]  @ 0x000b8d5c
bool GradualMessageBox::isPortraitValid(const std::string& valid0)
{
    const std::string s = lowercase(valid0);
    return s != "portrait_comm_b002.png" && s != "portrait_comm_malk.png";
}

}  // namespace mm
