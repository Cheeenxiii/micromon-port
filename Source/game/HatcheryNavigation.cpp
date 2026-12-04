#include "game/HatcheryNavigation.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Swaps the artwork of one menu button (nothing happens when the button is missing).
void setNormalImage(ax::Menu* menu, int tag, const std::string& file)
{
    if (!menu)
        return;
    if (auto* item = dynamic_cast<ax::MenuItemSprite*>(menu->getChildByTag(tag)))
        item->setNormalImage(Sprite::create(file));
}

void setSelectedImage(ax::Menu* menu, int tag, const std::string& file)
{
    if (!menu)
        return;
    if (auto* item = dynamic_cast<ax::MenuItemSprite*>(menu->getChildByTag(tag)))
        item->setSelectedImage(Sprite::create(file));
}

// Greys a button: its normal picture is the 50 variant and its pressed picture the 15 variant.
void dimButton(ax::Menu* menu, int tag, const std::string& baseName)
{
    setNormalImage(menu, tag, baseName + "50.png");
    setSelectedImage(menu, tag, baseName + "15.png");
}

void enableChildren(ax::Menu* menu)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<ax::MenuItem*>(child))
            item->setEnabled(true);
}
}  // namespace

// PORT: -[HatcheryNavigation init]  @ 0x0013f998
bool HatcheryNavigation::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    loadMainMenu();
    return true;
}

// PORT: -[HatcheryNavigation loadMainMenu]  @ 0x0013fa18
void HatcheryNavigation::loadMainMenu()
{
    clearMenu();
    _menu = Menu::create();
    _menu->addChild(buttonWithTag(1));
    _menu->alignItemsVerticallyWithPadding(_usingIPad ? 10.0f : 5.0f);
    const float k = _usingIPad ? 2.0f : 1.0f;
    _menu->setPosition(Vec2(30.0f * k, 250.0f * k));
    addChild(_menu, 0);
    loadBackMenu();
}

// PORT: -[HatcheryNavigation loadMyDenMenu]  @ 0x0013fb38
void HatcheryNavigation::loadMyDenMenu()
{
    if (_subMenu)
    {
        _subMenu->removeFromParentAndCleanup(true);
        _subMenu = nullptr;
    }
    _subMenu = Menu::create();
    _subMenu->addChild(buttonWithTag(4));
    _subMenu->addChild(buttonWithTag(5));
    _subMenu->addChild(buttonWithTag(6));
    _subMenu->addChild(buttonWithTag(7));
    _subMenu->alignItemsVerticallyWithPadding(_usingIPad ? 10.0f : 5.0f);
    const float k = _usingIPad ? 2.0f : 1.0f;
    _subMenu->setPosition(Vec2(30.0f * k, 125.0f * k));
    addChild(_subMenu, 0);
}

// PORT: -[HatcheryNavigation loadHatchingMenu]  @ 0x0013fc9c
void HatcheryNavigation::loadHatchingMenu()
{
    _subMenu = Menu::create();
    addChild(_subMenu, 0);
}

// PORT: -[HatcheryNavigation loadBuyingMenu]  @ 0x0013fce8
void HatcheryNavigation::loadBuyingMenu()
{
    _subMenu = Menu::create();
    addChild(_subMenu, 0);
}

// PORT: -[HatcheryNavigation loadBackMenu]  @ 0x0013fd34
void HatcheryNavigation::loadBackMenu()
{
    // The back button lives in the shopping bars; there is no separate back menu.
}

