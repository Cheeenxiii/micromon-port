#include "game/ConfirmationBox.h"

#include "core/Audio.h"
#include "game/CreditsScene.h"
#include "game/Game.h"
#include "game/GameData.h"

using namespace ax;

namespace mm
{
// PORT: -[ConfirmationBox init]  @ 0x000e2940
bool ConfirmationBox::init()
{
    if (!Node::init())
        return false;
    _answer = false;
    // Original: usingIPad = [[GameData sharedData] ipad]. The port always uses
    // the iPhone layout.
    _usingIPad = false;
    schedule([this](float) { startConfirmation(); }, 1.0f, "startConfirmation");
    return true;
}

// PORT: -[ConfirmationBox startConfirmation]  @ 0x000e29e0
void ConfirmationBox::startConfirmation()
{
    unschedule("startConfirmation");
    loadBackground();
    loadMenu();

    // port: desktop input. Enter = YES, Escape = NO (the original only has the
    // touch menu built in loadMenu).
    auto* keys         = EventListenerKeyboard::create();
    keys->onKeyPressed = [this](EventKeyboard::KeyCode code, ax::Event*) {
        if (code == EventKeyboard::KeyCode::KEY_ENTER || code == EventKeyboard::KeyCode::KEY_KP_ENTER)
            chooseYES();
        else if (code == EventKeyboard::KeyCode::KEY_ESCAPE)
            chooseNO();
    };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(keys, this);
}

// PORT: -[ConfirmationBox loadBackground]  @ 0x000e2a30
void ConfirmationBox::loadBackground()
{
    // cocos2d 1.x pixel formats 1 / 7 = RGBA8888 / RGB5A1.
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    _background = Sprite::create("ConfirmationBox.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.0f));
    const int scale = _usingIPad ? 2 : 1;  // always 1 in the port (iPhone layout)
    _background->setPosition(Vec2(winSize().width - static_cast<float>(scale * 30), static_cast<float>(scale) * 102.5f));
    addChild(_background, 0);
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[ConfirmationBox loadMenu]  @ 0x000e2be8
void ConfirmationBox::loadMenu()
{
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    auto* yes  = MenuItemImage::create("ConfirmationBoxYES1.png", "ConfirmationBoxYES2.png",
                                       [this](Object*) { chooseYES(); });
    auto* no   = MenuItemImage::create("ConfirmationBoxNO1.png", "ConfirmationBoxNO2.png",
                                       [this](Object*) { chooseNO(); });
    auto* menu = Menu::create(yes, no, nullptr);
    const Size cs = _background->getContentSize();
    // 2.5 on iPhone, 5.0 on iPad (doubles at 0x000e2e00 / 0x000e2e08).
    const float offset = _usingIPad ? 5.0f : 2.5f;
    menu->setPosition(Vec2(cs.width * 0.5f, cs.height * 0.5f - offset));
    menu->alignItemsVerticallyWithPadding(2.0f);
    _background->addChild(menu, 0);
    if (GameData::sharedData()->lowQualityMode())
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// PORT: -[ConfirmationBox chooseYES]  @ 0x000e2e10
void ConfirmationBox::chooseYES()
{
    _answer = true;
    reportData();
}

// PORT: -[ConfirmationBox chooseNO]  @ 0x000e2e30
void ConfirmationBox::chooseNO()
{
    _answer = false;
    Audio::shared().playEffect("NoDialog.wav");
    reportData();
}

// PORT: -[ConfirmationBox reportData]  @ 0x000e2e94
void ConfirmationBox::reportData()
{
    // Control flow checked against the disassembly (the lifted code aliases
    // self/parent): the parent is told, then the box removes itself; for any
    // other parent class it just returns without removing itself.
    GameData::sharedData()->setLastConfirmationBoxAnswer(_answer);
    Node* parent = getParent();
    if (!parent)
        return;
    // [[self parent] class] == [Game class]: exact class match, as the original.
    if (typeid(*parent) == typeid(Game))
    {
        static_cast<Game*>(parent)->confirmationBoxReported();
    }
    else if (typeid(*parent) == typeid(CreditsScene))
    {
        if (_answer)
            static_cast<CreditsScene*>(parent)->confirmationSaveYes();
        else
            static_cast<CreditsScene*>(parent)->confirmationSaveNo();
    }
    else
    {
        return;
    }
    removeFromParentAndCleanup(true);
}

}  // namespace mm
