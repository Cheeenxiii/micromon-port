#include "game/ManualScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}
}  // namespace

// PORT: -[ManualScene init]  @ 0x001ddfcc
bool ManualScene::init()
{
    if (!ax::Layer::init())
        return false;
    Audio::shared().playEffect("UI Open Menu.wav");
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadBackgroundIcons();
    loadBars();
    loadMenuOfType(0);
    return true;
}

// PORT: -[ManualScene loadBackground]  @ 0x001de0bc
void ManualScene::loadBackground()
{
    _background = Sprite::create("OnlineArenaBG3.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
    if (_usingIPad)
        _background->setScale(1.3f);
}

// PORT: -[ManualScene loadBackgroundIcons]  @ 0x001de188
void ManualScene::loadBackgroundIcons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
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
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[ManualScene loadBars]  @ 0x001de380
void ManualScene::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);

    auto* header = Sprite::create("ManualHeader.png");
    header->setAnchorPoint(Vec2(0.0f, 1.0f));
    header->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 14.0f : 7.0f)));
    addChild(header, 2000);
}

// PORT: -[ManualScene loadMenuOfType:]  @ 0x001de4fc
void ManualScene::loadMenuOfType(int type0)
{
    _lastMenuType = type0;
    if (_menu)
        _menu->removeAllChildrenWithCleanup(true);
    _menu = mm::create<ManualMenu>([&](ManualMenu* o) { return o->initWithType(type0); });
    _menu->setPosition(Vec2::ZERO);
    addChild(_menu, 1);
    _bars->setBottomText("Select a topic to learn more about.");
}

// PORT: -[ManualScene loadSlide:]  @ 0x001de5e8
void ManualScene::loadSlide(int slide0)
{
    if (_slide)
    {
        _slide->removeFromParentAndCleanup(true);
        _slide = nullptr;
    }
    _slide = Sprite::create(nsformat("%d_image.png", slide0));
    _slide->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_slide, 10);

    auto* text = Sprite::create(nsformat("%d_text.png", slide0));
    text->setAnchorPoint(Vec2::ZERO);
    text->setPosition(Vec2::ZERO);
    _slide->addChild(text, 0);
    _bars->setBottomText("Tap the X to exit.");
    if (_usingIPad)
        _slide->setScale(1.08f);
}

// PORT: -[ManualScene repositionScrollingTexture]  @ 0x001de804
void ManualScene::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[ManualScene manualMenuButtonPressed:]  @ 0x001de8e0
void ManualScene::manualMenuButtonPressed(int pressed0)
{
    if (!_menu)
        return;
    // Main menu: the first five buttons open a sub menu (or the last slide), the sixth the "other" menu.
    // Sub menus: each button opens the slide numbered after the previous menus' slides.
    int slideBase = 0;
    switch (_menu->getType())
    {
    case 0:
    {
        static const int target[6] = {1, 2, 3, 4, -1, 5};
        if (pressed0 < 0 || pressed0 > 5)
            return;
        if (pressed0 == 4)
        {
            Audio::shared().playEffect("UI Select Option.wav");
            destroyMenu();
            loadSlide(0x18);
            return;
        }
        Audio::shared().playEffect("UI Cursor.wav");
        destroyMenu();
        loadMenuOfType(target[pressed0]);
        return;
    }
    case 1:
        slideBase = 1;
        break;
    case 2:
        slideBase = 7;
        break;
    case 3:
        slideBase = 0xd;
        break;
    case 4:
        slideBase = 0x12;
        break;
    case 5:
        slideBase = 0x16;
        break;
    default:
        return;
    }
    Audio::shared().playEffect("UI Select Option.wav");
    destroyMenu();
    loadSlide(pressed0 + slideBase);
}

// PORT: -[ManualScene destroyMenu]  @ 0x001ded3c
void ManualScene::destroyMenu()
{
    if (!_menu)
        return;
    _menu->removeFromParentAndCleanup(true);
    _menu = nullptr;
}

// PORT: -[ManualScene destroySlide]  @ 0x001ded70
void ManualScene::destroySlide()
{
    if (!_slide)
        return;
    _slide->removeFromParentAndCleanup(true);
    _slide = nullptr;
}

// PORT: -[ManualScene barsCloseButtonPressed]  @ 0x001deda4
void ManualScene::barsCloseButtonPressed()
{
    if (!_menu)
    {
        if (!_slide)
            return;
        Audio::shared().playEffect("UI Back.wav");
        destroySlide();
        loadMenuOfType(_lastMenuType);
        return;
    }
    if (_menu->getType() == 0)
    {
        Audio::shared().playEffect("UI Close Menu.wav");
        Director::getInstance()->popScene();
        return;
    }
    Audio::shared().playEffect("UI Back.wav");
    destroyMenu();
    loadMenuOfType(0);
}

// PORT: +[ManualScene scene]  @ 0x001ddf7c
ax::Scene* ManualScene::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<ManualScene>());
    return scene;
}

}  // namespace mm
