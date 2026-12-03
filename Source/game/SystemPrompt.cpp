#include "game/SystemPrompt.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[SystemPrompt initWithText:andDarkScreen:]  @ 0x001caedc
bool SystemPrompt::initWithTextAndDarkScreen(const std::string& text0, bool screen1)
{
    if (!ax::Layer::init())
        return false;
    _text   = text0;
    auto gd = GameData::sharedData();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA4);
    if (screen1)
        loadDarkness();
    loadDialog();
    if (gd->lowQualityMode())
        ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGB5A1);
    return true;
}

// PORT: -[SystemPrompt loadDarkness]  @ 0x001cb00c
void SystemPrompt::loadDarkness()
{
    auto dark = fullScreenSprite("General_BlackScreen.png");
    dark->setAnchorPoint(Vec2::ZERO);
    dark->setPosition(Vec2::ZERO);
    dark->setScale(2.0f);
    addChild(dark, 0);
}

// PORT: -[SystemPrompt loadDialog]  @ 0x001cb098
void SystemPrompt::loadDialog()
{
    auto dialog = ax::Sprite::create("SystemPrompt.png");
    dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(dialog, 1);
    auto label = ax::Label::createWithBMFont("KarnivoreBlack22.fnt", _text);
    label->setPosition(Vec2(dialog->getContentSize().width * 0.5f, dialog->getContentSize().height * 0.5f));
    dialog->addChild(label, 0);
    dialog->setOpacity(190);
    label->setScale(0.8f);
}

}  // namespace mm