// PORT: -[HatcheryNavigation restoreButtons]  @ 0x0013fd38
void HatcheryNavigation::restoreButtons()
{
    setNormalImage(_subMenu, 4, "HatcheryNavigationSwap100.png");
    setSelectedImage(_subMenu, 4, "HatcheryNavigationSwap50.png");
    setNormalImage(_subMenu, 5, "HatcheryNavigationInfo100.png");
    setSelectedImage(_subMenu, 5, "HatcheryNavigationInfo50.png");
    setNormalImage(_subMenu, 6, "HatcheryNavigationRetrieve100.png");
    setSelectedImage(_subMenu, 6, "HatcheryNavigationRetrieve50.png");
    setNormalImage(_subMenu, 7, "HatcheryNavigationRelease100.png");
    setSelectedImage(_subMenu, 7, "HatcheryNavigationRelease50.png");
}

// PORT: -[HatcheryNavigation clearMenu]  @ 0x0013ff14
void HatcheryNavigation::clearMenu()
{
    if (_menu)
    {
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }
    if (_subMenu)
    {
        _subMenu->removeFromParentAndCleanup(true);
        _subMenu = nullptr;
    }
    if (_backMenu)
    {
        _backMenu->removeFromParentAndCleanup(true);
        _backMenu = nullptr;
    }
}

// PORT: -[HatcheryNavigation buttonWithTag:]  @ 0x0013ff94
ax::MenuItemImage* HatcheryNavigation::buttonWithTag(int tag0)
{
    const std::string base = baseButtonNameForTag(tag0);
    auto* item             = MenuItemImage::create(nsformat("%@100.png", base), nsformat("%@50.png", base),
                                                   [this](ax::Object* sender) { buttonPressed(static_cast<ax::Node*>(sender)); });
    item->setTag(tag0);
    return item;
}

// PORT: -[HatcheryNavigation buttonPressed:]  @ 0x00140050
void HatcheryNavigation::buttonPressed(ax::Node* pressed0)
{
    auto* hatchery = hatcheryScene();
    auto* gd       = GameData::sharedData();
    switch (pressed0->getTag())
    {
    case 1:
        Audio::shared().playEffect("UI Select.wav");
        resetMenuButtons();
        hatchery->loadListWithMode("den");
        setNormalImage(_menu, 1, "HatcheryNavigationDenExtra.png");
        if (_menu)
        {
            if (auto* item = _menu->getChildByTag(2))
                item->setVisible(false);
            if (auto* item = _menu->getChildByTag(3))
                item->setVisible(false);
        }
        loadMyDenMenu();
        if (auto* item = dynamic_cast<ax::MenuItem*>(pressed0))
            item->setEnabled(false);
        _myDen = true;
        break;
    case 2:
        resetMenuButtons();
        dimButton(_menu, 1, "HatcheryNavigationDen");
        dimButton(_menu, 3, "HatcheryNavigationHatch");
        hatchery->loadListWithMode("buy");
        loadBuyingMenu();
        if (hatchery->currencyView())
            hatchery->currencyView()->setVisible(true);
        _buying = true;
        break;
    case 3:
        resetMenuButtons();
        dimButton(_menu, 1, "HatcheryNavigationDen");
        dimButton(_menu, 2, "HatcheryNavigationBuy");
        hatchery->loadListWithMode("hatching");
        loadHatchingMenu();
        _hatching = true;
        break;
    case 4:
        gd->setMenuToEnabledValue(_subMenu, false);
        if (hatchery->list())
            hatchery->list()->denTryToSwap();
        dimButton(_subMenu, 5, "HatcheryNavigationInfo");
        dimButton(_subMenu, 6, "HatcheryNavigationRetrieve");
        dimButton(_subMenu, 7, "HatcheryNavigationRelease");
        break;
    case 5:
        gd->setMenuToEnabledValue(_subMenu, false);
        if (hatchery->list())
            hatchery->list()->loadMicromonInfo();
        dimButton(_subMenu, 4, "HatcheryNavigationSwap");
        dimButton(_subMenu, 6, "HatcheryNavigationRetrieve");
        dimButton(_subMenu, 7, "HatcheryNavigationRelease");
        break;
    case 6:
        gd->setMenuToEnabledValue(_subMenu, false);
        if (hatchery->list())
            hatchery->list()->denTryToRetrieve();
        dimButton(_subMenu, 4, "HatcheryNavigationSwap");
        dimButton(_subMenu, 5, "HatcheryNavigationInfo");
        dimButton(_subMenu, 7, "HatcheryNavigationRelease");
        break;
    case 7:
        gd->setMenuToEnabledValue(_subMenu, false);
        if (hatchery->list())
            hatchery->list()->denTryToRelease();
        dimButton(_subMenu, 4, "HatcheryNavigationSwap");
        dimButton(_subMenu, 5, "HatcheryNavigationInfo");
        dimButton(_subMenu, 6, "HatcheryNavigationRetrieve");
        break;
    case 99:
    {
        Audio::shared().playEffect("UI Back.wav");
        if (!_myDen)
        {
            // Leaving the main menu closes the screen; the sub screens only go back through the den.
            if (!_hatching && !_buying)
            {
                Audio::shared().playEffect("UI Close Menu.wav");
                ax::Director::getInstance()->popScene();
            }
            break;
        }
        if (hatchery->messageDialog())
            break;
        auto* list = hatchery->list();
        if (list && list->denSwapping())
        {
            list->cancelSwap();
            gd->setMenuToEnabledValue(_subMenu, true);
        }
        else if (!list || !list->infoDialog())
        {
            Audio::shared().playEffect("UI Close Menu.wav");
            ax::Director::getInstance()->popScene();
        }
        else
        {
            // Closes the micromon info window and gives the den screen back its controls.
            list->infoDialog()->removeFromParentAndCleanup(true);
            list->setInfoDialog(nullptr);
            gd->setMenuToEnabledValue(list->menu(), true);
            if (list->scroller())
                gd->setMenuToEnabledValue(list->scroller()->menu(), true);
            if (list->menu())
                list->menu()->setVisible(true);
            if (list->dialog())
                list->dialog()->setVisible(true);
            if (list->scroller())
                list->scroller()->setVisible(true);
            gd->setMenuToEnabledValue(_subMenu, true);
            enableChildren(list->menu());
            resetSubMenuButtons();
        }
        break;
    }
    default:
        break;
    }
}

