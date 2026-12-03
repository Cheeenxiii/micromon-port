#include "game/PROBattleBuyLegendary.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleBuyLegendary init]  @ 0x001baf2c
bool PROBattleBuyLegendary::init()
{
    if (!ax::Layer::init())
        return false;
    _quantity = 1;
    loadDialog();
    loadQuantitySelector();
    loadInfoLabels();
    loadOKButton();
    loadBackButton();
    updateInfoLabels();
    return true;
}

// PORT: -[PROBattleBuyLegendary loadDialog]  @ 0x001bafdc
void PROBattleBuyLegendary::loadDialog()
{
    _dialog = Sprite::create("PROBattleBuyLegendaryBG.png");
    _dialog->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(_dialog, 0);
}

// PORT: -[PROBattleBuyLegendary loadQuantitySelector]  @ 0x001bb0e0
void PROBattleBuyLegendary::loadQuantitySelector()
{
    _quantityLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "1");
    _quantityLabel->setPosition(Vec2(70.0f, 65.0f));
    _quantityLabel->setScale(2.5f);
    _dialog->addChild(_quantityLabel, 0);

    // The down arrow is the up arrow turned upside down.
    _upButton   = MenuItemImage::create("PROBattleBuyLegendaryUp1.png", "PROBattleBuyLegendaryUp2.png",
                                        [this](ax::Object*) { upButtonPressed(); });
    _downButton = MenuItemImage::create("PROBattleBuyLegendaryUp1.png", "PROBattleBuyLegendaryUp2.png",
                                        [this](ax::Object*) { downButtonPressed(); });
    _downButton->setRotation(180.0f);
    _upButton->setPosition(Vec2(70.0f, 105.0f));
    _downButton->setPosition(Vec2(_upButton->getPosition().x, 25.0f));
    auto* menu = Menu::create(_upButton, _downButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    _dialog->addChild(menu, 0);
}

// PORT: -[PROBattleBuyLegendary loadInfoLabels]  @ 0x001bb2c4
void PROBattleBuyLegendary::loadInfoLabels()
{
    _infoDiamondsLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _infoDiamondsLabel->setAnchorPoint(Vec2::ZERO);
    _infoDiamondsLabel->setPosition(Vec2(145.0f, 100.0f));
    _dialog->addChild(_infoDiamondsLabel, 0);

    _infoRequiredLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "-");
    _infoRequiredLabel->setAnchorPoint(Vec2::ZERO);
    _infoRequiredLabel->setPosition(Vec2(_infoDiamondsLabel->getPosition().x, 80.0f));
    _dialog->addChild(_infoRequiredLabel, 0);

    _infoNotEnoughLabel = Label::createWithBMFont("KarnivoreBlack22.fnt", "Not enough bytes!");
    _infoNotEnoughLabel->setAnchorPoint(Vec2::ZERO);
    _infoNotEnoughLabel->setPosition(Vec2(_infoDiamondsLabel->getPosition().x, 60.0f));
    _dialog->addChild(_infoNotEnoughLabel, 0);
    _infoNotEnoughLabel->setColor(Color3B(255, 0, 0));

    _infoNotEnoughLabel->setScale(0.7f);
    _infoRequiredLabel->setScale(0.7f);
    _infoDiamondsLabel->setScale(0.7f);
}

// PORT: -[PROBattleBuyLegendary loadOKButton]  @ 0x001bb4e8
void PROBattleBuyLegendary::loadOKButton()
{
    _okButton = MenuItemImage::create("PROBattleBuyLegendaryBuy1.png", "PROBattleBuyLegendaryBuy2.png",
                                      [this](ax::Object*) { okButtonPressed(); });
    _okButton->setPosition(Vec2(210.0f, 40.0f));
    auto* menu = Menu::create(_okButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    _dialog->addChild(menu, 0);
}

// PORT: -[PROBattleBuyLegendary loadBackButton]  @ 0x001bb5d0
void PROBattleBuyLegendary::loadBackButton()
{
    // The back button uses the buy button's images.
    _backButton = MenuItemImage::create("PROBattleBuyLegendaryBuy1.png", "PROBattleBuyLegendaryBuy2.png",
                                        [this](ax::Object*) { backButtonPressed(); });
    _backButton->setPosition(Vec2(350.0f, 40.0f));
    auto* menu = Menu::create(_backButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    _dialog->addChild(menu, 0);
}

// PORT: -[PROBattleBuyLegendary okButtonPressed]  @ 0x001bb6b8
void PROBattleBuyLegendary::okButtonPressed()
{
    // Each legendary costs 15 diamonds. With enough of them the original only plays the confirmation
    // sound; the purchase itself was never wired up.
    if (GameData::sharedData()->diamonds() < _quantity * 15)
    {
        Audio::shared().playEffect("UI Error.wav");
        openMissingDialog();
        return;
    }
    Audio::shared().playEffect("UI Select Option.wav");
}

// PORT: -[PROBattleBuyLegendary backButtonPressed]  @ 0x001bb760
void PROBattleBuyLegendary::backButtonPressed()
{
    Audio::shared().playEffect("UI Back.wav");
    // The original forwards to a cancelBuyLegendaryDialog on its parent, which no class in the game defines.
}

// PORT: -[PROBattleBuyLegendary updateInfoLabels]  @ 0x001bb7c4
void PROBattleBuyLegendary::updateInfoLabels()
{
    const int diamonds = GameData::sharedData()->diamonds();
    const int required = _quantity * 15;
    _infoDiamondsLabel->setString(nsformat("Have: %d bytes.", diamonds));
    _infoRequiredLabel->setString(nsformat("Required: %d bytes.", required));
    _infoNotEnoughLabel->setVisible(diamonds < required);
}

// PORT: -[PROBattleBuyLegendary upButtonPressed]  @ 0x001bb8cc
void PROBattleBuyLegendary::upButtonPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _quantity = _quantity > 98 ? 99 : _quantity + 1;
    _quantityLabel->setString(nsformat("%d", _quantity));
    updateInfoLabels();
}

// PORT: -[PROBattleBuyLegendary downButtonPressed]  @ 0x001bb988
void PROBattleBuyLegendary::downButtonPressed()
{
    Audio::shared().playEffect("UI Cursor.wav");
    _quantity = _quantity < 2 ? 1 : _quantity - 1;
    _quantityLabel->setString(nsformat("%d", _quantity));
    updateInfoLabels();
}

// PORT: -[PROBattleBuyLegendary openMissingDialog]  @ 0x001bba44
void PROBattleBuyLegendary::openMissingDialog()
{
    if (_missingDialog)
    {
        _missingDialog->removeFromParentAndCleanup(true);
        _missingDialog = nullptr;
    }
    for (auto* child : getChildren())
        child->setVisible(false);
    _missingDialog = mm::create<PROBattleBuyLegendaryMissingDialog>();
    _missingDialog->setPosition(Vec2::ZERO);
    addChild(_missingDialog, 100);
}

// PORT: -[PROBattleBuyLegendary cancelMissingDialog]  @ 0x001bbbc0
void PROBattleBuyLegendary::cancelMissingDialog()
{
    if (_missingDialog)
    {
        _missingDialog->removeFromParentAndCleanup(true);
        _missingDialog = nullptr;
    }
    for (auto* child : getChildren())
        child->setVisible(true);
}

}  // namespace mm
