#include "game/MicroWheelPrompt.h"

#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelPrompt initWithText:andYesSelector:andNoSelector:forTarget:]  @ 0x001ccefc
bool MicroWheelPrompt::initWithTextAndYesSelectorAndNoSelectorForTarget(const std::string& text0,
                                                                        std::function<void()> yes1,
                                                                        std::function<void()> no2)
{
    if (!Layer::init())
        return false;
    _selectorForYes = std::move(yes1);
    _selectorForNo  = std::move(no2);
    _text           = text0;
    _usingIPad      = GameData::sharedData()->ipad();
    loadPrompt();
    return true;
}

// PORT: -[MicroWheelPrompt loadPrompt]  @ 0x001ccfdc
void MicroWheelPrompt::loadPrompt()
{
    auto* background = Sprite::create("MicroWheelPromptBG.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);

    auto* yes  = MenuItemImage::create("MicroWheelPromptYes1.png", "MicroWheelPromptYes2.png", [this](ax::Object*) {
        if (_selectorForYes)
            _selectorForYes();
    });
    auto* no   = MenuItemImage::create("MicroWheelPromptNo1.png", "MicroWheelPromptNo2.png", [this](ax::Object*) {
        if (_selectorForNo)
            _selectorForNo();
    });
    auto* menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 100.0f : 50.0f));
    background->addChild(menu, 0);
    menu->alignItemsHorizontallyWithPadding(_usingIPad ? 120.0f : 60.0f);

    auto* label = Label::createWithBMFont("Karnivore20White.fnt", _text);
    label->setAnchorPoint(Vec2::ZERO);
    const float scale = _usingIPad ? 2.0f : 1.0f;
    label->setPosition(Vec2(10.0f * scale, 85.0f * scale));
    background->addChild(label, 0);
}

}  // namespace mm