// PORT: -[HatcheryNavigation hatcheryScene]  @ 0x00140f24
Hatchery* HatcheryNavigation::hatcheryScene()
{
    return dynamic_cast<Hatchery*>(getParent());
}

// PORT: -[HatcheryNavigation baseButtonNameForTag:]  @ 0x00140f34
std::string HatcheryNavigation::baseButtonNameForTag(int tag0)
{
    static const char* const names[] = {
        "HatcheryNavigationDen",  "HatcheryNavigationBuy",      "HatcheryNavigationHatch",  "HatcheryNavigationSwap",
        "HatcheryNavigationInfo", "HatcheryNavigationRetrieve", "HatcheryNavigationRelease"};
    const int index = tag0 - 1;
    return (index >= 0 && index < 7) ? names[index] : "";
}

// PORT: -[HatcheryNavigation resetMenuButtons]  @ 0x00140fd4
void HatcheryNavigation::resetMenuButtons()
{
    if (!_menu)
        return;
    setNormalImage(_menu, 1, "HatcheryNavigationDen100.png");
    setSelectedImage(_menu, 1, "HatcheryNavigationDen50.png");
    setNormalImage(_menu, 2, "HatcheryNavigationBuy100.png");
    setSelectedImage(_menu, 2, "HatcheryNavigationBuy50.png");
    setNormalImage(_menu, 3, "HatcheryNavigationHatch100.png");
    setSelectedImage(_menu, 3, "HatcheryNavigationHatch50.png");
}

// PORT: -[HatcheryNavigation resetSubMenuButtons]  @ 0x0014114c
void HatcheryNavigation::resetSubMenuButtons()
{
    if (!_subMenu)
        return;
    restoreButtons();
}

}  // namespace mm
