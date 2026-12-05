#include "game/AudioMenu.h"

#include "core/Audio.h"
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

// PORT: -[AudioMenu init]  @ 0x00121300
bool AudioMenu::init()
{
    if (!ax::Layer::init())
        return false;
    auto& support = GameData::sharedData()->supportData();
    _bgmList      = asList(at(support, "TestBGMList"));
    _seList       = asList(at(support, "TestSEList"));
    loadBackground();
    loadBackgroundIcons();
    loadBars();
    loadMenu();
    return true;
}

// PORT: -[AudioMenu loadBackground]  @ 0x00121470
void AudioMenu::loadBackground()
{
    _background = Sprite::create("RewardBoardsBG.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[AudioMenu loadBackgroundIcons]  @ 0x0012150c
void AudioMenu::loadBackgroundIcons()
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

// PORT: -[AudioMenu loadBars]  @ 0x00121704
void AudioMenu::loadBars()
{
    _bars = mm::create<ShoppingBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
}

// PORT: -[AudioMenu loadMenu]  @ 0x00121798
void AudioMenu::loadMenu()
{
    auto* bgmMenu = Menu::create();
    auto* seMenu  = Menu::create();
    for (size_t i = 0; i < _bgmList.size(); ++i)
    {
        auto* item =
            MenuItemFont::create(_bgmList[i].asString(), [this](ax::Object* sender) { bgmButtonPressed(sender); });
        item->setTag(static_cast<int>(i));
        bgmMenu->addChild(item, 0);
        item->setFontSizeObj(16);
        item->setFontNameObj("Arial");
    }
    for (size_t i = 0; i < _seList.size(); ++i)
    {
        auto* item =
            MenuItemFont::create(_seList[i].asString(), [this](ax::Object* sender) { seButtonPressed(sender); });
        item->setTag(static_cast<int>(i));
        seMenu->addChild(item, 0);
        item->setFontSizeObj(16);
        item->setFontNameObj("Arial");
    }
    bgmMenu->alignItemsVerticallyWithPadding(5.0f);
    seMenu->alignItemsVerticallyWithPadding(5.0f);
    bgmMenu->setPosition(Vec2(100.0f, 160.0f));
    seMenu->setPosition(Vec2(winSize().width - 100.0f, 160.0f));
    addChild(bgmMenu, 0);
    addChild(seMenu, 0);
}

// PORT: -[AudioMenu bgmButtonPressed:]  @ 0x00121aa8
void AudioMenu::bgmButtonPressed(ax::Object* pressed0)
{
    const int index = static_cast<ax::Node*>(pressed0)->getTag();
    Audio::shared().playBackgroundMusic(_bgmList[index].asString(), true);
}

// PORT: -[AudioMenu seButtonPressed:]  @ 0x00121b1c
void AudioMenu::seButtonPressed(ax::Object* pressed0)
{
    const int index = static_cast<ax::Node*>(pressed0)->getTag();
    Audio::shared().playEffect(_seList[index].asString());
}

// PORT: -[AudioMenu repositionScrollingTexture]  @ 0x00121b90
void AudioMenu::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[AudioMenu barsCloseButtonPressed]  @ 0x00121c6c
void AudioMenu::barsCloseButtonPressed()
{
    Audio::shared().playEffect("UI Close Menu.wav");
    Director::getInstance()->popScene();
}

// PORT: +[AudioMenu scene]  @ 0x001212b0
ax::Scene* AudioMenu::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<AudioMenu>());
    return scene;
}

}  // namespace mm
